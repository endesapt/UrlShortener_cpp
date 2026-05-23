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
      bloom_filter_(context.FindComponent<BloomFilterComponent>(
          BloomFilterComponent::kName)),
      lru_cache_(context.FindComponent<LruCacheComponent>(
          LruCacheComponent::kName)) {}

std::string RedirectHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    auto slug = request.GetPathArg("slug");
    if (!bloom_filter_.MightExist(slug)) {
        throw userver::server::handlers::ResourceNotFound();
    }

    auto cache= lru_cache_.GetCache();
    auto long_url=cache.Get(slug);

    request.GetHttpResponse().SetHeader(userver::http::headers::kLocation, long_url);
    request.SetResponseStatus(userver::http::StatusCode::kFound);
    return {};
}

} // namespace cppshort
