#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

#include "repo/link_repo.hpp"

namespace cppshort {

/**
 * @brief Handler: GET /api/links/:slug
 *
 * Возвращает информацию о ссылке по slug.
 * Response: {"slug": "aB3xZ9", "long_url": "https://github.com"}
 *
 * Если slug не найден — HTTP 404 (ResourceNotFound из LinkRepo).
 */
class GetLinkHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "get-link-handler";

    GetLinkHandler(const userver::components::ComponentConfig& config,
                   const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

private:
    LinkRepo& repo_;
};

} // namespace cppshort
