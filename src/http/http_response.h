#pragma once

#include "reflection/enum.h"
#include "http/http_transport.h"
#include "type/nullable.h"
#include "type/radix_tree.h"
#include "trait/class_traits.h"

#include <cstdint>
#include <cstring>

/**
 * A simple representation of the http response
 * @author Evilur <the.evilur@gmail.com>
 */
class HttpResponse final {
public:
    PREVENT_COPY_ALLOW_MOVE(HttpResponse);

    HttpResponse() noexcept = default;

    ~HttpResponse() noexcept = default;

    [[nodiscard]]
    bool IsValid() const noexcept;

    [[nodiscard]]
    uint16_t StatusCode() const noexcept;

    [[nodiscard]]
    bool IsChunkedEncoding() const noexcept;

    [[nodiscard]]
    const Nullable<uint64_t>& ContentLength() const noexcept;

    [[nodiscard]]
    bool IsConnectionClose() const noexcept;

    void ReadHttp11Headers(HttpTransport& transport, const String& method);

private:
    enum Header : uint8_t {
        CONNECTION,
        CONTENT_ENCODING,
        CONTENT_LENGTH,
        TRANSFER_ENCODING
    };

    enum ParseResult : uint8_t {
        VALID,
        NEED_MORE,
        HEADERS_END,
        INVALID
    };

    bool m_is_valid = false;
    uint16_t m_status_code = 0;

    Nullable<uint64_t> m_content_length = nullptr;
    bool m_is_chunked_encoding = false;

    bool m_is_connection_close = false;

    [[nodiscard]]
    ParseResult ReadHttp11ResponseLine(
        const char*& buffer, const char* buffer_end
    ) noexcept;

    [[nodiscard]]
    ParseResult ReadHttp11ResponseHeader(
        const char*& buffer, const char* buffer_end, bool& readingLongHeader
    ) noexcept;

    [[nodiscard]]
    ParseResult HandleHeaderValue(
        Header header, const char*& buffer,
        const char* buffer_end, bool& readingLongHeader
    ) noexcept;


private: // static
    static const RadixTree<Header> m_headers;

    [[nodiscard]]
    static ParseResult ReadHttp11LongHeader(
        const char*& buffer, const char* buffer_end, bool& readingLongHeader
    ) noexcept;

    [[nodiscard]]
    static char LazyValidateHeader(const char*& buffer) noexcept;

    [[nodiscard]]
    static bool IsTextChar(unsigned char chr) noexcept;

    [[nodiscard]]
    static bool IsObsTextChar(unsigned char chr) noexcept;

    [[nodiscard]]
    static bool IsTokenChar(unsigned char chr) noexcept;

    [[nodiscard]]
    static ParseResult SkipHeaderName(
        const char*& buffer, const char* buffer_end
    ) noexcept;

    [[nodiscard]]
    static ParseResult SkipHeaderValue(
        const char*& buffer, const char* buffer_end, bool& readingLongHeader
    ) noexcept;

    template <size_t N>
    [[nodiscard]]
    static consteval const KeyValuePair<const char*, Header> (&HeadersToLower(
        KeyValuePair<const char*, Header> (&&entries)[N],
        String (&&scratches)[N] = { }
    )noexcept)[N];
};

inline bool HttpResponse::IsValid() const noexcept { return m_is_valid; }

inline uint16_t HttpResponse::StatusCode() const
noexcept { return m_status_code; }

inline bool HttpResponse::IsChunkedEncoding() const
noexcept { return m_is_chunked_encoding; }

inline const Nullable<uint64_t>& HttpResponse::ContentLength() const
noexcept { return m_content_length; }

inline bool HttpResponse::IsConnectionClose() const
noexcept { return m_is_connection_close; }

