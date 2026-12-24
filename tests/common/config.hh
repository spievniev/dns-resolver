#include "resolve.hh"

#define VERBOSE false

#define UNSIGNED_DOMAIN "unsigned.com."
static const ResolverConfig UNSIGNED_RESOLVER_CONFIG{
    .timeout_ms = 500,
    .nameserver = NameserverConfig{.address = "127.0.0.1"},
    .use_root_nameservers = false,
    .use_resolve_config = false,
    .port = 1053,
    .verbose = VERBOSE,
    .tcp = FeatureState::Disable,
    .dnssec = FeatureState::Disable,
};

#define SIGNED_DOMAIN "signed.com."
static const ResolverConfig SIGNED_RESOLVER_CONFIG{
    .timeout_ms = 500,
    .nameserver = NameserverConfig{
        .address = "127.0.0.1",
        .zone_domain = SIGNED_DOMAIN,
        .dss = {DS{
            .key_tag = 22197,
            .signing_algorithm = SigningAlgorithm::ECDSAP256SHA256,
            .digest_algorithm = DigestAlgorithm::SHA256,
            .digest = {0x11, 0xB5, 0x5D, 0x67, 0xF6, 0x98, 0x97, 0xB5, 0xAC, 0x5C, 0xF7,
                        0xF3, 0x75, 0x73, 0x00, 0x84, 0xA0, 0x3A, 0xC0, 0xAD, 0x59, 0xDA,
                        0xAD, 0xA9, 0xA9, 0x96, 0x57, 0x71, 0x82, 0x17, 0x99, 0x2D},
            .data = {},
        }},
    },
    .use_root_nameservers = false,
    .use_resolve_config = false,
    .port = 1053,
    .verbose = VERBOSE,
    .tcp = FeatureState::Disable,
    .dnssec = FeatureState::Require,
};

#define NSEC3_SIGNED_DOMAIN "nsec3-signed.com."
static const ResolverConfig NSEC3_SIGNED_RESOLVER_CONFIG {
    .timeout_ms = 500,
    .nameserver = NameserverConfig{
        .address = "127.0.0.1",
        .zone_domain = NSEC3_SIGNED_DOMAIN,
        .dss = {DS{
            .key_tag = 32475,
            .signing_algorithm = SigningAlgorithm::ECDSAP256SHA256,
            .digest_algorithm = DigestAlgorithm::SHA256,
            .digest = {0xA5, 0x29, 0xE5, 0x47, 0x63, 0xB5, 0x68, 0x6C, 0x25, 0x95, 0x16,
                        0xB6, 0x0D, 0xEA, 0x46, 0xCB, 0x42, 0xC0, 0x14, 0x15, 0xDA, 0x5C,
                        0xC6, 0xCB, 0xD1, 0x8B, 0x9C, 0x54, 0x1A, 0x99, 0x8C, 0x5D},
            .data = {},
        }},
    },
    .use_root_nameservers = false,
    .use_resolve_config = false,
    .port = 1053,
    .verbose = VERBOSE,
    .tcp = FeatureState::Disable,
    .dnssec = FeatureState::Require,
};

#define MOCK_DOMAIN "test.com."
#define MOCK_NAMESERVER_ADDRESS "127.0.0.2"
static const ResolverConfig MOCK_RESOLVER_CONFIG{
    .timeout_ms = 500,
    .nameserver = NameserverConfig{.address = MOCK_NAMESERVER_ADDRESS},
    .use_root_nameservers = false,
    .use_resolve_config = false,
    .port = 1053,
    .verbose = VERBOSE,
    .tcp = FeatureState::Disable,
    .dnssec = FeatureState::Disable,
};

static const DNSKEY MOCK_DNSKEY{
    .flags = 257,
    .is_zone_key = true,
    .is_secure_entry = true,
    .protocol = DNSKEY_PROTOCOL,
    .algorithm = SigningAlgorithm::ED25519,
    .key = {0x03, 0xa1, 0x07, 0xbf, 0xf3, 0xce, 0x10, 0xbe, 0x1d, 0x70, 0xdd, 0x18, 0xe7, 0x4b, 0xc0, 0x99,
            0x67, 0xe4, 0xd6, 0x30, 0x9b, 0xa5, 0x0d, 0x5f, 0x1d, 0xdc, 0x86, 0x64, 0x12, 0x55, 0x31, 0xb8},
    .data
    = {0x01, 0x01, 0x03, 0x0f, 0x03, 0xa1, 0x07, 0xbf, 0xf3, 0xce, 0x10, 0xbe, 0x1d, 0x70, 0xdd, 0x18, 0xe7, 0x4b,
       0xc0, 0x99, 0x67, 0xe4, 0xd6, 0x30, 0x9b, 0xa5, 0x0d, 0x5f, 0x1d, 0xdc, 0x86, 0x64, 0x12, 0x55, 0x31, 0xb8},
    .key_tag = 34259,
};

static const DS MOCK_DS{
    .key_tag = 34259,
    .signing_algorithm = SigningAlgorithm::ED25519,
    .digest_algorithm = DigestAlgorithm::SHA256,
    .digest = {0x0f, 0x4b, 0x30, 0x0f, 0x41, 0x9e, 0x86, 0x94, 0xca, 0xaa, 0x5b, 0x0f, 0x12, 0x51, 0x8d, 0xfe,
               0xfb, 0x76, 0x58, 0xbc, 0x5e, 0x22, 0x69, 0xd5, 0x67, 0x2c, 0xb0, 0x47, 0x10, 0xa4, 0xa2, 0x67},
    .data = {},
};

// Mock zone with MOCK_DNSKEY as the trust anchor and DNSSEC required.
static const ResolverConfig MOCK_SIGNED_RESOLVER_CONFIG{
    .timeout_ms = 500,
    .nameserver = NameserverConfig{
        .address = MOCK_NAMESERVER_ADDRESS,
        .zone_domain = MOCK_DOMAIN,
        .dnskeys = {MOCK_DNSKEY},
    },
    .use_root_nameservers = false,
    .use_resolve_config = false,
    .port = 1053,
    .verbose = VERBOSE,
    .tcp = FeatureState::Disable,
    .dnssec = FeatureState::Require,
};
