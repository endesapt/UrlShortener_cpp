#include <gtest/gtest.h>
#include "lru_cache.hpp"

#include <optional>
#include <string>

using cppshort::LruCache;

// ─── Get возвращает value и делает элемент MRU ─────────────────────────
TEST(LruCacheTest, GetExistingKey) {
    LruCache<std::string, int, 3> cache;
    cache.Put("a",1);
    cache.Put("b",2);
    ASSERT_EQ(cache.Get("a"), 1);
    cache.Put("c",3);
    cache.Put("d",4);
    ASSERT_FALSE(cache.Contains("b"));
    ASSERT_TRUE(cache.Contains("a"));
}

// ─── Get несуществующего ключа ────────────────────────────────────────
TEST(LruCacheTest, GetMissingKeyReturnsNullopt) {
    LruCache<std::string, int, 3> cache;
    ASSERT_EQ(cache.Get("nonexistent"), std::nullopt);
}

// ─── Put обновляет существующий ключ ───────────────────────────────────
TEST(LruCacheTest, PutUpdatesExistingKey) {
    LruCache<std::string, int, 3> cache;
   cache.Put("a", 1);
   cache.Put("a", 10);
   ASSERT_EQ(cache.Get("a") ,10);
}

// ─── Eviction при переполнении ─────────────────────────────────────────
TEST(LruCacheTest, EvictionRemovesLru) {
    LruCache<std::string, int, 2> cache;
    cache.Put("a", 1);
    cache.Put("b", 2);
    cache.Put("c", 3);
    ASSERT_FALSE(cache.Contains("a"));
    ASSERT_TRUE(cache.Contains("b"));
}

// ─── Размер не превышает Capacity ──────────────────────────────────────
TEST(LruCacheTest, SizeNeverExceedsCapacity) {
    LruCache<std::string, int, 2> cache;
    cache.Put("a", 1);
    cache.Put("b", 2);
    cache.Put("c", 3);
    ASSERT_EQ(cache.Size(), 2);
}

// ─── Пустой кэш ────────────────────────────────────────────────────────
TEST(LruCacheTest, EmptyCache) {
    LruCache<std::string, int, 3> cache;
    ASSERT_EQ(cache.Size(), 0);
}
