#include "bloom_filter_component.hpp"

#include <mutex>

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

namespace cppshort {

BloomFilterComponent::BloomFilterComponent(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : CachingComponentBase(config, context),
      pg_cluster_(
          context
              .FindComponent<userver::components::Postgres>("postgres-database")
              .GetCluster()),
      capacity_(config["capacity"].As<std::size_t>(1'000'000)),
      error_rate_(config["error_rate"].As<double>(0.01)) {
    CacheUpdateTrait::StartPeriodicUpdates();
}

BloomFilterComponent::~BloomFilterComponent() {
    CacheUpdateTrait::StopPeriodicUpdates();
}

bool BloomFilterComponent::MayReturnNull() const {
    return true;
}

userver::yaml_config::Schema BloomFilterComponent::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<userver::components::CachingComponentBase<BloomFilter>>(R"(
type: object
description: Bloom filter cache for active slugs
additionalProperties: false
properties:
    capacity:
        type: integer
        description: expected number of elements in the filter
    error_rate:
        type: number
        description: desired false positive rate, e.g. 0.01 for 1%
)");
}

bool BloomFilterComponent::MightExist(std::string_view slug) const {
    auto snapshot = GetUnsafe();
    if (!snapshot) {
        return true;
    }
    return snapshot->MightExist(slug);
}

void BloomFilterComponent::AddSlug(std::string_view slug) {
    std::lock_guard<userver::engine::Mutex> lock(update_mutex_);

    auto snapshot = GetUnsafe();
    BloomFilter filter = snapshot ? *snapshot : BloomFilter(capacity_, error_rate_);
    filter.Add(slug);
    Set(std::move(filter));
}

void BloomFilterComponent::Update(
    [[maybe_unused]] userver::cache::UpdateType type,
    [[maybe_unused]] const std::chrono::system_clock::time_point& last_update,
    [[maybe_unused]] const std::chrono::system_clock::time_point& now,
    userver::cache::UpdateStatisticsScope& stats_scope) {
    auto result = pg_cluster_->Execute(
          userver::storages::postgres::ClusterHostType::kSlaveOrMaster,
          "SELECT slug FROM links WHERE is_active = true");
    auto rows = result.AsSetOf<std::string>();
    BloomFilter filter(capacity_, error_rate_);
    for (const auto& slug : rows) {
        filter.Add(slug);
    }
    stats_scope.Finish(filter.BitCount());
    {
        std::lock_guard<userver::engine::Mutex> lock(update_mutex_);
        Set(std::move(filter));
    }
}

} // namespace cppshort
