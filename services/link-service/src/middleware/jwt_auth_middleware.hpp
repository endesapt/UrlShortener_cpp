#pragma once

#include <string_view>

#include <userver/components/component_context.hpp>
#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/server/middlewares/http_middleware_base.hpp>

namespace cppshort {

class JwtValidator;

/**
 * @brief JWT auth middleware для link-service.
 *
 * Проверяет Authorization: Bearer <token> для всех запросов к /api/*.
 * Для остальных путей (например, /ping) — пропускает без проверки.
 */
class JwtAuthMiddleware final : public userver::server::middlewares::HttpMiddlewareBase {
public:
    static constexpr std::string_view kName = "jwt-auth-middleware";

    JwtAuthMiddleware(const userver::server::handlers::HttpHandlerBase& handler,
                      const userver::components::ComponentContext& context);

private:
    void HandleRequest(userver::server::http::HttpRequest& request,
                       userver::server::request::RequestContext& context) const override;

    const userver::server::handlers::HttpHandlerBase& handler_;
    const JwtValidator& jwt_validator_;
};

class JwtAuthMiddlewareFactory final
    : public userver::server::middlewares::HttpMiddlewareFactoryBase {
public:
    static constexpr std::string_view kName = JwtAuthMiddleware::kName;

    JwtAuthMiddlewareFactory(const userver::components::ComponentConfig& config,
                             const userver::components::ComponentContext& context);

private:
    std::unique_ptr<userver::server::middlewares::HttpMiddlewareBase> Create(
        const userver::server::handlers::HttpHandlerBase& handler,
        userver::yaml_config::YamlConfig middleware_config) const override;

    const userver::components::ComponentContext& context_;
};

} // namespace cppshort
