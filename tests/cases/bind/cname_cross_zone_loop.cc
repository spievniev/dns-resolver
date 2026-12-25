#include <chrono>
#include "common.hh"
#include "config.hh"
#include "resolve.hh"

/// xloop-a CNAME xloop-b.signed.com.
/// xloop-b CNAME xloop-a.unsigned.com.

// CNAME loop spans more than one response:
// xloop-a.unsigned.com. -> xloop-b.signed.com. -> xloop-a.unsigned.com.
int main() {
    auto config{UNSIGNED_RESOLVER_CONFIG};
    config.timeout_ms = 5000;
    Resolver resolver{config};

    auto start = std::chrono::steady_clock::now();
    auto response = resolver.resolve("xloop-a." UNSIGNED_DOMAIN, RRType::A);
    auto elapsed = std::chrono::steady_clock::now() - start;

    ASSERT(!response.has_value());
    ASSERT(elapsed < std::chrono::milliseconds(1000));
    return EXIT_SUCCESS;
}
