#pragma once

#include <userver/components/component_base.hpp>
#include <userver/storages/postgres/cluster.hpp>

namespace cppshort {

/**
 * @brief PostgreSQL репозиторий для таблицы links.
 *
 * userver component: наследуется от ComponentBase,
 * регистрируется в main.cpp через Append<LinkRepo>().
 */
class LinkRepo final : public userver::components::ComponentBase {
public:
    static constexpr std::string_view kName = "link-repo";

    LinkRepo(const userver::components::ComponentConfig& config,
             const userver::components::ComponentContext& context);

    /**
     * @brief Создать запись в БД.
     * @param id Snowflake ID (BIGINT)
     * @param slug короткий идентификатор (base62 от id)
     * @param long_url оригинальный URL
     * @return true если создано
     */
    bool Create(std::int64_t id, std::string_view slug, std::string_view long_url);

    /**
     * @brief Найти URL по slug.
     * @return long_url или пустая строка если не найдено
     */
    std::string FindBySlug(std::string_view slug) const;

    /**
     * @brief Удалить ссылку.
     * @return true если удалено
     */
    bool DeleteBySlug(std::string_view slug);

private:
    userver::storages::postgres::ClusterPtr pg_cluster_;
};

} // namespace cppshort
