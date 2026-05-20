#include <gtest/gtest.h>
#include "token_bucket.hpp"

#include <thread>

using cppshort::TokenBucket;

// ─── Конструктор валидирует параметры ──────────────────────────────────
TEST(TokenBucketTest, InvalidParametersThrow) {
    EXPECT_THROW(TokenBucket(0, 10), std::invalid_argument);
    EXPECT_THROW(TokenBucket(-1, 10), std::invalid_argument);
    EXPECT_THROW(TokenBucket(10, 0), std::invalid_argument);
    EXPECT_THROW(TokenBucket(10, -5), std::invalid_argument);
}

// ─── Allow проходит когда bucket полный ────────────────────────────────
TEST(TokenBucketTest, AllowWhenFull) {
    TokenBucket bucket(10.0, 5.0);
    ASSERT_TRUE(bucket.Allow());
    ASSERT_TRUE(bucket.Allow());
    ASSERT_TRUE(bucket.Allow());
    ASSERT_TRUE(bucket.Allow());
    ASSERT_TRUE(bucket.Allow());
    ASSERT_FALSE(bucket.Allow());  // bucket пуст
}

// ─── Tokens возвращает корректное число ────────────────────────────────
TEST(TokenBucketTest, TokensReflectsConsumption) {
    TokenBucket bucket(10.0, 5.0);
    ASSERT_NEAR(bucket.Tokens(), 5.0, 0.01);
    bucket.Allow();
    ASSERT_NEAR(bucket.Tokens(), 4.0, 0.01);
    bucket.Allow();
    ASSERT_NEAR(bucket.Tokens(), 3.0, 0.01);
}

// ─── Bucket не превышает capacity ──────────────────────────────────────
TEST(TokenBucketTest, NeverExceedsCapacity) {
    TokenBucket bucket(1000.0, 5.0);
    ASSERT_NEAR(bucket.Tokens(), 5.0, 0.01);

    // Исчерпаем
    while (bucket.Allow()) {}
    ASSERT_NEAR(bucket.Tokens(), 0.0, 0.01);

    // Ждём 1 секунду — должно накопиться много, но capped at 5
    std::this_thread::sleep_for(std::chrono::seconds(1));
    ASSERT_NEAR(bucket.Tokens(), 5.0, 0.01);
}

// ─── Refill работает со временем ───────────────────────────────────────
TEST(TokenBucketTest, RefillOverTime) {
    TokenBucket bucket(10.0, 5.0);
    while (bucket.Allow()) {}
    ASSERT_NEAR(bucket.Tokens(), 0.0, 0.01);

    // Ждём 200ms → должно накопиться ~2 токена (10 * 0.2 = 2)
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    double tokens = bucket.Tokens();
    ASSERT_GE(tokens, 1.5);   // с допуском
    ASSERT_LE(tokens, 2.5);   // не больше чем ожидается
}

// ─── AllowN ────────────────────────────────────────────────────────────
TEST(TokenBucketTest, AllowNAtomic) {
    TokenBucket bucket(10.0, 5.0);
    ASSERT_TRUE(bucket.AllowN(3.0));
    ASSERT_NEAR(bucket.Tokens(), 2.0, 0.01);

    ASSERT_FALSE(bucket.AllowN(3.0));  // недостаточно
    ASSERT_NEAR(bucket.Tokens(), 2.0, 0.01);  // частично не выдано
}

// ─── AllowN отрицательный или ноль ─────────────────────────────────────
TEST(TokenBucketTest, AllowNInvalidThrows) {
    TokenBucket bucket(10.0, 5.0);
    EXPECT_THROW(bucket.AllowN(0), std::invalid_argument);
    EXPECT_THROW(bucket.AllowN(-1), std::invalid_argument);
}

// ─── Reset ─────────────────────────────────────────────────────────────
TEST(TokenBucketTest, ResetRestoresFullBucket) {
    TokenBucket bucket(10.0, 5.0);
    while (bucket.Allow()) {}
    ASSERT_NEAR(bucket.Tokens(), 0.0, 0.01);

    bucket.Reset();
    ASSERT_NEAR(bucket.Tokens(), 5.0, 0.01);
    ASSERT_TRUE(bucket.Allow());
}
