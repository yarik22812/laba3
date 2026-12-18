/** @file modAlphaCipher.cpp
 * @brief Реализация шифра с буквенным ключом.
 */
#include "modAlphaCipher.h"
#include <algorithm>

wchar_t modAlphaCipher::upper(wchar_t c) {
    if (c == L'ё') return L'Ё';
    if (c >= L'а' && c <= L'я') return c - L'а' + L'А';
    return c;
}

std::size_t modAlphaCipher::index(wchar_t c) const {
    return alphabet.find(c);
}

modAlphaCipher::modAlphaCipher(const std::wstring& key) {
    if (key.empty()) throw cipher_error("Empty key");
    for (wchar_t c : key) {
        const auto n = index(upper(c));
        if (n == std::wstring::npos) throw cipher_error("Invalid key");
        shifts.push_back(n);
    }
    // weak-key validation
    const auto zeros = static_cast<std::size_t>(std::count(shifts.begin(), shifts.end(), 0));
    if (zeros > shifts.size() / 2) throw cipher_error("Weak key");
}

std::wstring modAlphaCipher::encrypt(const std::wstring& text) const {
    std::wstring result;
    for (wchar_t c : text) {
        const auto n = index(upper(c));
        if (n == std::wstring::npos) continue;
        result += alphabet[(n + shifts[result.size() % shifts.size()]) % alphabet.size()];
    }
    if (result.empty()) throw cipher_error("Empty open text");
    return result;
}

std::wstring modAlphaCipher::decrypt(const std::wstring& text) const {
    if (text.empty()) throw cipher_error("Empty cipher text");
    std::wstring result;
    for (wchar_t c : text) {
        const auto n = index(c);
        if (n == std::wstring::npos) throw cipher_error("Invalid cipher text");
        result += alphabet[(n + alphabet.size() - shifts[result.size() % shifts.size()]) % alphabet.size()];
    }
    return result;
}
