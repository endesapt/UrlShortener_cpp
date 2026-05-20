#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <stdexcept>

namespace cppshort {

/**
 * @brief Base62 кодирование целых чисел в короткие slug.
 *
 * Алфавит: [0-9][a-z][A-Z] → 62 символа.
 * Encode(0) = "0", Encode(61) = "Z".
 * Decode — обратная операция, выбрасывает std::invalid_argument
 * при пустой строке или символах вне алфавита.
 */
class SlugCodec {
public:
    /**
     * @brief Кодирует неотрицательное число в base62 строку.
     * @param value число для кодирования
     * @return строка из символов [0-9a-zA-Z]
     */
    [[nodiscard]] static std::string Encode(std::uint64_t value);

    /**
     * @brief Декодирует base62 строку в число.
     * @param slug строка из символов [0-9a-zA-Z]
     * @return исходное число
     * @throw std::invalid_argument если slug пуст или содержит недопустимые символы
     */
    [[nodiscard]] static std::uint64_t Decode(std::string_view slug);

private:
    static constexpr std::string_view kAlphabet =
        "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static constexpr std::uint8_t kBase = 62;
};

} // namespace cppshort
