#include "login.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include <userver/server/http/http_status.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include <openssl/bio.h>
#include <openssl/buffer.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>

#include <chrono>
#include <cstring>

namespace cppshort {

namespace {

std::string Base64UrlEncode(std::string_view data) {
    BIO* bio = BIO_new(BIO_f_base64());
    BIO* bmem = BIO_new(BIO_s_mem());
    bio = BIO_push(bio, bmem);
    BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);

    BIO_write(bio, data.data(), static_cast<int>(data.size()));
    BIO_flush(bio);

    BUF_MEM* bptr;
    BIO_get_mem_ptr(bio, &bptr);

    std::string result(bptr->data, bptr->length);
    BIO_free_all(bio);

    for (auto& c : result) {
        if (c == '+') c = '-';
        else if (c == '/') c = '_';
    }

    while (!result.empty() && result.back() == '=') {
        result.pop_back();
    }

    return result;
}

std::string HmacSha256(std::string_view data, std::string_view key) {
    unsigned char result[EVP_MAX_MD_SIZE];
    unsigned int result_len = 0;

    HMAC(EVP_sha256(),
         key.data(), static_cast<int>(key.size()),
         reinterpret_cast<const unsigned char*>(data.data()), data.size(),
         result, &result_len);

    return std::string(reinterpret_cast<char*>(result), result_len);
}

} // namespace

LoginHandler::LoginHandler(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context)
    , jwt_secret_(config["jwt-secret"].As<std::string>())
{
    auto users_json = config["users"].As<userver::formats::json::Value>();
    for (auto it = users_json.begin(); it != users_json.end(); ++it) {
        users_[it.GetName()] = it->As<std::string>();
    }
}

std::string LoginHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    auto body = userver::formats::json::FromString(request.RequestBody());
    auto username = body["username"].As<std::string>();
    auto password = body["password"].As<std::string>();

    if (!ValidateCredentials(username, password)) {
        throw userver::server::handlers::ExceptionWithCode<
            userver::server::handlers::HandlerErrorCode::kUnauthorized>();
    }

    auto token = GenerateJwt(username);

    userver::formats::json::ValueBuilder response;
    response["token"] = token;
    return userver::formats::json::ToString(response.ExtractValue());
}

bool LoginHandler::ValidateCredentials(std::string_view username,
                                       std::string_view password) const {
    auto it = users_.find(std::string{username});
    if (it == users_.end()) {
        return false;
    }
    return it->second == password;
}

std::string LoginHandler::GenerateJwt(std::string_view username) const {
    auto now = std::chrono::system_clock::now();
    auto now_sec = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch()).count();
    auto exp_sec = now_sec + 86400;

    userver::formats::json::ValueBuilder header;
    header["alg"] = "HS256";
    header["typ"] = "JWT";

    userver::formats::json::ValueBuilder payload;
    payload["sub"] = std::string{username};
    payload["iat"] = now_sec;
    payload["exp"] = exp_sec;

    auto header_json = userver::formats::json::ToString(header.ExtractValue());
    auto payload_json = userver::formats::json::ToString(payload.ExtractValue());

    auto encoded_header = Base64UrlEncode(header_json);
    auto encoded_payload = Base64UrlEncode(payload_json);

    auto signature_input = encoded_header + "." + encoded_payload;
    auto signature = HmacSha256(signature_input, jwt_secret_);
    auto encoded_signature = Base64UrlEncode(signature);

    return signature_input + "." + encoded_signature;
}

userver::yaml_config::Schema LoginHandler::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<HttpHandlerBase>(R"(
        type: object
        description: Login handler config
        additionalProperties: false
        properties:
            jwt-secret:
                type: string
                description: JWT signing secret
            users:
                type: object
                description: Map of username to password
                properties: {}
                additionalProperties:
                    type: string
                    description: Password for the user
    )");
}

} // namespace cppshort
