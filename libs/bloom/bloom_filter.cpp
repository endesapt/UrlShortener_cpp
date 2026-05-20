#include "bloom_filter.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace cppshort {


BloomFilter::BloomFilter(std::size_t capacity, double error_rate) {
    if (capacity == 0) {
        throw std::invalid_argument("capacity must be > 0");
    }
    if (error_rate <= 0.0 || error_rate >= 1.0) {
        throw std::invalid_argument("error_rate must be in (0, 1)");
    }

    m_ = OptimalBitCount(capacity, error_rate);
    k_ = OptimalHashCount(m_, capacity);

    bits_.resize((m_ + 63) / 64);
}


void BloomFilter::Add(std::string_view key) {
    for (std::size_t i = 0; i < k_; ++i) {
        auto h = (Hash1(key) + i * Hash2(key)) % m_;
        SetBit(h);
    }
    ++element_count_;
}

bool BloomFilter::MightExist(std::string_view key) const {
    for(int i=0;i<k_;i++){
        auto h=(Hash1(key) + i * Hash2(key)) % m_;
        if(!GetBit(h))return false;
    }
    return true;
}

double BloomFilter::EstimatedFalsePositiveRate() const {
    if (element_count_ == 0) return 0.0;
    const double exponent = -static_cast<double>(k_) * element_count_ / m_;
    return std::pow(1.0 - std::exp(exponent), static_cast<double>(k_));
}


std::size_t BloomFilter::OptimalBitCount(std::size_t n, double p) const noexcept {
    constexpr double LOG2_SQUARE = 0.4804530139182014;
    return static_cast<std::size_t>(std::ceil(-static_cast<double>(n) * std::log(p) / LOG2_SQUARE));
}

std::size_t BloomFilter::OptimalHashCount(std::size_t m, std::size_t n) const noexcept {
    constexpr double LOG2 = 0.6931471805599453;
    return static_cast<std::size_t>(std::max(1.0, std::round(static_cast<double>(m) / n * LOG2)));
}


std::uint64_t BloomFilter::Hash1(std::string_view key) const noexcept {
    // MurmurHash3 64-bit (x64_128 truncated to 64 bits)
    // https://github.com/aappleby/smhasher/wiki/MurmurHash3
    const uint8_t* data = reinterpret_cast<const uint8_t*>(key.data());
    const int len = static_cast<int>(key.size());
    const int nblocks = len / 16;

    uint64_t h1 = 0x9747b28c;
    uint64_t h2 = 0x9747b28c;

    const uint64_t c1 = 0x87c37b91114253d5ULL;
    const uint64_t c2 = 0x4cf5ad432745937fULL;

    const uint64_t* blocks = reinterpret_cast<const uint64_t*>(data);

    for (int i = -nblocks; i; ++i) {
        uint64_t k1 = blocks[i * 2 + 0];
        uint64_t k2 = blocks[i * 2 + 1];

        k1 *= c1;
        k1 = (k1 << 31) | (k1 >> 33);
        k1 *= c2;
        h1 ^= k1;

        h1 = (h1 << 27) | (h1 >> 37);
        h1 += h2;
        h1 = h1 * 5 + 0x52dce729;

        k2 *= c2;
        k2 = (k2 << 33) | (k2 >> 31);
        k2 *= c1;
        h2 ^= k2;

        h2 = (h2 << 31) | (h2 >> 33);
        h2 += h1;
        h2 = h2 * 5 + 0x38495ab5;
    }

    const uint8_t* tail = data + nblocks * 16;

    uint64_t k1 = 0;
    uint64_t k2 = 0;

    switch (len & 15) {
        case 15: k2 ^= static_cast<uint64_t>(tail[14]) << 48; [[fallthrough]];
        case 14: k2 ^= static_cast<uint64_t>(tail[13]) << 40; [[fallthrough]];
        case 13: k2 ^= static_cast<uint64_t>(tail[12]) << 32; [[fallthrough]];
        case 12: k2 ^= static_cast<uint64_t>(tail[11]) << 24; [[fallthrough]];
        case 11: k2 ^= static_cast<uint64_t>(tail[10]) << 16; [[fallthrough]];
        case 10: k2 ^= static_cast<uint64_t>(tail[ 9]) <<  8; [[fallthrough]];
        case  9: k2 ^= static_cast<uint64_t>(tail[ 8]) <<  0;
                 k2 *= c2;
                 k2 = (k2 << 33) | (k2 >> 31);
                 k2 *= c1;
                 h2 ^= k2;
                 [[fallthrough]];
        case  8: k1 ^= static_cast<uint64_t>(tail[ 7]) << 56; [[fallthrough]];
        case  7: k1 ^= static_cast<uint64_t>(tail[ 6]) << 48; [[fallthrough]];
        case  6: k1 ^= static_cast<uint64_t>(tail[ 5]) << 40; [[fallthrough]];
        case  5: k1 ^= static_cast<uint64_t>(tail[ 4]) << 32; [[fallthrough]];
        case  4: k1 ^= static_cast<uint64_t>(tail[ 3]) << 24; [[fallthrough]];
        case  3: k1 ^= static_cast<uint64_t>(tail[ 2]) << 16; [[fallthrough]];
        case  2: k1 ^= static_cast<uint64_t>(tail[ 1]) <<  8; [[fallthrough]];
        case  1: k1 ^= static_cast<uint64_t>(tail[ 0]) <<  0;
                 k1 *= c1;
                 k1 = (k1 << 31) | (k1 >> 33);
                 k1 *= c2;
                 h1 ^= k1;
    }

    h1 ^= static_cast<uint64_t>(len);
    h2 ^= static_cast<uint64_t>(len);

    h1 += h2;
    h2 += h1;

    h1 ^= h1 >> 33;
    h1 *= 0xff51afd7ed558ccdULL;
    h1 ^= h1 >> 33;
    h1 *= 0xc4ceb9fe1a85ec53ULL;
    h1 ^= h1 >> 33;

    h2 ^= h2 >> 33;
    h2 *= 0xff51afd7ed558ccdULL;
    h2 ^= h2 >> 33;
    h2 *= 0xc4ceb9fe1a85ec53ULL;
    h2 ^= h2 >> 33;

    h1 += h2;
    return h1;
}

std::uint64_t BloomFilter::Hash2(std::string_view key) const noexcept {
    // FNV-1a 64-bit
    uint64_t hash = 0xcbf29ce484222325ULL;
    for (unsigned char c : key) {
        hash ^= c;
        hash *= 0x100000001b3ULL;
    }
    return hash;
}


bool BloomFilter::GetBit(std::size_t index) const noexcept {
    int word_index = index / 64;
    int bit_index  = index % 64;
    return (bits_[word_index]>>bit_index)&1ULL;
}

void BloomFilter::SetBit(std::size_t index) noexcept {
    int word_index = index / 64;
    int bit_index  = index % 64;
    bits_[word_index]|=(1ULL<<bit_index);
}

} // namespace cppshort
