#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

#include "components/bloom_filter_component.hpp"
#include "components/lru_cache_component.hpp"
#include "components/rate_limiter_component.hpp"

namespace cppshort {

class RedirectHandler final : public userver::server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "redirect-handler";

    RedirectHandler(const userver::components::ComponentConfig& config,
                    const userver::components::ComponentContext& context);

    std::string HandleRequestThrow(
        const userver::server::http::HttpRequest& request,
        userver::server::request::RequestContext& context) const override;

private:
    IpRateLimiterComponent& rate_limiter_;
    BloomFilterComponent& bloom_filter_;
    LruCacheComponent& lru_cache_;
};

} // namespace cppshort
