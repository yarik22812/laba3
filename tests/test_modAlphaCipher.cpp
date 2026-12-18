#include "modAlphaCipher.h"
#include "test_support.h"

TEST_CASE(AKey_ValidKey) {
    EXPECT_EQ(L"БВГБВ", modAlphaCipher(L"БВГ").encrypt(L"ААААА"));
}

TEST_CASE(AKey_LongKey) {
    EXPECT_EQ(L"БВГДЕ", modAlphaCipher(L"БВГДЕЁЖ").encrypt(L"ААААА"));
}

TEST_CASE(AKey_LowercaseKey) {
    EXPECT_EQ(L"БВГБВ", modAlphaCipher(L"бвг").encrypt(L"ААААА"));
}

TEST_CASE(AKey_DigitKey) {
    EXPECT_THROW(modAlphaCipher(L"Б1"));
}

TEST_CASE(AKey_PunctuationKey) {
    EXPECT_THROW(modAlphaCipher(L"Б,В"));
}

TEST_CASE(AKey_WhitespaceKey) {
    EXPECT_THROW(modAlphaCipher(L"Б В"));
}

TEST_CASE(AKey_EmptyKey) {
    EXPECT_THROW(modAlphaCipher(L""));
}

TEST_CASE(AKey_WeakKey) {
    EXPECT_THROW(modAlphaCipher(L"ААА"));
}

TEST_CASE(AEncrypt_Uppercase) {
    EXPECT_EQ(L"РСЙГЁУ", modAlphaCipher(L"Б").encrypt(L"ПРИВЕТ"));
}

TEST_CASE(AEncrypt_Lowercase) {
    EXPECT_EQ(L"РСЙГЁУ", modAlphaCipher(L"Б").encrypt(L"привет"));
}

TEST_CASE(AEncrypt_Punctuation) {
    EXPECT_EQ(L"РСЙГЁУНЙС", modAlphaCipher(L"Б").encrypt(L"Привет, мир!"));
}

TEST_CASE(AEncrypt_Digits) {
    EXPECT_EQ(L"ТОПГЬН", modAlphaCipher(L"Б").encrypt(L"С Новым 2026"));
}

TEST_CASE(AEncrypt_Empty) {
    EXPECT_THROW(modAlphaCipher(L"Б").encrypt(L""));
}

TEST_CASE(AEncrypt_NonLetters) {
    EXPECT_THROW(modAlphaCipher(L"Б").encrypt(L"1234+8765"));
}

TEST_CASE(AEncrypt_MaxShift) {
    EXPECT_EQ(L"ЯАБЮ", modAlphaCipher(L"Я").encrypt(L"АБВЯ"));
}

TEST_CASE(ADecrypt_Uppercase) {
    EXPECT_EQ(L"ПРИВЕТ", modAlphaCipher(L"Б").decrypt(L"РСЙГЁУ"));
}

TEST_CASE(ADecrypt_Lowercase) {
    EXPECT_THROW(modAlphaCipher(L"Б").decrypt(L"рСЙГЁУ"));
}

TEST_CASE(ADecrypt_Spaces) {
    EXPECT_THROW(modAlphaCipher(L"Б").decrypt(L"РСЙ ГЁУ"));
}

TEST_CASE(ADecrypt_Digits) {
    EXPECT_THROW(modAlphaCipher(L"Б").decrypt(L"РСЙ1ГЁУ"));
}

TEST_CASE(ADecrypt_Punctuation) {
    EXPECT_THROW(modAlphaCipher(L"Б").decrypt(L"РСЙ,ГЁУ"));
}

TEST_CASE(ADecrypt_Empty) {
    EXPECT_THROW(modAlphaCipher(L"Б").decrypt(L""));
}

TEST_CASE(ADecrypt_MaxShift) {
    EXPECT_EQ(L"АБВЯ", modAlphaCipher(L"Я").decrypt(L"ЯАБЮ"));
}
