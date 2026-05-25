#pragma once

#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/storages/postgres/cluster.hpp>

#include "components/slug_event_publisher.hpp"
#include "repo/link_repo.hpp"
#include "snowflake.hpp"

namespace cppshort {

/**
 * @brief Handler: POST /api/links
 *
 * Создаёт короткую ссылку.
 * Request:  {"long_url": "https://github.com"}
 * Response: {"slug": "aB3xZ9", "long_url": "https://github.com", "created_at": "..."}
 */
class CreateLinkHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "create-link-handler";

    CreateLinkHandler(const userver::components::ComponentConfig& config,
                      const userver::components::ComponentContext& context);

    static userver::yaml_config::Schema GetStaticConfigSchema();

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

private:
    LinkRepo& repo_;
    SlugEventPublisher& slug_event_publisher_;
    mutable SnowflakeGenerator snowflake_;
};

} // namespace cppshort
