/** @file TableCipher.h
 * @brief Интерфейс модуля маршрутной перестановки.
 * @version 1.0
 * @warning Только для учебных целей.
 */
#pragma once
#include "cipher_error.h"
#include <string>
/** @brief Табличная маршрутная перестановка.
 * @details Запись ведётся по строкам, чтение — по столбцам справа налево.
 * Неполная строка дополняется пробелами.
 */
class TableCipher {
    std::size_t columns; ///< Число столбцов, больше единицы.
public:
    /** @brief Устанавливает размер ключа.
     * @param key Число столбцов таблицы.
     * @throw cipher_error Ключ меньше двух.
     */
    explicit TableCipher(int key);
    /** @brief Шифрует сообщение перестановкой символов.
     * @param text Текст длиной не меньше ключа.
     * @return Символы таблицы, прочитанные по столбцам.
     * @throw cipher_error Пустой текст, только пробелы/табуляции или короткий текст.
     */
    std::wstring encrypt(const std::wstring& text) const;
    /** @brief Выполняет обратную перестановку.
     * @param text Непустой шифртекст длиной, кратной ключу.
     * @return Восстановленная строка, включая пробелы дополнения.
     * @throw cipher_error Пустая строка либо длина не кратна ключу.
     */
    std::wstring decrypt(const std::wstring& text) const;
};
