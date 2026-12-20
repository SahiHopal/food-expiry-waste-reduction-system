#include <gtest/gtest.h>

#include <cstdio>
#include <cstring>

extern "C" {
#include "inventory.h"
}

namespace {

const Date TODAY = {2026, 12, 20};

FoodItem makeItem(const char *id, int quantity, Date expiry)
{
    FoodItem item;
    std::memset(&item, 0, sizeof(item));
    std::snprintf(item.id, sizeof(item.id), "%s", id);
    std::snprintf(item.name, sizeof(item.name), "Test item");
    item.category = CAT_DAIRY;
    item.quantity = quantity;
    item.unitPrice = 2.0;
    item.purchaseDate = {2026, 12, 1};
    item.expiryDate = expiry;
    return item;
}

Date daysFromToday(int days)
{
    Date date = TODAY;
    date.day += days; /* tests only stay inside December */
    return date;
}

} // namespace

class InventoryTest : public ::testing::Test {
protected:
    void SetUp() override { initInventory(&inventory); }
    Inventory inventory;
};

TEST_F(InventoryTest, AddItemStoresValidItem)
{
    FoodItem item = makeItem("MLK-001", 5, daysFromToday(5));
    EXPECT_EQ(RC_OK, addItem(&inventory, &item));
    EXPECT_EQ(1, inventory.count);
    EXPECT_EQ(0, findItemIndexById(&inventory, "MLK-001"));
}

TEST_F(InventoryTest, AddItemRejectsDuplicateId)
{
    FoodItem item = makeItem("MLK-001", 5, daysFromToday(5));
    ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    EXPECT_EQ(RC_ERR_DUPLICATE, addItem(&inventory, &item));
    EXPECT_EQ(1, inventory.count);
}

TEST_F(InventoryTest, AddItemRejectsInvalidAndNullInput)
{
    FoodItem item = makeItem("MLK-001", 0, daysFromToday(5));
    EXPECT_EQ(RC_ERR_INVALID, addItem(&inventory, &item));
    EXPECT_EQ(RC_ERR_NULL, addItem(&inventory, NULL));
    EXPECT_EQ(RC_ERR_NULL, addItem(NULL, &item));
}

TEST_F(InventoryTest, AddItemFailsWhenInventoryIsFull)
{
    char id[MAX_ID_LEN];
    for (int i = 0; i < MAX_ITEMS; i++) {
        std::snprintf(id, sizeof(id), "ITM-%03d", i);
        FoodItem item = makeItem(id, 1, daysFromToday(5));
        ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    }
    FoodItem extra = makeItem("EXTRA-1", 1, daysFromToday(5));
    EXPECT_EQ(RC_ERR_FULL, addItem(&inventory, &extra));
}

TEST_F(InventoryTest, FindReturnsMinusOneForMissingId)
{
    EXPECT_EQ(-1, findItemIndexById(&inventory, "NOPE-1"));
    EXPECT_EQ(-1, findItemIndexById(&inventory, NULL));
}

TEST_F(InventoryTest, RemoveQuantityPartialConsumptionKeepsItem)
{
    FoodItem item = makeItem("MLK-001", 5, daysFromToday(5));
    ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    EXPECT_EQ(RC_OK, removeQuantity(&inventory, "MLK-001", 2, DISPOSE_CONSUMED));
    EXPECT_EQ(3, inventory.items[0].quantity);
    EXPECT_EQ(2, inventory.consumedUnits);
    EXPECT_NEAR(4.0, inventory.consumedValue, 1e-9);
}

TEST_F(InventoryTest, RemoveFullQuantityDeletesItemAndRecordsWaste)
{
    FoodItem item = makeItem("MLK-001", 3, daysFromToday(5));
    ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    EXPECT_EQ(RC_OK, removeQuantity(&inventory, "MLK-001", 3, DISPOSE_WASTED));
    EXPECT_EQ(0, inventory.count);
    EXPECT_EQ(3, inventory.wastedUnits);
    EXPECT_NEAR(6.0, inventory.wastedValue, 1e-9);
}