inline void HttpResponse::ReadHttp11Headers(
    HttpTransport& transport, const String& method
) {
    /* To parse the response main line */
    bool readingResponseLine = true;

    /* To read long headers below */
    bool readingLongHeader = false;

    /* Store results here */
    ParseResult result;

    /* Create the deadline */
    Time deadline = MonothonicTime::Now() + 10;

    /* Loop while we don't read the full response headers */
    do {
        /* Check for the end of the connection */
        if (transport.IsClosed()) return;

        /* Check for the deadline */
        if (MonothonicTime::Now() > deadline)
            throw HttpException("Possible Slowloris attack");

        /* Peek a new data */
        const char* buffer;
        const size_t peeked = transport.Peek(buffer);
        if (peeked == 0) return;
        const char* const buffer_end = buffer + peeked;

        /* Read the response line */
        if (readingResponseLine) {
            result = ReadHttp11ResponseLine(buffer, buffer_end);
#           pragma GCC diagnostic push
#           pragma GCC diagnostic ignored "-Wswitch-enum"
            switch (result) {
                case VALID: readingResponseLine = false; break;
                case NEED_MORE: goto consume;
                case INVALID: default: return;
            }
#           pragma GCC diagnostic pop
        }

        /* While we have what to read, read it (headers) */
        do result = readingLongHeader ?
            ReadHttp11LongHeader(buffer, buffer_end, readingLongHeader) :
            ReadHttp11ResponseHeader(buffer, buffer_end, readingLongHeader);
        while (result == VALID);

        /* Consume the handled data from the buffer */
    consume:
        const size_t handled = peeked - size_t(buffer_end - buffer);
        transport.Consume(handled);

        /* Check the result */
#       pragma GCC diagnostic push
#       pragma GCC diagnostic ignored "-Wswitch-enum"
        switch (result) {
            case HEADERS_END: m_is_valid = true; goto validate;
            case INVALID: return;
            default: break;
        }
#       pragma GCC diagnostic pop

        /* If we've NOT handled any bytes, and the buffer is full */
        if (handled == 0 && peeked == HttpTransport::PEEK_MAX) return;
    } while (result == NEED_MORE);

    /* Handle the status code and validate the content length */
validate:
    if (method == "HEAD"     ||
       (method == "CONNECT"  && m_status_code >= 200 && m_status_code < 300) ||
       (m_status_code >= 100 && m_status_code < 200) ||
        m_status_code == 204 ||
        m_status_code == 304) {
        m_content_length = 0ul;
        m_is_chunked_encoding = false;
    }
}

inline HttpResponse::ParseResult HttpResponse::ReadHttp11ResponseLine(
    const char*& buffer, const char* const buffer_end
) noexcept {
    /* Http first bytes */
    constexpr static const char http_first_bytes[] = "HTTP/1.";

    /* Check the min response line size */
    if (size_t(buffer_end - buffer) <
        sizeof(http_first_bytes) - 1 + 2 + 3 + 2) // -'\0' +"1 " +"200" +"\r\n"
        return NEED_MORE;

    /* Create a buffer pointer */
    const char* buffer_ptr = buffer;

    /* Check for the right http first bytes */
    if (!base::strneq(buffer_ptr, http_first_bytes,
                      sizeof(http_first_bytes) - 1))
        return INVALID;

    /* Skip the http first bytes */
    buffer_ptr += sizeof(http_first_bytes) - 1;

    /* Check for the http version and the after space */
    if ((buffer_ptr[0] != '0' &&
         buffer_ptr[0] != '1') ||
        buffer_ptr[1] != ' ') return INVALID;

    /* Go to the status code */
    buffer_ptr += 2;

    /* Read the response status code */
    const char* after_status_code;
    bool status_code_overflow;
    m_status_code = base::stoi<uint16_t>(
        buffer_ptr, size_t(buffer_end - buffer_ptr),
        after_status_code, status_code_overflow
    );

    /* Check for the status code */
    if (status_code_overflow || after_status_code - buffer_ptr != 3 ||
        m_status_code < 100 || m_status_code > 599) {
        m_status_code = 0;
        return INVALID;
    }

    /* Skip the response status code */
    buffer_ptr = after_status_code;

    /* Check for the right end of the status code */
    if (*buffer_ptr != ' ') {
        if (buffer_ptr[0] == '\r' && buffer_ptr[1] == '\n') {
            buffer = buffer_ptr + 2; return VALID;
        }
        return INVALID;
    }

    /* Read and check the rest of the response line */
    while (buffer_ptr < buffer_end) {
        if (buffer_ptr[0] == '\r') {
            /* If there is an end of the buffer_ptr */
            if (buffer_end - buffer_ptr <= 1) return NEED_MORE;

            /* If there is \r\n seq, return the new pointer to the new line */
            if (buffer_ptr[1] == '\n') {
                buffer = buffer_ptr + 2; return VALID;
            }

            /* If there is only \r char, return INVALID */
            return INVALID;
        }

        /* Check for the acceptable chars */
        if (!IsTextChar(*buffer_ptr)) return INVALID;

        /* Update the pointer */
        ++buffer_ptr;
    }

    /* If there is no line eof */
    return NEED_MORE;
}

