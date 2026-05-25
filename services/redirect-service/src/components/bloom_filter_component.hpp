#pragma once

#include <userver/cache/caching_component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/engine/mutex.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/yaml_config/schema.hpp>

#include <bloom_filter.hpp>

namespace cppshort {

/**
 * @brief Периодически перестраиваемый Bloom filter всех активных slug.
 *
 * Наследует CachingComponentBase<BloomFilter> из userver:
 *   - Фоновое обновление по таймеру (update-interval в config.yaml)
 *   - Атомарный снапшот через Get() — чтение без блокировок
 *   - Встроенные метрики (update duration, errors, snapshot age)
 *
 * Использование в handler:
 *   if (!bloom.MightExist(slug)) throw ResourceNotFound();
 */
class BloomFilterComponent final
    : public userver::components::CachingComponentBase<BloomFilter> {
public:
    static constexpr std::string_view kName = "bloom-filter";

    BloomFilterComponent(const userver::components::ComponentConfig& config,
                         const userver::components::ComponentContext& context);

    ~BloomFilterComponent() override;

    /**
     * @brief Быстрая проверка: возможно ли присутствие slug.
     * @return false — slug точно не существует (гарантия)
     * @return true  — slug вероятно существует (проверять дальше в БД)
     *
     * Потокобезопасно: читает atomic shared_ptr снапшота.
     */
    [[nodiscard]] bool MightExist(std::string_view slug) const;

    void AddSlug(std::string_view slug);

    bool MayReturnNull() const override;

    static userver::yaml_config::Schema GetStaticConfigSchema();

private:
    /**
     * @brief Фоновое обновление: SELECT slug → построить новый BloomFilter → Set().
     *
     * Вызывается периодически в отдельном потоке userver.
     * Не конкурентно сам с собой — userver гарантирует последовательность.
     */
    void Update(userver::cache::UpdateType type,
                const std::chrono::system_clock::time_point& last_update,
                const std::chrono::system_clock::time_point& now,
                userver::cache::UpdateStatisticsScope& stats_scope) override;

    userver::storages::postgres::ClusterPtr pg_cluster_;
    std::size_t capacity_;
    double error_rate_;
    mutable userver::engine::Mutex update_mutex_;
};

} // namespace cppshort
