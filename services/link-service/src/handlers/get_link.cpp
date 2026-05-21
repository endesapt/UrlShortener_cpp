#include "get_link.hpp"
#include "fmt/core.h"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/http/status_code.hpp>

namespace cppshort {

GetLinkHandler::GetLinkHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      repo_(context.FindComponent<LinkRepo>(LinkRepo::kName)) {}

std::string GetLinkHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    
    auto slug = request.GetPathArg("slug");

    auto long_url=repo_.FindBySlug(slug);

    userver::formats::json::ValueBuilder response_builder;
    response_builder["slug"] = slug;
    response_builder["long_url"] = long_url;

    auto response = userver::formats::json::ToString(response_builder.ExtractValue());
    return response;
}

} // namespace cppshort
