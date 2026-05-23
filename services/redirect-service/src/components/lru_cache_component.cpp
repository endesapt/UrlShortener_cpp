#include "lru_cache_component.hpp"

#include <chrono>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/server/handlers/exceptions.hpp>

namespace cppshort {

LruCacheComponent::LruCacheComponent(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : userver::cache::LruCacheComponent<std::string, std::string>(config, context),
      resolver_(context.FindComponent<ResolverRepo>(ResolverRepo::kName)) {}

std::string LruCacheComponent::DoGetByKey(const std::string& slug) {
    auto long_url=resolver_.GetFromCache(slug);
    if(!long_url.empty()){
        return long_url;
    }
    long_url=resolver_.FindBySlug(slug);
    if(long_url.empty()){
        throw userver::server::handlers::ResourceNotFound();
    }
    resolver_.SetCache(slug, long_url, std::chrono::seconds(3600));

    return long_url;
}

} // namespace cppshort
