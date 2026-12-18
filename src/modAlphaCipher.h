/** @file modAlphaCipher.h
 * @brief Интерфейс шифратора русскоязычных сообщений.
 * @version 1.0
 * @warning Только для учебных целей: не обеспечивает криптографическую стойкость.
 */
#pragma once
#include "cipher_error.h"
#include <string>
#include <vector>
/** @brief Шифр с циклическим сдвигом букв по ключу.
 * @details В учебной реализации ключ задаётся буквами русского алфавита,
 * а номер каждой буквы задаёт сдвиг (А = 0, Б = 1, ..., Я = 32).
 */
class modAlphaCipher {
    const std::wstring alphabet = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    std::vector<std::size_t> shifts; ///< Циклическая последовательность сдвигов.
    /** @brief Преобразует строчную русскую букву в прописную.
     * @param c Исходный символ.
     * @return Прописная русская буква или исходный символ.
     */
    static wchar_t upper(wchar_t c);
    /** @brief Находит индекс буквы, либо std::wstring::npos.
     * @param c Символ для поиска.
     * @return Индекс символа в алфавите.
     */
    std::size_t index(wchar_t c) const;
public:
    /** @brief Устанавливает ключ.
     * @param key Непустой буквенный ключ.
     * @throw cipher_error Недопустимый либо вырожденный ключ
     * (больше половины букв А).
     */
    explicit modAlphaCipher(const std::wstring& key);
    /** @brief Шифрует текст; регистр нормализуется, небуквенные символы удаляются.
     * @param text Исходное сообщение.
     * @return Шифртекст из прописных русских букв.
     * @throw cipher_error После очистки нет русских букв.
     */
    std::wstring encrypt(const std::wstring& text) const;
    /** @brief Восстанавливает очищенный исходный текст.
     * @param text Непустой шифртекст из прописных русских букв.
     * @return Расшифрованное сообщение.
     * @throw cipher_error Пустой текст либо недопустимый символ.
     */
    std::wstring decrypt(const std::wstring& text) const;
};