inline HttpResponse::ParseResult HttpResponse::ReadHttp11ResponseHeader(
    const char*& buffer, const char* const buffer_end, bool& readingLongHeader
) noexcept {
    /* Check for the buffer pointer */
    if (buffer >= buffer_end) return NEED_MORE;

    /* Check for the line eof sequence (\r\n) */
    if (buffer[0] == '\r') {
        if (buffer_end - buffer <= 1) return NEED_MORE;
        if (buffer[1] != '\n') return INVALID;
        buffer += 2;
        return HEADERS_END;
    }

    /* Try to read the header */
    const Header* const header =
        m_headers.Get<LazyValidateHeader>(buffer, size_t(buffer_end - buffer));

    /* Create a buffer pointer */
    const char* buffer_ptr = buffer;

    /* Create a result variable */
    ParseResult result;

    /* If it is a supported header */
    if (header != nullptr) {
        /* Set the buffer pointer after the colon char */
        buffer_ptr += get_enum_label_length(*header) + 1;

        /* Check for the buffer end */
        if (buffer_ptr >= buffer_end) return NEED_MORE;

        /* Check for the colon */
        if (buffer_ptr[-1] != ':') return INVALID;

        /* Handle the header value */
        result =  HandleHeaderValue(
            *header, buffer_ptr, buffer_end, readingLongHeader
        );

        /* Check for not valid result */
        if (result != VALID) return result;
    }

    /* If it is NOT a supported header */
    else {
        /* Skip the header name and the colon */
        result = SkipHeaderName(buffer_ptr, buffer_end);
        if (result != VALID) return result;

        /* Skip the header value */
        result = SkipHeaderValue(buffer_ptr, buffer_end, readingLongHeader);

        /* Check for invalid result */
        if (result == INVALID) return INVALID;
    }

    /* Update the buffer and return the result */
    buffer = buffer_ptr;
    return result;
}

inline HttpResponse::ParseResult HttpResponse::HandleHeaderValue(
    const Header header, const char*& buffer,
    const char* const buffer_end, bool& readingLongHeader
) noexcept {
    /* Trim the buffer from the left */
    while (
        buffer < buffer_end && (*buffer == ' ' || *buffer == '\t')
    ) ++buffer;

    /* Check for the end of buffer */
    if (buffer >= buffer_end) return NEED_MORE;

    /* Handle the header */
    switch (header) {
        case CONNECTION: {
            constexpr static const char close_value[] = "Close";
            constexpr static const char keep_alive_value[] = "Keep-Alive";

            /* Get the buffer size */
            const size_t buffer_size = size_t(buffer_end - buffer);

            /* Check for the header value
             * If it starts with invalid bytes, return INVALID,
             * If it statts with right bytes
             * But it is not a full string, return NEED_MORE
             * If all is OK, go next */
            if (base::strncaseeq(
                    buffer, close_value,
                    base::min(sizeof(close_value) - 1, buffer_size)
                )) {
                if (buffer_size < sizeof(close_value) - 1 + 2)
                    return NEED_MORE;

                m_is_connection_close = true;
                buffer += sizeof(close_value) - 1;
            } else if (base::strncaseeq(
                buffer, keep_alive_value,
                base::min(sizeof(keep_alive_value) - 1, buffer_size)
            )) {
                if (buffer_size < sizeof(keep_alive_value) - 1 + 2)
                    return NEED_MORE;

                m_is_connection_close = false;
                buffer += sizeof(keep_alive_value) - 1;
            } else return SkipHeaderValue(
                buffer, buffer_end, readingLongHeader
            );
            break;
        }
        case CONTENT_ENCODING: {
            /* TEMPORARY UNSUPPORTED */
            return SkipHeaderValue(buffer, buffer_end, readingLongHeader);
        }
        case CONTENT_LENGTH: {
            const char* end_ptr;
            bool content_length_overflow;
            m_content_length = base::stoi<uint64_t>(
                buffer, size_t(buffer_end - buffer),
                end_ptr, content_length_overflow
            );
            if (content_length_overflow || end_ptr == buffer) return INVALID;
            buffer = end_ptr;
            break;
        }
        case TRANSFER_ENCODING: {
            constexpr static const char chunked_value[] = "Chunked";

            /* Get the buffer size */
            const size_t buffer_size = size_t(buffer_end - buffer);

            /* Check for the header value
             * If it starts with invalid bytes, return INVALID,
             * If it statts with right bytes
             * But it is not a full string, return NEED_MORE
             * If all is OK, go next */
            if (base::strncaseeq(
                    buffer, chunked_value,
                    base::min(sizeof(chunked_value) - 1, buffer_size)
                )) {
                if (buffer_size < sizeof(chunked_value) - 1 + 2)
                    return NEED_MORE;

                m_is_chunked_encoding = true;
                buffer += sizeof(chunked_value) - 1;
                break;
            }

            /* Else */
            return SkipHeaderValue(
                buffer, buffer_end, readingLongHeader
            );
        }
    }

    /* Trim the buffer from the right */
    while (
        buffer < buffer_end && (*buffer == ' ' || *buffer == '\t')
    ) ++buffer;

    /* Check for the line eof (\r\n sequence) */
    if (buffer_end - buffer <= 1) return NEED_MORE;
    if (buffer[0] != '\r' || buffer[1] != '\n') return INVALID;
    buffer += 2;
    return VALID;
}

