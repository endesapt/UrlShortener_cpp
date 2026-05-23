#pragma once

#include <memory>

#include <userver/cache/lru_cache_component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>

#include <token_bucket.hpp>

namespace cppshort {

/**
 * @brief Per-IP rate limiter на sharded LRU cache.
 *
 * Каждому IP выделяется свой TokenBucket (100 req/s, burst 200).
 * Bucket'ы хранятся в userver::cache::LruCacheComponent (16 шардов),
 * что устраняет глобальный мьютекс — конкуренция только внутри шарда.
 *
 * При cache miss автоматически создаётся новый TokenBucket через DoGetByKey().
 * При eviction из LRU bucket уничтожается (stateless для новых запросов).
 *
 * Использование в handler:
 *   if (!rate_limiter_.Allow(request.GetRemoteAddress())) {
 *       throw ExceptionWithCode<HttpStatus::kTooManyRequests>();
 *   }
 */
class IpRateLimiterComponent final
    : public userver::cache::LruCacheComponent<std::string, std::shared_ptr<TokenBucket>> {
public:
    static constexpr std::string_view kName = "ip-rate-limiter";

    IpRateLimiterComponent(const userver::components::ComponentConfig& config,
                           const userver::components::ComponentContext& context);

    /**
     * @brief Проверить, разрешён ли запрос с данного IP.
     * @return true  — запрос разрешён (токен выдан)
     * @return false — лимит превышен (429 Too Many Requests)
     */
    [[nodiscard]] bool Allow(const std::string& ip);

private:
    /**
     * @brief Создать новый TokenBucket для IP (вызывается только на cache miss).
     */
    std::shared_ptr<TokenBucket> DoGetByKey(const std::string& ip) override;

    double rate_per_sec_;
    double burst_;
};

} // namespace cppshort
