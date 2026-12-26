#include <string>
#include "common.hh"
#include "config.hh"
#include "mock_config.hh"
#include "resolve.hh"

MockResponse mock_response = {};

// Final label without a trailing dot must have its length checked, so request shouldn't be sent.
int main() {
    Resolver resolver{MOCK_RESOLVER_CONFIG};
    auto response = resolver.resolve(std::string(64, 'a'), RRType::A);
    ASSERT(!response.has_value());
    ASSERT(request_buffer.empty());
    return EXIT_SUCCESS;
}
