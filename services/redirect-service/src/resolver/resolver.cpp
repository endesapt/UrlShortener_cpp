#include "resolver.hpp"

#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>

namespace cppshort {

ResolverRepo::ResolverRepo(const userver::components::ComponentConfig &config,
                           const userver::components::ComponentContext &context)
    : ComponentBase(config, context),
      pg_cluster_(
          context
              .FindComponent<userver::components::Postgres>("postgres-database")
              .GetCluster()) {}

std::string ResolverRepo::FindBySlug(std::string_view slug) const {
  auto result = pg_cluster_->Execute(
      userver::storages::postgres::ClusterHostType::kSlaveOrMaster,
      "SELECT long_url FROM links WHERE slug = $1 AND is_active = true", slug);
  if (result.IsEmpty()) {
    return "";
  }
  return result.AsSingleRow<std::string>();
}

} // namespace cppshort
