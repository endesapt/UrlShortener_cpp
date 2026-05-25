#pragma once

#include <memory>
#include <string>
#include <string_view>

#include <userver/components/component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/redis/client.hpp>
#include <userver/storages/redis/command_control.hpp>
#include <userver/yaml_config/schema.hpp>

namespace cppshort {

class SlugEventPublisher final : public userver::components::ComponentBase {
public:
    static constexpr std::string_view kName = "slug-event-publisher";

    SlugEventPublisher(const userver::components::ComponentConfig& config,
                       const userver::components::ComponentContext& context);

    void PublishSlugCreated(std::string_view slug) const;

    static userver::yaml_config::Schema GetStaticConfigSchema();

private:
    std::shared_ptr<userver::storages::redis::Client> redis_client_;
    userver::storages::redis::CommandControl command_control_;
    std::string channel_;
};

}  // namespace cppshort
