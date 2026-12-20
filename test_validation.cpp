#include <gtest/gtest.h>

extern "C" {
#include "validation.h"
}

TEST(ValidateId, AcceptsTypicalId)
{
    EXPECT_EQ(RC_OK, validateId("MLK-001"));
}

TEST(ValidateId, AcceptsBoundaryLengths)
{
    EXPECT_EQ(RC_OK, validateId("ABC"));
    EXPECT_EQ(RC_OK, validateId("ABCDEFGHIJKLMNO")); /* 15 characters */
}

TEST(ValidateId, RejectsTooShortTooLongAndBadCharacters)
{
    EXPECT_EQ(RC_ERR_INVALID, validateId("AB"));
    EXPECT_EQ(RC_ERR_INVALID, validateId("ABCDEFGHIJKLMNOP")); /* 16 characters */
    EXPECT_EQ(RC_ERR_INVALID, validateId("AB C-1"));
    EXPECT_EQ(RC_ERR_INVALID, validateId("AB|C-1"));
}

TEST(ValidateId, RejectsNullPointer)
{
    EXPECT_EQ(RC_ERR_NULL, validateId(NULL));
}

TEST(ValidateName, AcceptsNormalName)
{
    EXPECT_EQ(RC_OK, validateName("Greek Yogurt"));
}

TEST(ValidateName, RejectsEmptyBlankAndSeparator)
{
    EXPECT_EQ(RC_ERR_INVALID, validateName(""));
    EXPECT_EQ(RC_ERR_INVALID, validateName("    "));
    EXPECT_EQ(RC_ERR_INVALID, validateName("Milk|Skim"));
}

TEST(ValidateName, RejectsNameLongerThanLimit)
{
    std::string longName(MAX_NAME_LEN, 'a');
    std::string maxName(MAX_NAME_LEN - 1, 'a');
    EXPECT_EQ(RC_ERR_INVALID, validateName(longName.c_str()));
    EXPECT_EQ(RC_OK, validateName(maxName.c_str()));
}

TEST(ValidateQuantity, EnforcesBoundaries)
{
    EXPECT_EQ(RC_ERR_INVALID, validateQuantity(0));
    EXPECT_EQ(RC_OK, validateQuantity(1));
    EXPECT_EQ(RC_OK, validateQuantity(MAX_QUANTITY));
    EXPECT_EQ(RC_ERR_INVALID, validateQuantity(MAX_QUANTITY + 1));
    EXPECT_EQ(RC_ERR_INVALID, validateQuantity(-5));
}

TEST(ValidatePrice, EnforcesBoundaries)
{
    EXPECT_EQ(RC_OK, validatePrice(0.0));
    EXPECT_EQ(RC_OK, validatePrice(MAX_PRICE));
    EXPECT_EQ(RC_ERR_INVALID, validatePrice(-0.01));
    EXPECT_EQ(RC_ERR_INVALID, validatePrice(MAX_PRICE + 1.0));
}

TEST(ValidateCategory, AcceptsOnlyDefinedCategories)
{
    EXPECT_EQ(RC_OK, validateCategory(0));
    EXPECT_EQ(RC_OK, validateCategory(CAT_COUNT - 1));
    EXPECT_EQ(RC_ERR_INVALID, validateCategory(CAT_COUNT));
    EXPECT_EQ(RC_ERR_INVALID, validateCategory(-1));
}

TEST(ValidateDatePair, ExpiryMayEqualPurchaseButNotPrecedeIt)
{
    Date purchase = {2026, 12, 10};
    Date same = {2026, 12, 10};
    Date earlier = {2026, 12, 9};
    EXPECT_EQ(RC_OK, validateDatePair(purchase, same));
    EXPECT_EQ(RC_ERR_INVALID, validateDatePair(purchase, earlier));
}

TEST(ParseNumbers, ParseIntStrictAcceptsOnlyWholeNumbers)
{
    long value = 0;
    EXPECT_EQ(RC_OK, parseIntStrict("42", &value));
    EXPECT_EQ(42, value);
    EXPECT_EQ(RC_ERR_INVALID, parseIntStrict("4x2", &value));
    EXPECT_EQ(RC_ERR_INVALID, parseIntStrict("", &value));
    EXPECT_EQ(RC_ERR_INVALID, parseIntStrict(" 5", &value));
    EXPECT_EQ(RC_ERR_INVALID, parseIntStrict("99999999999999999999999", &value));
}

TEST(ParseNumbers, ParseDoubleStrictRejectsTextAndNonFinite)
{
    double value = 0.0;
    EXPECT_EQ(RC_OK, parseDoubleStrict("3.50", &value));
    EXPECT_NEAR(3.5, value, 1e-9);
    EXPECT_EQ(RC_ERR_INVALID, parseDoubleStrict("abc", &value));
    EXPECT_EQ(RC_ERR_INVALID, parseDoubleStrict("nan", &value));
    EXPECT_EQ(RC_ERR_INVALID, parseDoubleStrict("1.5kg", &value));
}
