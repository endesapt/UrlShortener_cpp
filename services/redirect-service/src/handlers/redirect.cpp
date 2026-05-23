#include "redirect.hpp"
#include "userver/http/common_headers.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/http/status_code.hpp>

namespace cppshort {

RedirectHandler::RedirectHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      repo_(context.FindComponent<ResolverRepo>(ResolverRepo::kName)),
      bloom_filter_(context.FindComponent<BloomFilterComponent>(
          BloomFilterComponent::kName)) {}

std::string RedirectHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    auto slug = request.GetPathArg("slug");
    if(!bloom_filter_.MightExist(slug)){
        throw userver::server::handlers::ResourceNotFound();
    }
    auto long_url = repo_.FindBySlug(slug);
    if (long_url == "") {
        throw userver::server::handlers::ResourceNotFound();
    }
    request.GetHttpResponse().SetHeader(userver::http::headers::kLocation, long_url);
    request.SetResponseStatus(userver::http::StatusCode::kFound);
    return {};
}

} // namespace cppshort
