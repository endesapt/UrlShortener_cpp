#include "jwt_auth_pipeline_builder.hpp"
#include "jwt_auth_middleware.hpp"

namespace cppshort {

userver::server::middlewares::MiddlewaresList JwtAuthPipelineBuilder::BuildPipeline(
    userver::server::middlewares::MiddlewaresList server_middleware_pipeline) const {
    // Добавляем jwt-auth-middleware в конец server pipeline
    server_middleware_pipeline.emplace_back(JwtAuthMiddleware::kName);
    return server_middleware_pipeline;
}

} // namespace cppshort
