#include <gtest/gtest.h>

extern "C" {
#include "date_utils.h"
}

TEST(DateUtilsLeapYear, DetectsLeapAndNonLeapYears)
{
    EXPECT_TRUE(isLeapYear(2024));
    EXPECT_TRUE(isLeapYear(2000));
    EXPECT_FALSE(isLeapYear(1900));
    EXPECT_FALSE(isLeapYear(2023));
}

TEST(DateUtilsValid, AcceptsLeapDayInLeapYear)
{
    Date date = {2024, 2, 29};
    EXPECT_TRUE(isValidDate(date));
}

TEST(DateUtilsValid, RejectsLeapDayInNormalYear)
{
    Date date = {2023, 2, 29};
    EXPECT_FALSE(isValidDate(date));
}

TEST(DateUtilsValid, RejectsOutOfRangeMonthAndDay)
{
    Date badMonth = {2026, 13, 1};
    Date badDay = {2026, 4, 31};
    Date zeroDay = {2026, 4, 0};
    EXPECT_FALSE(isValidDate(badMonth));
    EXPECT_FALSE(isValidDate(badDay));
    EXPECT_FALSE(isValidDate(zeroDay));
}

TEST(DateUtilsDays, SameDateIsZeroDaysApart)
{
    Date date = {2026, 12, 20};
    EXPECT_EQ(0, daysBetween(date, date));
}

TEST(DateUtilsDays, CountsAcrossMonthEnd)
{
    Date from = {2026, 12, 20};
    Date to = {2026, 12, 31};
    EXPECT_EQ(11, daysBetween(from, to));
}

TEST(DateUtilsDays, CountsAcrossLeapDay)
{
    Date from = {2024, 2, 28};
    Date to = {2024, 3, 1};
    EXPECT_EQ(2, daysBetween(from, to));
}

TEST(DateUtilsDays, NegativeWhenTargetIsEarlier)
{
    Date from = {2026, 12, 20};
    Date to = {2026, 12, 18};
    EXPECT_EQ(-2, daysBetween(from, to));
}

TEST(DateUtilsParse, ParsesValidText)
{
    Date date;
    ASSERT_EQ(RC_OK, parseDate("2026-12-20", &date));
    EXPECT_EQ(2026, date.year);
    EXPECT_EQ(12, date.month);
    EXPECT_EQ(20, date.day);
}

TEST(DateUtilsParse, RejectsBadFormats)
{
    Date date;
    EXPECT_EQ(RC_ERR_INVALID, parseDate("2026/12/20", &date));
    EXPECT_EQ(RC_ERR_INVALID, parseDate("2026-1-5", &date));
    EXPECT_EQ(RC_ERR_INVALID, parseDate("2026-02-30", &date));
    EXPECT_EQ(RC_ERR_INVALID, parseDate("", &date));
    EXPECT_EQ(RC_ERR_NULL, parseDate(NULL, &date));
}

TEST(DateUtilsCompare, OrdersDates)
{
    Date earlier = {2026, 1, 31};
    Date later = {2026, 2, 1};
    EXPECT_LT(compareDates(earlier, later), 0);
    EXPECT_GT(compareDates(later, earlier), 0);
    EXPECT_EQ(0, compareDates(earlier, earlier));
}
