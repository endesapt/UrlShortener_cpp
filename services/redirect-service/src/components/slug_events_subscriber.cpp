#include "slug_events_subscriber.hpp"

#include <userver/logging/log.hpp>
#include <userver/storages/redis/component.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

namespace cppshort {

SlugEventsSubscriber::SlugEventsSubscriber(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : ComponentBase(config, context),
      bloom_filter_(context.FindComponent<BloomFilterComponent>(
          BloomFilterComponent::kName)),
      channel_(config["channel"].As<std::string>("slug-created")) {
    try {
        subscribe_client_ =
            context.FindComponent<userver::components::Redis>().GetSubscribeClient(
                config["redis-db"].As<std::string>("cppshort_pubsub"));
        subscription_token_ = subscribe_client_->Subscribe(
            channel_,
            [this](const std::string& channel, const std::string& message) {
                OnMessage(channel, message);
            });
    } catch (const std::exception& ex) {
        LOG_WARNING() << "SlugEventsSubscriber disabled: " << ex;
        subscribe_client_ = nullptr;
    }
}

userver::yaml_config::Schema SlugEventsSubscriber::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<userver::components::ComponentBase>(R"(
type: object
description: Redis pub/sub subscriber for slug creation events
additionalProperties: false
properties:
    redis-db:
        type: string
        description: Redis subscribe group name
    channel:
        type: string
        description: Redis pub/sub channel
)");
}

void SlugEventsSubscriber::OnMessage(const std::string& channel,
                                     const std::string& message) {
    if (message.empty()) {
        LOG_WARNING() << "Received empty slug event from channel " << channel;
        return;
    }

    bloom_filter_.AddSlug(message);
}

}  // namespace cppshort
