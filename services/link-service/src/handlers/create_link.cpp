#include "create_link.hpp"

#include <random>
#include <string>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/http/status_code.hpp>
#include <userver/server/handlers/exceptions.hpp>

#include "slug.hpp"
#include "userver/formats/json/inline.hpp"
#include "userver/formats/json/value.hpp"
#include "userver/server/http/http_method.hpp"
#include "userver/utils/datetime.hpp"

namespace cppshort {

namespace {

std::string GenerateRandomSlug() {
  static thread_local std::mt19937_64 rng{std::random_device{}()};
  // Диапазон для 5-6 символов base62:
  // 62^4 = 14 776 336, 62^5 = 916 132 832, 62^6 = 56 800 235 584
  std::uniform_int_distribution<int64_t> dist(62LL * 62 * 62 * 62,
                                              62LL * 62 * 62 * 62 * 62 * 62);
  return cppshort::SlugCodec::Encode(dist(rng));
}

} // namespace

CreateLinkHandler::CreateLinkHandler(
    const userver::components::ComponentConfig &config,
    const userver::components::ComponentContext &context)
    : HttpHandlerBase(config, context),
      repo_(context.FindComponent<LinkRepo>(LinkRepo::kName)) {}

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

  std::string slug;
  bool created = false;
  for (int attempt = 0; attempt < 5; ++attempt) {
    slug = GenerateRandomSlug();
    if (repo_.Create(slug, long_url)) {
      created = true;
      break;
    }
  }
  if (!created) {
    throw userver::server::handlers::InternalServerError();
  }

  auto time = userver::utils::datetime::Now();
  auto time_string = userver::utils::datetime::Timestring(
      time, "UTC", userver::utils::datetime::kRfc3339Format);
  auto json = userver::formats::json::MakeObject(
      "slug", slug, "long_url", long_url, "created_at", time_string);
  request.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
  return userver::formats::json::ToString(json);
}

} // namespace cppshort
