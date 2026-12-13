#pragma once

#include "type/dynamic_array.h"
#include "http/http_transport.h"
#include "type/nullable.h"
#include "type/string.h"
#include "trait/class_traits.h"
#include "util/logger.h"

/**
 * A simple representation of the http request
 * Important! You should provide only verified data to
 * This class since it works with the raw provided values.
 * Responsibility for correct HTTP requests lies with the calling code.
 * @author Evilur <the.evilur@gmail.com>
 */
class HttpRequest final {
public:
    const String domain;
    const String method;
    bool close_connection = true;

    HttpRequest(const char* request_domain,
                const char* request_path,
                const char* request_method = "GET") noexcept;

    ~HttpRequest() noexcept = default;

    HttpRequest(const HttpRequest & other) = default;
    HttpRequest &operator=(const HttpRequest & other) = delete;
    HttpRequest(HttpRequest && other) noexcept = default;
    HttpRequest &operator=(HttpRequest &&) noexcept = delete;

    HttpRequest& SetHeaders(const char* const (*headers)[2],
                            size_t headers_num);

    HttpRequest& SetCookies(const char* const (*cookies)[2],
                            size_t cookies_num);

    HttpRequest& AddHeader(const char* name, const char* value);

    HttpRequest& AddCookie(const char* key, const char* value);

    HttpRequest& SetContentLength(uint64_t length) noexcept;

    [[nodiscard]]
    uint64_t ContentLength() const noexcept;

    [[nodiscard]]
    bool IsChunkedEncoding() const noexcept;

    void SendHttp11Headers(HttpTransport& transport);

    void ResetContentLength() noexcept;

private:
    struct Header final {
        ALLOW_COPY_ALLOW_MOVE(Header);
        Header(const char* header_name, const char* header_value) noexcept;
        ~Header() noexcept = default;
        String name;
        String value;
    };

    struct Cookie final {
        ALLOW_COPY_ALLOW_MOVE(Cookie);
        Cookie(const char* cookie_key, const char* cookie_value) noexcept;
        ~Cookie() noexcept = default;
        String key;
        String value;
    };

    DynamicArray<Header> m_headers { 8 };
    DynamicArray<Cookie> m_cookies { 4 };

    Nullable<uint64_t> m_content_length = nullptr;

    const String m_path;

    void SaveHeader(const char* name, const char* value) noexcept;
};

inline HttpRequest::HttpRequest(const char* const request_domain,
                                const char* const request_path,
                                const char* const request_method) noexcept
    : domain(request_domain), method(request_method), m_path(request_path) { }

inline HttpRequest&
HttpRequest::SetHeaders(const char* const (* const headers)[2],
                        const size_t headers_num) {
    /* Create a new dynamic array to replace the old one */
    m_headers = DynamicArray<Header>(headers_num + 4);

    /* Drop special headers to their default values */
    close_connection = true;
    ResetContentLength();

    /* Loop through the headers */
    for (size_t i = 0; i < headers_num; ++i) {
        /* Get a key and a value */
        const char* const name = headers[i][0];
        const char* const value = headers[i][1];

        /* If all is OK, save the header */
        SaveHeader(name, value);
    }

    /* Return the reference to themselve */
    return *this;
}

inline HttpRequest&
HttpRequest::SetCookies(const char* const (* const cookies)[2],
                        const size_t cookies_num) {
    /* Create a new dynamic array to replace the old one */
    DynamicArray<Cookie> new_cookies(cookies_num + 2);

    /* Loop through the cookies */
    for (size_t i = 0; i < cookies_num; ++i) {
        /* Get a key and a value */
        const char* const key = cookies[i][0];
        const char* const value = cookies[i][1];

        /* Check the key and the value */
        assert(key != nullptr && strpbrk(key, "\r\n:=") == nullptr);
        assert(value == nullptr || strpbrk(value, "\r\n;") == nullptr);

        /* If all is OK, push the cookie to the array */
        new_cookies.Push({ key, value });
    }

    /* Replace the old cookies array with a new one */
    m_cookies = base::move(new_cookies);

    /* Return the reference to themselve */
    return *this;
}

