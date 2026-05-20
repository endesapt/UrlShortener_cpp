#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace cppshort {

/**
 * @brief Вероятностный Bloom filter для быстрой проверки членства.
 *
 * Свойства:
 *   - Add(key)       → O(k), устанавливает k бит
 *   - MightExist(key) → O(k), проверяет k бит
 *   - false negative = невозможен
 *   - false positive = возможен, вероятность ≈ заданная при конструировании
 *
 * Реализация: битовый массив в виде std::vector<uint64_t> (по 64 бита на слово).
 * Хеширование: double hashing — hash_i(x) = (Hash1(x) + i * Hash2(x)) % m.
 * Это избегает k независимых хеш-функций (дорого) и даёт хорошее
 * распределение при правильно выбранных Hash1/Hash2.
 */
class BloomFilter {
public:
    /**
     * @brief Конструктор с заданной ёмкостью и желаемой FPR.
     * @param capacity    ожидаемое число элементов (n)
     * @param error_rate  желаемый false positive rate (p), например 0.01 = 1%
     */
    BloomFilter(std::size_t capacity, double error_rate);

    /**
     * @brief Добавить ключ в фильтр (идемпотентно).
     * @param key произвольная строка
     */
    void Add(std::string_view key);

    /**
     * @brief Проверить, возможно ли присутствие ключа.
     * @return false — ключ точно не добавлялся (гарантия)
     * @return true  — ключ вероятно добавлялся (возможен false positive)
     */
    [[nodiscard]] bool MightExist(std::string_view key) const;

    /**
     * @brief Оценка текущего false positive rate.
     * Формула: (1 - e^(-kn/m))^k, где n = estimated_elements.
     * @return вероятность false positive
     */
    [[nodiscard]] double EstimatedFalsePositiveRate() const;

    /**
     * @brief Размер битового массива в битах.
     */
    [[nodiscard]] std::size_t BitCount() const noexcept { return m_; }

    /**
     * @brief Число хеш-функций.
     */
    [[nodiscard]] std::size_t HashCount() const noexcept { return k_; }

private:
    /**
     * @brief Оптимальный размер битового массива: m = -n·ln(p) / (ln 2)².
     */
    [[nodiscard]] std::size_t OptimalBitCount(std::size_t n, double p) const noexcept;

    /**
     * @brief Оптимальное число хеш-функций: k = (m/n)·ln 2.
     */
    [[nodiscard]] std::size_t OptimalHashCount(std::size_t m, std::size_t n) const noexcept;

    /**
     * @brief MurmurHash3 — 64-битная версия, seed = 0x9747b28c.
     */
    [[nodiscard]] std::uint64_t Hash1(std::string_view key) const noexcept;

    /**
     * @brief FNV-1a — 64-битная версия, offset_basis = 0xcbf29ce484222325.
     */
    [[nodiscard]] std::uint64_t Hash2(std::string_view key) const noexcept;

    // Проверить один бит (internal helper)
    [[nodiscard]] bool GetBit(std::size_t index) const noexcept;

    // Установить один бит (internal helper)
    void SetBit(std::size_t index) noexcept;

    std::vector<std::uint64_t> bits_;  // битовый массив, 64 бита на элемент
    std::size_t k_;                    // число хеш-функций
    std::size_t m_;                    // размер в битах
    std::size_t element_count_{0};     // сколько элементов добавлено (для статистики)
};

} // namespace cppshort
