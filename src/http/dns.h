#pragma once

#include "exception/http_exception.h"
#include "trait/class_traits.h"
#include "util/logger.h"
#include "type/string.h"

#include <arpa/inet.h>
#include <cassert>
#include <netdb.h>

class DNS final {
public:
    PREVENT_INSTANTIATION(DNS);

    [[nodiscard]]
    static sockaddr_in Resolve(const char* hostname);
};

inline sockaddr_in DNS::Resolve(const char* const hostname) {
    assert(hostname != nullptr && !base::streq(hostname, ""));

    /* Setting up hints : 1 entry + IPv4 only */
    addrinfo hints;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    /* Perform DNS lookup */
    addrinfo* info;
    INFO_LOG("Resolving the domain: %s", hostname);
    if (getaddrinfo(hostname, nullptr, &hints, &info) != 0 || info == nullptr)
        throw HttpException("Failed to resolve the ip");

    /* Save the result to the stack */
    sockaddr_in addr = *(sockaddr_in*)info->ai_addr;
    TRACE_LOG("Domain resolved: %s -> %s", hostname, inet_ntoa(addr.sin_addr));

    /* Free the memory */
    freeaddrinfo(info);

    /* Return the result */
    return addr;
}
