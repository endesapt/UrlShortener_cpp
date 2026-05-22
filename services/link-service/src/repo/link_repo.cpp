#include "link_repo.hpp"
#include "userver/server/handlers/exceptions.hpp"
#include "userver/storages/postgres/cluster_types.hpp"

#include <stdexcept>
#include <string>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/postgres/component.hpp>

namespace cppshort {

LinkRepo::LinkRepo(const userver::components::ComponentConfig& config,
                   const userver::components::ComponentContext& context)
    : ComponentBase(config, context)
    , pg_cluster_(context.FindComponent<userver::components::Postgres>("postgres-database").GetCluster())
{
}

bool LinkRepo::Create(std::string_view slug, std::string_view long_url) {

    auto result = pg_cluster_->Execute(
        userver::storages::postgres::ClusterHostType::kMaster,
        "INSERT INTO links (slug, long_url) VALUES ($1, $2) "
        "ON CONFLICT (slug) DO NOTHING RETURNING true",
        slug, long_url);
    return !result.IsEmpty();
}

std::string LinkRepo::FindBySlug(std::string_view slug) const {
    auto result = pg_cluster_->Execute(
        userver::storages::postgres::ClusterHostType::kSlaveOrMaster,
        "SELECT long_url FROM links WHERE slug = $1 AND is_active = true",
        slug
    );
    if (result.IsEmpty()){
        throw userver::server::handlers::ResourceNotFound();
    }
    return result.AsSingleRow<std::string>();
}

bool LinkRepo::DeleteBySlug(std::string_view slug) {
    auto result = pg_cluster_->Execute(
        userver::storages::postgres::ClusterHostType::kMaster,
        "UPDATE links SET is_active = false WHERE slug = $1 AND is_active = true",
        slug
    );
    return result.RowsAffected() > 0;
}

} // namespace cppshort
