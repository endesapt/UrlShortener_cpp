#pragma once

#include <memory>
#include <string>
#include <string_view>

#include <userver/components/component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/storages/redis/subscribe_client.hpp>
#include <userver/storages/redis/subscription_token.hpp>
#include <userver/yaml_config/schema.hpp>

#include "components/bloom_filter_component.hpp"

namespace cppshort {

class SlugEventsSubscriber final : public userver::components::ComponentBase {
public:
    static constexpr std::string_view kName = "slug-events-subscriber";

    SlugEventsSubscriber(const userver::components::ComponentConfig& config,
                         const userver::components::ComponentContext& context);

    static userver::yaml_config::Schema GetStaticConfigSchema();

private:
    void OnMessage(const std::string& channel, const std::string& message);

    BloomFilterComponent& bloom_filter_;
    std::shared_ptr<userver::storages::redis::SubscribeClient> subscribe_client_;
    userver::storages::redis::SubscriptionToken subscription_token_;
    std::string channel_;
};

}  // namespace cppshort
