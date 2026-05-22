#include "delete_link.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/http/status_code.hpp>

namespace cppshort {

DeleteLinkHandler::DeleteLinkHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      repo_(context.FindComponent<LinkRepo>(LinkRepo::kName)) {}

std::string DeleteLinkHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    auto slug = request.GetPathArg("slug");


    auto deleted = repo_.DeleteBySlug(slug);
    if(!deleted){
        throw userver::server::handlers::ResourceNotFound();
    }
    request.SetResponseStatus(userver::http::StatusCode::kNoContent);
    return {};
}

} // namespace cppshort
