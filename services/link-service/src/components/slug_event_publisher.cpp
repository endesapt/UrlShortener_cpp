#include "slug_event_publisher.hpp"

#include <chrono>

#include <userver/logging/log.hpp>
#include <userver/storages/redis/component.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

namespace cppshort {

SlugEventPublisher::SlugEventPublisher(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : ComponentBase(config, context),
      command_control_(std::chrono::seconds{2}, std::chrono::seconds{5}, 1),
      channel_(config["channel"].As<std::string>("slug-created")) {
    try {
        redis_client_ =
            context.FindComponent<userver::components::Redis>().GetClient(
                config["redis-db"].As<std::string>("cppshort_pubsub"));
    } catch (const std::exception& ex) {
        LOG_WARNING() << "SlugEventPublisher disabled: " << ex;
        redis_client_ = nullptr;
    }
}

void SlugEventPublisher::PublishSlugCreated(std::string_view slug) const {
    if (!redis_client_ || slug.empty()) {
        return;
    }

    try {
        redis_client_->Publish(channel_, std::string{slug}, command_control_);
    } catch (const std::exception& ex) {
        LOG_WARNING() << "Failed to publish slug event for " << std::string{slug}
                      << ": " << ex;
    }
}

userver::yaml_config::Schema SlugEventPublisher::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<userver::components::ComponentBase>(R"(
type: object
description: Redis pub/sub publisher for slug creation events
additionalProperties: false
properties:
    redis-db:
        type: string
        description: Redis group name for publishing
    channel:
        type: string
        description: Redis pub/sub channel
)");
}

}  // namespace cppshort
