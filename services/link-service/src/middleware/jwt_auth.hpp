#pragma once

#include <userver/components/component_base.hpp>
#include <userver/components/component_config.hpp>
#include <userver/components/component_context.hpp>

namespace cppshort {

/**
 * @brief JWT validator компонент для link-service.
 *
 * Проверяет Authorization: Bearer <token> header.
 * Верифицирует подпись HS256 и expiration.
 *
 * Использование в handler:
 *   auto auth = request.GetHeader("Authorization");
 *   if (!jwt_validator_.ValidateBearer(auth)) {
 *       throw ExceptionWithCode<HttpStatus::kUnauthorized>();
 *   }
 */
class JwtValidator final : public userver::components::ComponentBase {
public:
    static constexpr std::string_view kName = "jwt-validator";

    JwtValidator(const userver::components::ComponentConfig& config,
                 const userver::components::ComponentContext& context);

    static userver::yaml_config::Schema GetStaticConfigSchema();

    /**
     * @brief Проверить Bearer token из Authorization header.
     * @param auth_header значение заголовка Authorization ("Bearer <token>")
     * @return true если токен валиден и не истёк
     */
    [[nodiscard]] bool ValidateBearer(std::string_view auth_header) const;

private:
    /**
     * @brief Разобрать JWT на части и проверить подпись.
     * @return true если подпись верна и токен не истёк
     */
    [[nodiscard]] bool VerifyJwt(std::string_view token) const;

    std::string jwt_secret_;
};

} // namespace cppshort
