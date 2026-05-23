#pragma once

#include <string_view>
#include <userver/components/component_base.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/redis/component.hpp>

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

    /**
     * @brief Проверить Redis (L2 cache) по slug.
     * @return long_url из Redis или пустая строка если не найдено
     */
    std::string GetFromCache(std::string_view slug) const;

    /**
     * @brief Записать slug → long_url в Redis с TTL.
     * @param ttl_seconds время жизни записи в секундах (0 = бесконечно)
     */
    void SetCache(std::string slug, std::string long_url, std::chrono::seconds ttl) const;

private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
    std::shared_ptr<userver::storages::redis::Client> redis_client_;
    userver::storages::redis::CommandControl command_control_;
};

} // namespace cppshort
