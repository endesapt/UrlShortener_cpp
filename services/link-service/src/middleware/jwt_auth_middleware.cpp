#include "jwt_auth_middleware.hpp"
#include "jwt_auth.hpp"

#include <userver/server/handlers/exceptions.hpp>
#include <userver/server/http/http_status.hpp>

namespace cppshort {

JwtAuthMiddleware::JwtAuthMiddleware(
    const userver::server::handlers::HttpHandlerBase& handler,
    const userver::components::ComponentContext& context)
    : handler_(handler)
    , jwt_validator_(context.FindComponent<JwtValidator>(JwtValidator::kName)) {}

void JwtAuthMiddleware::HandleRequest(
    userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext& context) const {
    const auto& path = request.GetUrl();

    // Пропускаем auth для не-API путей (например, /ping)
    if (path.size() < 4 || path.substr(0, 4) != "/api") {
        Next(request, context);
        return;
    }

    auto auth_header = request.GetHeader("Authorization");
    if (!jwt_validator_.ValidateBearer(auth_header)) {
        // Auth failed — возвращаем 401 и НЕ вызываем Next()
        auto& response = request.GetHttpResponse();
        response.SetStatus(userver::server::http::HttpStatus::kUnauthorized);
        return;
    }

    // Auth OK — передаём управление следующему middleware/handler
    Next(request, context);
}

JwtAuthMiddlewareFactory::JwtAuthMiddlewareFactory(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpMiddlewareFactoryBase(config, context)
    , context_(context) {}

std::unique_ptr<userver::server::middlewares::HttpMiddlewareBase>
JwtAuthMiddlewareFactory::Create(
    const userver::server::handlers::HttpHandlerBase& handler,
    userver::yaml_config::YamlConfig) const {
    return std::make_unique<JwtAuthMiddleware>(handler, context_);
}

} // namespace cppshort
