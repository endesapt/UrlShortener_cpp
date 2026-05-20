#pragma once

#include <chrono>
#include <cstddef>
#include <mutex>

namespace cppshort {

/**
 * @brief Token Bucket для rate limiting.
 *
 * Алгоритм:
 *   - Bucket вмещает capacity токенов.
 *   - Токены пополняются со скоростью refill_rate (tokens/sec).
 *   - При запросе Allow() забирается 1 токен.
 *   - Если токенов нет — запрос отклоняется.
 *
 * Почему Token Bucket:
 *   Позволяет burst до capacity, затем ограничивает скорость.
 *   Идеально для API rate limiting (пользователь может создать
 *   пачку ссылок сразу, но не может спамить бесконечно).
 */
class TokenBucket {
public:
    /**
     * @brief Конструктор.
     * @param refill_rate скорость пополнения, tokens/sec (> 0)
     * @param capacity    максимальное число токенов (> 0)
     * @throw std::invalid_argument если параметры <= 0
     */
    TokenBucket(double refill_rate, double capacity);

    /**
     * @brief Попытаться забрать 1 токен.
     * @return true  — токен выдан, запрос разрешён
     * @return false — токенов нет, запрос отклонён
     */
    bool Allow();

    /**
     * @brief Попытаться забрать n токенов.
     * @param n сколько токенов нужно (> 0)
     * @return true  — n токенов выданы
     * @return false — недостаточно токенов, ничего не выдано
     */
    bool AllowN(double n);

    /**
     * @brief Текущее число токенов (для тестов и мониторинга).
     * @return double ∈ [0, capacity]
     */
    double Tokens() const;

    /**
     * @brief Сбросить bucket до полного состояния.
     */
    void Reset();

private:
    void Refill();

    double refill_rate_;  // tokens per second
    double capacity_;     // max tokens
    double tokens_;       // current tokens

    std::chrono::steady_clock::time_point last_refill_;
    mutable std::mutex mutex_;
};

} // namespace cppshort
