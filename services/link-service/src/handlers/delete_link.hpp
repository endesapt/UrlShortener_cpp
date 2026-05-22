#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

#include "repo/link_repo.hpp"

namespace cppshort {

class DeleteLinkHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "delete-link-handler";

    DeleteLinkHandler(const userver::components::ComponentConfig& config,
                      const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

private:
    LinkRepo& repo_;
};

} // namespace cppshort
