#include "redirect.hpp"
#include "userver/http/common_headers.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/http/status_code.hpp>
#include <userver/server/handlers/exceptions.hpp>

namespace cppshort {

RedirectHandler::RedirectHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      rate_limiter_(context.FindComponent<IpRateLimiterComponent>(
          IpRateLimiterComponent::kName)),
      bloom_filter_(context.FindComponent<BloomFilterComponent>(
          BloomFilterComponent::kName)),
      lru_cache_(context.FindComponent<LruCacheComponent>(
          LruCacheComponent::kName)) {}

std::string RedirectHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {

    auto client_ip = request.GetRemoteAddress().PrimaryAddressString();
    if (!rate_limiter_.Allow(client_ip)) {
        throw userver::server::handlers::ExceptionWithCode<
            userver::server::handlers::HandlerErrorCode::kTooManyRequests>();
    }

    auto slug = request.GetPathArg("slug");
    if (!bloom_filter_.MightExist(slug)) {
        throw userver::server::handlers::ResourceNotFound();
    }

    auto long_url = lru_cache_.GetCache().Get(slug);

    request.GetHttpResponse().SetHeader(userver::http::headers::kLocation, long_url);
    request.SetResponseStatus(userver::http::StatusCode::kFound);
    return {};
}

} // namespace cppshort
