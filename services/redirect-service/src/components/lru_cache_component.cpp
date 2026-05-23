#include "lru_cache_component.hpp"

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
    auto long_url=resolver_.FindBySlug(slug);
    if (long_url==""){
        throw userver::server::handlers::ResourceNotFound();
    }
    return long_url; 
}

} // namespace cppshort
