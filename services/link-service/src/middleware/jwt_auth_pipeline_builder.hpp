#pragma once

#include <userver/server/middlewares/configuration.hpp>

namespace cppshort {

/**
 * @brief Pipeline builder, который добавляет jwt-auth-middleware
 *        к стандартному server pipeline для API handler'ов.
 */
class JwtAuthPipelineBuilder final : public userver::server::middlewares::HandlerPipelineBuilder {
public:
    using userver::server::middlewares::HandlerPipelineBuilder::HandlerPipelineBuilder;

private:
    userver::server::middlewares::MiddlewaresList BuildPipeline(
        userver::server::middlewares::MiddlewaresList server_middleware_pipeline) const override;
};

} // namespace cppshort