inline HttpRequest& HttpRequest::AddHeader(const char* const name,
                                           const char* const value)
{ SaveHeader(name, value); return *this; }

inline HttpRequest& HttpRequest::AddCookie(const char* const key,
                                           const char* const value) {
    /* Check the key and the value */
    assert(key != nullptr && strpbrk(key, "\r\n:=") == nullptr);
    assert(value == nullptr || strpbrk(value, "\r\n;") == nullptr);

    /* Save the cookie */
    m_cookies.Push({ key, value });
    return *this;
}

inline HttpRequest& HttpRequest::SetContentLength(const uint64_t length)
noexcept { m_content_length = length; return *this; }

inline uint64_t HttpRequest::ContentLength() const
noexcept {
    assert(m_content_length != nullptr);
    return *m_content_length;
}

inline bool HttpRequest::IsChunkedEncoding() const
noexcept { return m_content_length == nullptr; }

inline void HttpRequest::SendHttp11Headers(HttpTransport& transport) {
    /* Send the request line */
    transport.RawWrite(method);
    transport.RawWrite(' ');
    transport.RawWrite(m_path);
    transport.RawWrite(' ');
    transport.RawWrite("HTTP/1.1\r\n");

    /* Send a host header */
    transport.RawWrite("Host: ");
    transport.RawWrite(domain);
    transport.RawWrite("\r\n");

    /* Set the 'Content-Length' or 'Transfer-Encoding' header */
    if (m_content_length == nullptr)
        transport.RawWrite("Transfer-Encoding: Chunked\r\n");
    else {
        transport.RawWrite("Content-Length: ");
        transport.RawWrite(String::Format("%lu", *m_content_length));
        transport.RawWrite("\r\n");
    }

    /* Set the 'Connection' header according to the 'closeConnection' flag */
    transport.RawWrite("Connection: ");
    if (close_connection)
        transport.RawWrite("Close\r\n");
    else
        transport.RawWrite("Keep-Alive\r\n");

    /* Send cookies */
    if (!m_cookies.IsEmpty()) {
        /* Send the cookie header name */
        transport.RawWrite("Cookie: ");

        /* Send all the cookies */
        for (size_t i = 0; i < m_cookies.Size();) {
            Cookie& cookie = m_cookies[i];
            transport.RawWrite(cookie.key);
            transport.RawWrite('=');
            transport.RawWrite(cookie.value);

            /* Send the delimeter */
            if (++i < m_cookies.Size()) transport.RawWrite("; ");
        }

        /* Send the EOF sequence */
        transport.RawWrite("\r\n");
    }

    /* Send the other headers */
    if (!m_headers.IsEmpty()) {
        for (size_t i = 0; i < m_headers.Size(); ++i) {
            Header& header = m_headers[i];
            transport.RawWrite(header.name);
            transport.RawWrite(": ");
            transport.RawWrite(header.value);

            /* Send the EOF sequence */
            transport.RawWrite("\r\n");
        }
    }

    /* Send yet another one EOF sequence (an empty line )
     * for the end of the headers */
    transport.RawWrite("\r\n");
}

inline HttpRequest::Header::Header(const char* const header_name,
                                   const char* const header_value) noexcept
    : name(header_name), value(header_value) {
    /* Cast the header to the lower case */
    this->name.ToLower();
}

inline HttpRequest::Cookie::Cookie(const char* const cookie_key,
                                   const char* const cookie_value) noexcept
    : key(cookie_key), value(cookie_value) { }

inline void HttpRequest::ResetContentLength()
noexcept { m_content_length = nullptr; }

inline void HttpRequest::SaveHeader(const char* const name,
                                    const char* const value) noexcept {
    /* Check for injections */
    assert(name != nullptr && strpbrk(name, "\r\n:=") == nullptr);
    assert(value != nullptr && strpbrk(value, "\r\n") == nullptr);

    /* Create a header */
    /* The header name is in the lower case now */
    Header header(name, value);

    /* Check for the special headers */
    assert(header.name != "host" &&
           header.name != "cookie" &&
           header.name != "transfer-encoding" &&
           header.name != "content-length" &&
           header.name != "connection");

    /* If there is not a special header
     * Push the header to the array */
    m_headers.Push(base::move(header));
}
