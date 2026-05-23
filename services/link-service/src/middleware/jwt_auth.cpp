#include "jwt_auth.hpp"
#include "userver/crypto/base64.hpp"
#include "userver/crypto/exception.hpp"
#include "userver/crypto/hash.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include <openssl/evp.h>
#include <openssl/hmac.h>

#include <chrono>

namespace cppshort {

JwtValidator::JwtValidator(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context)
    : ComponentBase(config, context)
    , jwt_secret_(config["jwt-secret"].As<std::string>()) {}

bool JwtValidator::ValidateBearer(std::string_view auth_header) const {
    if (auth_header.size() < 7 || auth_header.substr(0, 7) != "Bearer ") {
        return false;
    }
    auto token = auth_header.substr(7);

    return VerifyJwt(token);
}

bool JwtValidator::VerifyJwt(std::string_view token) const {
    const auto first_dot = token.find('.');
    if (first_dot == std::string_view::npos) {
        return false;
    }

    const auto second_dot = token.find('.', first_dot + 1);
    if (second_dot == std::string_view::npos) {
        return false;
    }

    if (token.find('.', second_dot + 1) != std::string_view::npos) {
        return false;
    }

    const std::string_view payload = token.substr(first_dot + 1, second_dot - first_dot - 1);
    const std::string_view signature = token.substr(second_dot + 1);

    const std::string signature_input{token.substr(0, second_dot)};

    try {
        const std::string expected_sig_raw = userver::crypto::hash::HmacSha256(
            jwt_secret_,
            signature_input,
            userver::crypto::hash::OutputEncoding::kBinary
        );

        const std::string expected_sig_b64 = userver::crypto::base64::Base64UrlEncode(
            expected_sig_raw,
            userver::crypto::base64::Pad::kWithout
        );

        if (expected_sig_b64 != signature) {
            return false;
        }

        const std::string payload_json = userver::crypto::base64::Base64UrlDecode(payload);
        const auto json = ::userver::formats::json::FromString(payload_json);

        if (!json.HasMember("exp")) {
            return false;
        }

        const auto exp = json["exp"].As<std::int64_t>();
        const auto now = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();

        if (exp <= now) {
            return false;
        }

        return true;
    } catch (const userver::crypto::CryptoException&) {
        return false;
    } catch (const ::userver::formats::json::Exception&) {
        return false;
    }
}

userver::yaml_config::Schema JwtValidator::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<userver::components::ComponentBase>(R"(
        type: object
        description: JWT validator component config
        additionalProperties: false
        properties:
            jwt-secret:
                type: string
                description: JWT signing secret for HS256 verification
    )");
}

} // namespace cppshort
