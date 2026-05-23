#include <chrono>
#include <cstdint>
#include <gtest/gtest.h>
#include <thread>

#include "boost/unordered/unordered_map.hpp"
#include "snowflake.hpp"

using namespace cppshort;

TEST(SnowflakeTest, GeneratesUniqueIds) {
    SnowflakeGenerator generator(1);
    boost::unordered::unordered_map<uint64_t, uint16_t> counter;
    for(int i=0;i<1000;i++){
        counter[generator.NextId()]++;
    }
    ASSERT_EQ(counter.size(), 1000);
}

TEST(SnowflakeTest, IdStructureIsValid) {
    SnowflakeGenerator generator(1);
    // Верхний бит должен быть 0 (ID < 2^63, т.е. положительный int64)
    ASSERT_LT(generator.NextId(), (1ULL << 63));
}

TEST(SnowflakeTest, DifferentWorkersGenerateDifferentIds) {
    SnowflakeGenerator generator1(1),generator2(2);
    for(int i=0;i<1000;i++){
        auto id1=generator1.NextId();
        auto id2=generator2.NextId();
        ASSERT_NE(id1, id2);
    }

}

TEST(SnowflakeTest, SequenceResetsOnNewMillisecond) {
    // TODO: Сгенерировать ID, подождать 2ms, сгенерировать ещё один
    // Проверить что sequence-часть (нижние 12 бит) сбросилась
    SnowflakeGenerator generator(1);
    auto id1=generator.NextId();
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
    auto id2=generator.NextId();
    ASSERT_EQ(id2&1, 0);
}
