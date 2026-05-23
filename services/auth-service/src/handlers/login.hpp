#pragma once

#include <unordered_map>

#include <userver/server/handlers/http_handler_base.hpp>

namespace cppshort {

class LoginHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "login-handler";

    LoginHandler(const userver::components::ComponentConfig& config,
                 const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

    static userver::yaml_config::Schema GetStaticConfigSchema();

private:
    [[nodiscard]] bool ValidateCredentials(std::string_view username,
                                            std::string_view password) const;

    [[nodiscard]] std::string GenerateJwt(std::string_view username) const;

    std::string jwt_secret_;
    std::unordered_map<std::string, std::string> users_;
};

} // namespace cppshort
