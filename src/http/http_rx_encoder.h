#pragma once

#include "exception/http_exception.h"
#include "http/http_transport.h"
#include "base/minmax.h"
#include "type/nullable.h"
#include "type/string.h"
#include "trait/class_traits.h"

#include <cstdint>

class HttpRxEncoder {
public:
    PREVENT_COPY_AND_MOVE(HttpRxEncoder);
    virtual ~HttpRxEncoder() = default;

    [[nodiscard]]
    virtual size_t Read(HttpTransport* transport,
                          char* buffer,
                          size_t buffer_size) = 0;

    [[nodiscard]]
    virtual bool IsFinished() const noexcept = 0;

    class Plain;
    class Chunked;

protected:
    HttpRxEncoder() = default;
};

class HttpRxEncoder::Plain final : public HttpRxEncoder {
public:
    PREVENT_COPY_AND_MOVE(Plain);
    Plain() noexcept = default;
    explicit Plain(uint64_t content_length) noexcept;
    ~Plain() noexcept final = default;


    [[nodiscard]]
    size_t Read(HttpTransport* transport,
                  char* buffer,
                  size_t buffer_size) override;

    [[nodiscard]]
    bool IsFinished() const noexcept override;

private:
    Nullable<uint64_t> _content_length = nullptr;
};

class HttpRxEncoder::Chunked final : public HttpRxEncoder {
public:
    PREVENT_COPY_AND_MOVE(Chunked);
    Chunked() = default;
    ~Chunked() noexcept final = default;

    [[nodiscard]]
    size_t Read(HttpTransport* transport,
                  char* buffer,
                  size_t buffer_size) override;

    [[nodiscard]]
    bool IsFinished() const noexcept override;

private:
    uint64_t _current_chunk_size = 0;
    bool _end = false;
};

inline HttpRxEncoder::Plain::Plain(const uint64_t content_length)
noexcept : _content_length(content_length) { }

inline size_t HttpRxEncoder::Plain::Read(HttpTransport* const transport,
                                           char* const buffer,
                                           const size_t buffer_size) {
    if (_content_length == nullptr)
        return transport->RawRead(buffer, buffer_size);

    if (*_content_length == 0) return 0;

    const size_t received =
        transport->RawRead(buffer, base::min(buffer_size, *_content_length));
    *_content_length -= received;
    return received;
}

inline bool HttpRxEncoder::Plain::IsFinished() const
noexcept { return _content_length != nullptr && *_content_length == 0; }

inline size_t HttpRxEncoder::Chunked::Read(HttpTransport* const transport,
                                             char* buffer,
                                             const size_t buffer_size) {
    /* Check for the end */
    if (_end) return 0;

    /* Save total bytes received here */
    size_t total_received = 0;

    /* Save the end of the buffer */
    const char* const buffer_end = buffer + buffer_size;

    /* Create the deadline */
    Time deadline = MonothonicTime::Now() + 10;

    /* Read chunk by chunk */
    while (total_received < buffer_size) {
        /* Read the chunk size */
        for (bool use_socket = false;
             _current_chunk_size == 0;
             use_socket = true) {
            /* Get the rx buffer data size */
            const size_t rx_buffer_size = transport->RxBufferedSize();

            /* If the transport is closed
             * And the buffer has not enough data */
            if (transport->IsClosed() && rx_buffer_size < sizeof("0\r\n") - 1)
                throw HttpException("Invalid chunk size");

            /* Check for the deadline */
            if (MonothonicTime::Now() > deadline)
                throw HttpException("Possible Slowloris attack");

            /* Peek the chunk size */
            const char* chunk_size_str;
            const size_t peeked =
                transport->Peek(chunk_size_str, use_socket);
            if (peeked < sizeof("0\r\n") - 1) {
                if (use_socket && peeked == rx_buffer_size)
                    throw HttpException("Invalid chunk size");
                continue;
            }

            /* Get the current chunk size */
            const char* after_chunk_size;
            bool chunk_size_overflow;
            const uint64_t current_chunk_size = base::hextoi<uint64_t>(
                chunk_size_str,
                base::min(peeked, sizeof(uint64_t) * 2),
                after_chunk_size,
                chunk_size_overflow
            );

            /* Check for the overflow and empty value */
            if (chunk_size_overflow || after_chunk_size == chunk_size_str)
                throw HttpException("Invalid chunk size");

            /* If we have not enough data to read the \r\n seq */
            if (size_t(after_chunk_size + 1 - chunk_size_str) >= peeked) {
                if (transport->IsClosed())
                    throw HttpException("Invalid chunk size");
                continue;
            }

            /* Check for the \r\n seq */
            if (after_chunk_size[0] != '\r' ||
                after_chunk_size[1] != '\n')
                throw HttpException("Invalid chunk size");
            after_chunk_size += 2;

            /* Check for the end (zero) chunk */
            if (current_chunk_size == 0) {
                /* Check the buffer size */
                if (size_t(after_chunk_size + 1 - chunk_size_str) >= peeked) {
                    if (transport->IsClosed())
                        throw HttpException("Invalid chunk size");
                    continue;
                }

                /* Check for the \r\n seq */
                if (after_chunk_size[0] != '\r' ||
                    after_chunk_size[1] != '\n')
                    throw HttpException("Invalid chunk size");
                after_chunk_size += 2;
                _end = true;
            }

            /* Consume the peeked buffer */
            transport->Consume(size_t(after_chunk_size - chunk_size_str));
            _current_chunk_size = current_chunk_size;
            if (_end) return total_received;
        }

        /* Check for the deadline */
        if (MonothonicTime::Now() > deadline)
            throw HttpException("Possible Slowloris attack");

        /* Read the chunk */
        const size_t received = transport->RawRead(
            buffer, base::min(size_t(buffer_end - buffer), _current_chunk_size)
        );

        /* If the connection has been closed */
        if (received == 0)
            throw HttpException("The connection has been "
                                "aborted by the remote host");

        /* Update the values */
        _current_chunk_size -= received;
        total_received      += received;
        buffer              += received;

        /* Check if we reach the end of the chunk */
        if (_current_chunk_size == 0) {
            for (bool use_socket = false;; use_socket = true) {
                /* Get the rx buffer data size */
                const size_t rx_buffer_size = transport->RxBufferedSize();

                /* If the transport is closed
                 * And the buffer has not enough data */
                if (transport->IsClosed() &&
                    rx_buffer_size < sizeof("\r\n") - 1)
                    throw HttpException("Invalid chunk "
                                        "trailing characters");

                /* Check for the deadline */
                if (MonothonicTime::Now() > deadline)
                    throw HttpException("Possible Slowloris attack");

                /* Peek the \r\n sequence after the chunk */
                const char* end_seq;
                const size_t peeked = transport->Peek(end_seq, use_socket);
                if (peeked < sizeof("\r\n") - 1) {
                    if (use_socket && peeked == rx_buffer_size)
                        throw HttpException("Invalid chunk "
                                            "trailing characters");
                    continue;
                }

                /* Check for the \r\n sequence */
                if (end_seq[0] != '\r' ||
                    end_seq[1] != '\n')
                    throw HttpException("Invalid chunk "
                                        "trailing characters");

                /* Consume the peeked buffer */
                transport->Consume(2);
                break;
            }
        }
    }

    /* Return the total received bytes number */
    return total_received;
}

inline bool HttpRxEncoder::Chunked::IsFinished() const
noexcept { return _end; }