inline HttpResponse::ParseResult HttpResponse::ReadHttp11LongHeader(
    const char*& buffer, const char* buffer_end, bool& readingLongHeader
) noexcept { return SkipHeaderValue(buffer, buffer_end, readingLongHeader); }

inline char HttpResponse::LazyValidateHeader(const char*& buffer)
noexcept {
    /* Get the char and increase the pointer */
    char chr = *buffer;
    ++buffer;

    /* Cast to lowercase */
    if (chr >= 'A' && chr <= 'Z')
        chr += 'a' - 'A';

    /* Use a colon as a terminate char */
    else if (chr == ':')
        chr = '\0';

    /* Return the result */
    return chr;
}

inline bool HttpResponse::IsTextChar(const unsigned char chr)
noexcept { return (chr >= 0x20 && chr <= 0x7e) || chr == '\t'; }

inline bool HttpResponse::IsObsTextChar(const unsigned char chr)
noexcept { return chr >= 0x80; }

inline bool HttpResponse::IsTokenChar(const unsigned char chr)
noexcept {
    if ((chr >= 'a' && chr <= 'z') ||
        (chr >= 'A' && chr <= 'Z') ||
        (chr >= '0' && chr <= '9'))
        return true;

    switch (chr) {
        case '!': case '#': case '$': case '%': case '&': case '\'':
        case '*': case '+': case '-': case '.': case '^': case '_':
        case '`': case '|': case '~': return true;
        default: return false;
    }
}

inline HttpResponse::ParseResult HttpResponse::SkipHeaderName(
    const char*& buffer, const char* const buffer_end
) noexcept {
    /* Skip all the token chars */
    if (IsTokenChar(*buffer)) ++buffer;
    else return INVALID;
    while (buffer < buffer_end && IsTokenChar(*buffer)) ++buffer;

    /* If we've reached the end of the buffer */
    if (buffer >= buffer_end) return NEED_MORE;

    /* The next char must be a colon. If that is false, return INVALID */
    if (*buffer != ':') return INVALID;

    /* Skip the colon */
    ++buffer;

    /* Return VALID */
    return VALID;
}

inline HttpResponse::ParseResult HttpResponse::SkipHeaderValue(
    const char*& buffer, const char* const buffer_end, bool& readingLongHeader
) noexcept {
    /* Check all the header value bytes in a loop */
    while (buffer < buffer_end) {
        /* Check for \r char */
        if (buffer[0] == '\r') {
            /* If it is a last char in the buffer */
            if (buffer_end - buffer <= 1) {
                readingLongHeader = true;
                return NEED_MORE;
            }

            /* If there is a eof (\r\n) sequence */
            if (buffer[1] == '\n') {
                /* Update the values and return the VALID value */
                buffer += 2;
                readingLongHeader = false;
                return VALID;
            }

            /* If there is not a eof seq */
            return INVALID;
        }

        /* Check for all visible english chars + obsolute text */
        if (!IsTextChar(*buffer) && !IsObsTextChar(*buffer)) return INVALID;

        /* Update the pointer */
        ++buffer;
    }

    /* If there is not the end of this header */
    readingLongHeader = true;
    return NEED_MORE;
}

template <size_t N>
consteval const KeyValuePair<const char*, HttpResponse::Header> (&
HttpResponse::HeadersToLower(
    KeyValuePair<const char*, Header> (&&entries)[N],
    String (&&scratches)[N]
)noexcept)[N] {
    for (size_t i = 0; i < N; ++i) {
        /* Save the entry key to the scratches and cast to the lowercase */
        (scratches[i] = entries[i].Key()).ToLower();

        /* Update the entry */
        entries[i] = { scratches[i].CStr(), entries[i].Value() };
    }

    /* Return the result */
    return base::move(entries);
}

inline constexpr RadixTree<HttpResponse::Header> HttpResponse::m_headers {
    HeadersToLower({
        { "Connection"        , CONNECTION          },
        { "Content-Encoding"  , CONTENT_ENCODING    },
        { "Content-Length"    , CONTENT_LENGTH      },
        { "Transfer-Encoding" , TRANSFER_ENCODING   },
    })
};