TEST_F(InventoryTest, RemoveQuantityRejectsBadRequests)
{
    FoodItem item = makeItem("MLK-001", 3, daysFromToday(5));
    EXPECT_EQ(RC_ERR_EMPTY, removeQuantity(&inventory, "MLK-001", 1, DISPOSE_CONSUMED));
    ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    EXPECT_EQ(RC_ERR_NOT_FOUND, removeQuantity(&inventory, "NOPE-1", 1, DISPOSE_CONSUMED));
    EXPECT_EQ(RC_ERR_INVALID, removeQuantity(&inventory, "MLK-001", 4, DISPOSE_CONSUMED));
    EXPECT_EQ(RC_ERR_INVALID, removeQuantity(&inventory, "MLK-001", 0, DISPOSE_CONSUMED));
    EXPECT_EQ(3, inventory.items[0].quantity);
}

TEST(DetermineStatus, ExpiryBoundaries)
{
    FoodStatus status;
    FoodItem expired = makeItem("AAA-1", 1, daysFromToday(-1));
    FoodItem today = makeItem("AAA-2", 1, daysFromToday(0));
    FoodItem lastSoon = makeItem("AAA-3", 1, daysFromToday(EXPIRING_SOON_DAYS));
    FoodItem fresh = makeItem("AAA-4", 1, daysFromToday(EXPIRING_SOON_DAYS + 1));

    ASSERT_EQ(RC_OK, determineStatus(&expired, TODAY, &status));
    EXPECT_EQ(FOOD_EXPIRED, status);
    ASSERT_EQ(RC_OK, determineStatus(&today, TODAY, &status));
    EXPECT_EQ(FOOD_EXPIRING_SOON, status);
    ASSERT_EQ(RC_OK, determineStatus(&lastSoon, TODAY, &status));
    EXPECT_EQ(FOOD_EXPIRING_SOON, status);
    ASSERT_EQ(RC_OK, determineStatus(&fresh, TODAY, &status));
    EXPECT_EQ(FOOD_FRESH, status);
}

TEST(DetermineStatus, RejectsNullArguments)
{
    FoodStatus status;
    FoodItem item = makeItem("AAA-1", 1, daysFromToday(1));
    EXPECT_EQ(RC_ERR_NULL, determineStatus(NULL, TODAY, &status));
    EXPECT_EQ(RC_ERR_NULL, determineStatus(&item, TODAY, NULL));
}

TEST_F(InventoryTest, SortByExpiryPutsEarliestFirst)
{
    FoodItem late = makeItem("LATE-1", 1, daysFromToday(10));
    FoodItem early = makeItem("EARLY-1", 1, daysFromToday(1));
    FoodItem middle = makeItem("MID-1", 1, daysFromToday(5));
    ASSERT_EQ(RC_OK, addItem(&inventory, &late));
    ASSERT_EQ(RC_OK, addItem(&inventory, &early));
    ASSERT_EQ(RC_OK, addItem(&inventory, &middle));

    sortByExpiry(&inventory);

    EXPECT_STREQ("EARLY-1", inventory.items[0].id);
    EXPECT_STREQ("MID-1", inventory.items[1].id);
    EXPECT_STREQ("LATE-1", inventory.items[2].id);
}

TEST_F(InventoryTest, DiscardExpiredRemovesOnlyExpiredAndCountsWaste)
{
    FoodItem expiredA = makeItem("EXP-1", 2, daysFromToday(-3));
    FoodItem fresh = makeItem("FRS-1", 4, daysFromToday(10));
    FoodItem expiredB = makeItem("EXP-2", 1, daysFromToday(-1));
    ASSERT_EQ(RC_OK, addItem(&inventory, &expiredA));
    ASSERT_EQ(RC_OK, addItem(&inventory, &fresh));
    ASSERT_EQ(RC_OK, addItem(&inventory, &expiredB));

    int removed = 0;
    ASSERT_EQ(RC_OK, discardExpiredItems(&inventory, TODAY, &removed));

    EXPECT_EQ(2, removed);
    EXPECT_EQ(1, inventory.count);
    EXPECT_STREQ("FRS-1", inventory.items[0].id);
    EXPECT_EQ(3, inventory.wastedUnits);
    EXPECT_NEAR(6.0, inventory.wastedValue, 1e-9);
}
