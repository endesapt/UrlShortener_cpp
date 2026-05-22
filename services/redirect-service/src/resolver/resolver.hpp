#pragma once

#include <userver/components/component_base.hpp>
#include <userver/storages/postgres/cluster.hpp>

namespace cppshort {

class ResolverRepo final : public userver::components::ComponentBase {
public:
    static constexpr std::string_view kName = "resolver-repo";

    ResolverRepo(const userver::components::ComponentConfig& config,
                 const userver::components::ComponentContext& context);

    /**
     * @brief Найти long_url по slug.
     * @return long_url или пустая строка если не найдено
     */
    std::string FindBySlug(std::string_view slug) const;

private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
};

} // namespace cppshort
