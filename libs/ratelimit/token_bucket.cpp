#include "token_bucket.hpp"

#include <algorithm>
#include <chrono>
#include <mutex>
#include <stdexcept>

namespace cppshort {

TokenBucket::TokenBucket(double refill_rate, double capacity)
    : refill_rate_(refill_rate)
    , capacity_(capacity)
    , tokens_(capacity)
    , last_refill_(std::chrono::steady_clock::now())
{
    if (refill_rate <= 0 || capacity <= 0) {
        throw std::invalid_argument("refill_rate and capacity must be > 0");
    }
}

void TokenBucket::Refill() {
    auto now = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(now - last_refill_).count();
    tokens_ = std::min(capacity_, tokens_ + elapsed * refill_rate_);
    last_refill_ = now;
}

bool TokenBucket::Allow() {
    std::lock_guard lock(mutex_);
    Refill();
    if (tokens_ >= 1.0) {
        tokens_ -= 1.0;
        return true;
    }
    return false;
}

bool TokenBucket::AllowN(double n) {
    if (n <= 0) {
        throw std::invalid_argument("n must be > 0");
    }
    std::lock_guard lock(mutex_);
    Refill();
    if (tokens_ >= n) {
        tokens_ -= n;
        return true;
    }
    return false;
}

double TokenBucket::Tokens() const {
    std::lock_guard lock(mutex_);
    auto now = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(now - last_refill_).count();
    return std::min(capacity_, tokens_ + elapsed * refill_rate_);
}

void TokenBucket::Reset() {
    std::lock_guard lock(mutex_);
    tokens_ = capacity_;
    last_refill_ = std::chrono::steady_clock::now();
}

} // namespace cppshort
