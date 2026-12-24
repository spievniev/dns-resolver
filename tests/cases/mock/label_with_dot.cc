#include "common.hh"
#include "config.hh"
#include "mock_config.hh"
#include "resolve.hh"

// Answer contains a 3-byte label "a.b", which must not be parsed as 2 1-byte labels a and b.
MockResponse mock_response = {
    .answers = {
        0x03, 0x61, 0x2e, 0x62, 0x04, 0x74, 0x65, 0x73, 0x74, 0x03, 0x63, 0x6f, 0x6d, 0x00, 0x00, 0x01,
        0x00, 0x01, 0x00, 0x00, 0x01, 0x2c, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04,
    },
    .answers_count = 1,
};

int main() {
    Resolver resolver{MOCK_RESOLVER_CONFIG};
    auto response = resolver.resolve("a.b." MOCK_DOMAIN, RRType::A);
    ASSERT(!response.has_value() || response->empty());
    return EXIT_SUCCESS;
}
