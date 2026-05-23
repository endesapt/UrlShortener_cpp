#include "snowflake.hpp"

#include <chrono>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace cppshort {

SnowflakeGenerator::SnowflakeGenerator(std::uint16_t worker_id)
    : worker_id_(worker_id & 0x3FF) {}

std::uint64_t SnowflakeGenerator::NextId() {
    std::lock_guard<std::mutex> lock(mutex_);
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch()
         ).count();
    auto now = static_cast<std::uint64_t>(now_ms);

    if (now < last_timestamp_) {
        throw std::runtime_error("Clock moved backwards");
    }

    if (now == last_timestamp_) {
        sequence_ = (sequence_ + 1) & kMaxSequence;
        if (sequence_ == 0) {
            while (now <= last_timestamp_) {
                 now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count();
                 now = static_cast<std::uint64_t>(now_ms);
                 std::this_thread::yield();
            }
        }
    } else {
        sequence_ = 0;
    }

    last_timestamp_ = now;

    std::uint64_t id = ((now - kTwitterEpoch) << kTimestampShift)
         | (static_cast<std::uint64_t>(worker_id_) << kWorkerIdShift)
         | sequence_;
    return id;
}

} // namespace cppshort
