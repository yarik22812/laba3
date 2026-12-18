/** @file TableCipher.cpp
 * @brief Реализация маршрутной перестановки.
 */
#include "TableCipher.h"
#include <algorithm>

TableCipher::TableCipher(int key) {
    if (key < 2) throw cipher_error("Invalid or weak key");
    columns = static_cast<std::size_t>(key);
}

std::wstring TableCipher::encrypt(const std::wstring& text) const {
    if (text.empty() || text.find_first_not_of(L" \t") == std::wstring::npos)
        throw cipher_error("Empty open text");
    if (text.size() < columns) throw cipher_error("Key greater than text length");
    const auto rows = 1 + (text.size() - 1) / columns;
    std::wstring padded(text);
    padded.resize(rows * columns, L' ');
    std::wstring result;
    result.reserve(padded.size());
    for (std::size_t col = columns; col-- > 0;) {
        for (std::size_t row = 0; row < rows; ++row)
            result += padded[row * columns + col];
    }
    return result;
}

std::wstring TableCipher::decrypt(const std::wstring& text) const {
    if (text.empty() || text.size() % columns != 0)
        throw cipher_error("Invalid cipher text length");
    const auto rows = text.size() / columns;
    std::wstring result(text.size(), L' ');
    std::size_t pos = 0;
    for (std::size_t col = columns; col-- > 0;) {
        for (std::size_t row = 0; row < rows; ++row)
            result[row * columns + col] = text[pos++];
    }
    return result;
}
