#include <gtest/gtest.h>
#include "slug.hpp"

using cppshort::SlugCodec;

// ─── Encode + Decode roundtrip ─────────────────────────────────────────
TEST(SlugTest, EncodeDecodeRoundtrip) {
    ASSERT_EQ(SlugCodec::Decode(SlugCodec::Encode(0)),0);
    ASSERT_EQ(SlugCodec::Decode(SlugCodec::Encode(1)),1);
    ASSERT_EQ(SlugCodec::Decode(SlugCodec::Encode(62)),62);
    ASSERT_EQ(SlugCodec::Decode(SlugCodec::Encode(12345)),12345);
    SUCCEED();
}

// ─── Известные значения ────────────────────────────────────────────────
TEST(SlugTest, KnownEncodings) {
    ASSERT_EQ(SlugCodec::Encode(0),"0");
    ASSERT_EQ(SlugCodec::Encode(10),"a");
    ASSERT_EQ(SlugCodec::Encode(3843),"ZZ");
    ASSERT_EQ(SlugCodec::Encode(62),"10");
    ASSERT_EQ(SlugCodec::Encode(35),"z");
    SUCCEED();
}

// ─── Пустая строка ─────────────────────────────────────────────────────
TEST(SlugTest, DecodeEmptyThrows) {
    ASSERT_THROW(SlugCodec::Decode(""),std::invalid_argument);
    SUCCEED();
}

// ─── Недопустимые символы ──────────────────────────────────────────────
TEST(SlugTest, DecodeInvalidCharsThrows) {
    ASSERT_THROW(SlugCodec::Decode("hello!"),std::invalid_argument);
    ASSERT_THROW(SlugCodec::Decode("abc "),std::invalid_argument);
    SUCCEED();
}

// ─── Переполнение (edge case) ──────────────────────────────────────────
TEST(SlugTest, DecodeOverflowThrows) {
    ASSERT_THROW(SlugCodec::Decode("zzzzzzzzzzzz"),std::invalid_argument);
    SUCCEED();
}
