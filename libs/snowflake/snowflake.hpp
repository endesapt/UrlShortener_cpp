#pragma once

#include <cstdint>
#include <mutex>

namespace cppshort {

/**
 * @brief Snowflake ID generator (Twitter-style).
 *
 * Структура 64-bit ID:
 *   [1 bit = 0][41 bit timestamp ms][10 bit worker_id][12 bit sequence]
 *
 * Twitter epoch: 1288834974657 ms (Nov 04, 2010 01:42:54.657 UTC)
 *
 * Потокобезопасен (mutex-based, contention минимален — создание ссылки
 * не hot path).
 */
class SnowflakeGenerator {
public:
    /**
     * @brief Создать генератор с заданным worker_id.
     * @param worker_id уникальный ID инстанса (0..1023)
     */
    explicit SnowflakeGenerator(std::uint16_t worker_id);

    /**
     * @brief Сгенерировать следующий уникальный ID.
     * @return 64-bit Snowflake ID
     */
    [[nodiscard]] std::uint64_t NextId();

private:
    static constexpr std::uint64_t kTwitterEpoch = 1288834974657ULL;
    static constexpr std::uint8_t kWorkerIdBits = 10;
    static constexpr std::uint8_t kSequenceBits = 12;
    static constexpr std::uint64_t kMaxSequence = (1ULL << kSequenceBits) - 1;
    static constexpr std::uint8_t kWorkerIdShift = kSequenceBits;
    static constexpr std::uint8_t kTimestampShift = kSequenceBits + kWorkerIdBits;

    const std::uint16_t worker_id_;
    std::uint16_t sequence_{0};
    std::uint64_t last_timestamp_{0};
    std::mutex mutex_;
};

} // namespace cppshort
