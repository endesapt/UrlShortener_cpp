#include <gtest/gtest.h>
#include "bloom_filter.hpp"

using cppshort::BloomFilter;

// ─── Конструктор: параметры должны быть вычислены корректно ────────────
TEST(BloomFilterTest, ConstructorComputesParameters) {
    BloomFilter f(1000, 0.01);

    // Проверим что m и k в разумных пределах.
    // Для n=1000, p=0.01: m ≈ 9586 бит, k ≈ 7.
    // Допустим ±20% для m, ±1 для k.
    EXPECT_GE(f.BitCount(), 7500);
    EXPECT_LE(f.BitCount(), 12000);
    EXPECT_GE(f.HashCount(), 5);
    EXPECT_LE(f.HashCount(), 9);
}

// ─── Добавленный элемент всегда находится ─────────────────────────────
TEST(BloomFilterTest, AddedElementAlwaysFound) {
    BloomFilter f(1000, 0.01);
    f.Add("hello");
    f.Add("world");
    f.Add("cppshort");
    ASSERT_TRUE(f.MightExist("hello"));
    ASSERT_TRUE(f.MightExist("world"));
    ASSERT_TRUE(f.MightExist("cppshort"));
}

// ─── Пустой фильтр возвращает false ────────────────────────────────────
TEST(BloomFilterTest, EmptyFilterReturnsFalse) {
    BloomFilter f(1000, 0.01);
    ASSERT_FALSE(f.MightExist("anything"));
}

// ─── False positive rate под порог ─────────────────────────────────────
TEST(BloomFilterTest, FalsePositiveRateBelowThreshold) {
    BloomFilter f(1000, 0.01);
    for (int i=0;i<1000;i++){
        f.Add("item_"+std::to_string(i));
    }
    double false_positives=0;
    for (int i=0;i<10000;i++){
        if(f.MightExist("probe_"+std::to_string(i))){
            false_positives++;
        }
    }
    ASSERT_LT(false_positives/10000,0.02);
}

// ─── Добавление одного и того же элемента дважды ───────────────────────
TEST(BloomFilterTest, DuplicateAddIsIdempotent) {
    BloomFilter f(1000, 0.01);
    f.Add("foo");
    ASSERT_EQ(f.MightExist("foo"),true);
    f.Add("foo");
    ASSERT_EQ(f.MightExist("foo"),true);
}

// ─── Оценка FPR — 0 для пустого фильтра ────────────────────────────────
TEST(BloomFilterTest, EstimatedFprIsZeroWhenEmpty) {
    BloomFilter f(1000, 0.01);
    EXPECT_DOUBLE_EQ(f.EstimatedFalsePositiveRate(), 0.0);
}

// ─── Invalid arguments ─────────────────────────────────────────────────
TEST(BloomFilterTest, ZeroCapacityThrows) {
    EXPECT_THROW(BloomFilter(0, 0.01), std::invalid_argument);
}

TEST(BloomFilterTest, InvalidErrorRateThrows) {
    EXPECT_THROW(BloomFilter(100, 0.0), std::invalid_argument);
    EXPECT_THROW(BloomFilter(100, 1.0), std::invalid_argument);
    EXPECT_THROW(BloomFilter(100, -0.1), std::invalid_argument);
}
