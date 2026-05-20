#pragma once

#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/storages/postgres/cluster.hpp>

#include "repo/link_repo.hpp"

namespace cppshort {

/**
 * @brief Handler: POST /api/links
 *
 * Создаёт короткую ссылку.
 * Request:  {"long_url": "https://github.com"}
 * Response: {"slug": "aB3xZ9", "long_url": "https://github.com", "created_at": "..."}
 *
 * TODO(1): добавить JWT auth middleware (Stage 2)
 */
class CreateLinkHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "create-link-handler";

    CreateLinkHandler(const userver::components::ComponentConfig& config,
                      const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

private:
    LinkRepo& repo_;
};

} // namespace cppshort
