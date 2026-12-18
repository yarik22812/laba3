#pragma once
#include <string>
#include <locale>
#include <codecvt>
#include "cipher_error.h"
inline std::string utf8(const std::wstring& s) {
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.to_bytes(s);
}
#ifdef USE_UNITTESTPP
#include <UnitTest++/UnitTest++.h>
#define TEST_CASE(name) TEST(name)
#define EXPECT_EQ(expected, actual) CHECK_EQUAL(utf8(expected), utf8(actual))
#define EXPECT_THROW(expr) CHECK_THROW((void)(expr), cipher_error)
#else
#include <vector>
#include <stdexcept>
using Test = void (*)();
struct Entry { const char* name; Test run; };
inline std::vector<Entry>& registry() { static std::vector<Entry> tests; return tests; }
struct Register {
    Register(const char* name, Test run) { registry().push_back({name, run}); }
};
#define TEST_CASE(name) static void name(); static Register reg_##name(#name, name); static void name()
#define EXPECT_EQ(expected, actual) do { \
    const auto e = utf8(expected); const auto a = utf8(actual); \
    if (e != a) throw std::runtime_error("expected [" + e + "], got [" + a + "]"); \
} while (false)
#define EXPECT_THROW(expr) do { \
    bool caught = false; try { (void)(expr); } catch (const cipher_error&) { caught = true; } \
    if (!caught) throw std::runtime_error("expected cipher_error"); \
} while (false)
#endif
