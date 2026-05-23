#include "resolver.hpp"
#include "fmt/core.h"
#include "userver/storages/redis/client.hpp"
#include "userver/storages/redis/command_control.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/storages/redis/command_options.hpp>

namespace cppshort {

ResolverRepo::ResolverRepo(const userver::components::ComponentConfig &config,
                           const userver::components::ComponentContext &context)
    : ComponentBase(config, context),
      pg_cluster_(
          context
              .FindComponent<userver::components::Postgres>("postgres-database")
              .GetCluster()),
      command_control_(std::chrono::seconds{15}, std::chrono::seconds{60}, 4) {
    // Redis опционален: если компонент не зарегистрирован (тесты без Redis),
    // работаем только с PostgreSQL
    try {
        redis_client_ =
            context
                .FindComponent<userver::components::Redis>()
                .GetClient("cppshort_cache");
    } catch (const std::exception&) {
        redis_client_ = nullptr;
    }
}

std::string ResolverRepo::FindBySlug(std::string_view slug) const {
  auto result = pg_cluster_->Execute(
      userver::storages::postgres::ClusterHostType::kSlaveOrMaster,
      "SELECT long_url FROM links WHERE slug = $1 AND is_active = true", slug);
  if (result.IsEmpty()) {
    return "";
  }
  return result.AsSingleRow<std::string>();
}

std::string ResolverRepo::GetFromCache(std::string_view slug) const {
    if (!redis_client_) {
        return "";
    }
    auto key = fmt::format("link:{}", slug);
    auto long_url = redis_client_->Get(key, command_control_).Get();
    if (!long_url.has_value()) {
        return "";
    }
    return long_url.value();
}

void ResolverRepo::SetCache(std::string slug, std::string long_url, std::chrono::seconds ttl) const {
    if (!redis_client_) {
        return;
    }
    auto key = fmt::format("link:{}", slug);
    redis_client_->Set(key, long_url, ttl, command_control_).Get();
}

} // namespace cppshort
