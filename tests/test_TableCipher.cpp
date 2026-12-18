#include "TableCipher.h"
#include "test_support.h"

TEST_CASE(TKey_ValidKey) {
    EXPECT_EQ(L"ИТРЕПВ", TableCipher(3).encrypt(L"ПРИВЕТ"));
}

TEST_CASE(TKey_FullLengthKey) {
    EXPECT_EQ(L"9876543210", TableCipher(10).encrypt(L"0123456789"));
}

TEST_CASE(TKey_ZeroKey) {
    EXPECT_THROW(TableCipher(0));
}

TEST_CASE(TKey_NegativeKey) {
    EXPECT_THROW(TableCipher(-5));
}

TEST_CASE(TKey_WeakKey) {
    EXPECT_THROW(TableCipher(1));
}

TEST_CASE(TEncrypt_Multiple) {
    EXPECT_EQ(L"ИТРЕПВ", TableCipher(3).encrypt(L"ПРИВЕТ"));
}

TEST_CASE(TEncrypt_Padded) {
    EXPECT_EQ(L"ИТ РЕ ПВ!", TableCipher(3).encrypt(L"ПРИВЕТ!"));
}

TEST_CASE(TEncrypt_Punctuation) {
    EXPECT_EQ(L"итм!ре рПв,и", TableCipher(3).encrypt(L"Привет, мир!"));
}

TEST_CASE(TEncrypt_LatinDigits) {
    EXPECT_EQ(L"s1 e 3Tt2", TableCipher(3).encrypt(L"Test 123"));
}

TEST_CASE(TEncrypt_Empty) {
    EXPECT_THROW(TableCipher(3).encrypt(L""));
}

TEST_CASE(TEncrypt_Spaces) {
    EXPECT_THROW(TableCipher(3).encrypt(L"   "));
}

TEST_CASE(TEncrypt_TooShort) {
    EXPECT_THROW(TableCipher(10).encrypt(L"Привет"));
}

TEST_CASE(TDecrypt_Multiple) {
    EXPECT_EQ(L"ПРИВЕТ", TableCipher(3).decrypt(L"ИТРЕПВ"));
}

TEST_CASE(TDecrypt_Padded) {
    EXPECT_EQ(L"ПРИВЕТ!  ", TableCipher(3).decrypt(L"ИТ РЕ ПВ!"));
}

TEST_CASE(TDecrypt_Punctuation) {
    EXPECT_EQ(L"Привет, мир!", TableCipher(3).decrypt(L"итм!ре рПв,и"));
}

TEST_CASE(TDecrypt_LatinDigits) {
    EXPECT_EQ(L"Test 123 ", TableCipher(3).decrypt(L"s1 e 3Tt2"));
}

TEST_CASE(TDecrypt_Empty) {
    EXPECT_THROW(TableCipher(3).decrypt(L""));
}

TEST_CASE(TDecrypt_InvalidLength) {
    EXPECT_THROW(TableCipher(3).decrypt(L"ПРИВЕ"));
}
