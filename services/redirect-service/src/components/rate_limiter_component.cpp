#include "rate_limiter_component.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/logging/log.hpp>

namespace cppshort {

IpRateLimiterComponent::IpRateLimiterComponent(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : LruCacheComponent(config, context)
    , rate_per_sec_(config["rate-per-sec"].As<double>(100.0))
    , burst_(config["burst"].As<double>(200.0)) {}

bool IpRateLimiterComponent::Allow(const std::string& ip) {

    auto bucket = GetCache().Get(std::string{ip});
    return bucket->Allow();
}

std::shared_ptr<TokenBucket> IpRateLimiterComponent::DoGetByKey([[maybe_unused]]const std::string& ip) {
    return std::make_shared<TokenBucket>(rate_per_sec_, burst_);
}

} // namespace cppshort
