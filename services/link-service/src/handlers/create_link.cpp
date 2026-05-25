#include "create_link.hpp"

#include <string>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/http/status_code.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include "slug.hpp"
#include "snowflake.hpp"
#include "userver/formats/json/inline.hpp"
#include "userver/formats/json/value.hpp"
#include "userver/server/http/http_method.hpp"
#include "userver/utils/datetime.hpp"

namespace cppshort {

CreateLinkHandler::CreateLinkHandler(
    const userver::components::ComponentConfig &config,
    const userver::components::ComponentContext &context)
    : HttpHandlerBase(config, context),
      repo_(context.FindComponent<LinkRepo>(LinkRepo::kName)),
      slug_event_publisher_(context.FindComponent<SlugEventPublisher>(
          SlugEventPublisher::kName)),
      snowflake_(config["worker-id"].As<std::uint16_t>(1)) {}

std::string CreateLinkHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest &request,
    userver::server::request::RequestContext &) const {

  userver::formats::json::Value body;
  try {
    body = userver::formats::json::FromString(request.RequestBody());
  } catch (const userver::formats::json::ParseException &) {
    request.SetResponseStatus(userver::http::StatusCode::BadRequest);
    return {};
  }
  if (!body.HasMember("long_url")) {
    request.SetResponseStatus(userver::http::StatusCode::BadRequest);
    return {};
  }
  auto long_url = body["long_url"].As<std::string>();

  if (long_url.empty()) {
    request.SetResponseStatus(userver::http::StatusCode::kBadRequest);
    return {};
  }

  const bool has_scheme =
      long_url.find("http://") == 0 || long_url.find("https://") == 0;
  const bool has_host = long_url.find("://") != std::string::npos &&
                        long_url.find("://") + 3 < long_url.size();
  const bool no_spaces = long_url.find(' ') == std::string::npos;

  if (!has_scheme || !has_host || !no_spaces) {
    request.SetResponseStatus(userver::http::StatusCode::kBadRequest);
    return {};
  }

  auto id = static_cast<std::int64_t>(snowflake_.NextId());
  auto slug = SlugCodec::Encode(static_cast<std::uint64_t>(id));
  
  if (!repo_.Create(id, slug, long_url)) {
    throw userver::server::handlers::InternalServerError();
  }

  slug_event_publisher_.PublishSlugCreated(slug);

  auto time = userver::utils::datetime::Now();
  auto time_string = userver::utils::datetime::Timestring(
      time, "UTC", userver::utils::datetime::kRfc3339Format);
  auto json = userver::formats::json::MakeObject(
      "slug", slug, "long_url", long_url, "created_at", time_string);
  request.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
  return userver::formats::json::ToString(json);
}

userver::yaml_config::Schema CreateLinkHandler::GetStaticConfigSchema() {
    return userver::yaml_config::MergeSchemas<userver::server::handlers::HttpHandlerBase>(R"(
        type: object
        description: Create link handler config
        additionalProperties: false
        properties:
            worker-id:
                type: integer
                description: Snowflake worker ID (0..1023)
    )");
}

} // namespace cppshort
