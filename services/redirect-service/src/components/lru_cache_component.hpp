#pragma once

#include <userver/cache/lru_cache_component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>

#include "resolver/resolver.hpp"

namespace cppshort {

/**
 * @brief L1 in-process LRU cache для slug → long_url.
 *
 * Наследует cache::LruCacheComponent из userver:
 *   - Sharded NWayLRU внутри — конкурентный доступ без глобального мьютекса
 *   - DoGetByKey() вызывается автоматически на cache miss
 *   - Бесплатные Prometheus-метрики (hit ratio, miss count)
 *   - Автоматический сброс через testsuite invalidate_caches()
 *
 * Read-through цепочка:
 *   GET /{slug} → bloom filter → LruCacheComponent::GetCache().Get(slug)
 *     → cache HIT: возвращаем long_url из памяти (~ns)
 *     → cache MISS: DoGetByKey() → ResolverRepo::FindBySlug() → PostgreSQL
 */
class LruCacheComponent final
    : public userver::cache::LruCacheComponent<std::string, std::string> {
public:
    static constexpr std::string_view kName = "lru-cache";

    LruCacheComponent(const userver::components::ComponentConfig& config,
                      const userver::components::ComponentContext& context);

private:
    /**
     * @brief Read-through: вызывается ТОЛЬКО на cache miss.
     *
     * Шаги:
     *   1. Запросить long_url у ResolverRepo (PostgreSQL)
     *   2. Если не найдено — бросить ResourceNotFound
     *   3. Вернуть long_url (LruCacheComponent сам положит его в кэш)
     */
    std::string DoGetByKey(const std::string& slug) override;

    ResolverRepo& resolver_;
};

} // namespace cppshort
