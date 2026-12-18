/** @file cipher_error.h
 * @brief Исключения учебных модулей шифрования.
 */
#pragma once
#include <stdexcept>
/** @brief Ошибка проверки входных данных шифратора. */
class cipher_error : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};
