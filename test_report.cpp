#include <gtest/gtest.h>

#include <cstdio>
#include <cstring>

extern "C" {
#include "report.h"
}

namespace {

const Date TODAY = {2026, 12, 20};

void addTestItem(Inventory *inventory, const char *id, int quantity, int expiryDay)
{
    FoodItem item;
    std::memset(&item, 0, sizeof(item));
    std::snprintf(item.id, sizeof(item.id), "%s", id);
    std::snprintf(item.name, sizeof(item.name), "Test item");
    item.category = CAT_FRUIT;
    item.quantity = quantity;
    item.unitPrice = 1.5;
    item.purchaseDate = {2026, 12, 1};
    item.expiryDate = {2026, 12, expiryDay};
    ASSERT_EQ(RC_OK, addItem(inventory, &item));
}

} // namespace

TEST(StockSummary, CountsEachStatusAndValues)
{
    Inventory inventory;
    StockSummary summary;
    initInventory(&inventory);
    addTestItem(&inventory, "EXP-1", 2, 18); /* expired */
    addTestItem(&inventory, "SON-1", 4, 22); /* expiring soon */
    addTestItem(&inventory, "FRS-1", 1, 30); /* fresh */

    ASSERT_EQ(RC_OK, calculateStockSummary(&inventory, TODAY, &summary));

    EXPECT_EQ(3, summary.totalItems);
    EXPECT_EQ(1, summary.expiredItems);
    EXPECT_EQ(1, summary.expiringSoonItems);
    EXPECT_EQ(1, summary.freshItems);
    EXPECT_NEAR(3.0, summary.expiredValue, 1e-9);
    EXPECT_NEAR(6.0, summary.atRiskValue, 1e-9);
    EXPECT_NEAR(10.5, summary.totalValue, 1e-9);
}

TEST(StockSummary, EmptyInventoryGivesZeroes)
{
    Inventory inventory;
    StockSummary summary;
    initInventory(&inventory);
    ASSERT_EQ(RC_OK, calculateStockSummary(&inventory, TODAY, &summary));
    EXPECT_EQ(0, summary.totalItems);
    EXPECT_NEAR(0.0, summary.totalValue, 1e-9);
}

TEST(StockSummary, RejectsNullArguments)
{
    Inventory inventory;
    StockSummary summary;
    initInventory(&inventory);
    EXPECT_EQ(RC_ERR_NULL, calculateStockSummary(NULL, TODAY, &summary));
    EXPECT_EQ(RC_ERR_NULL, calculateStockSummary(&inventory, TODAY, NULL));
}

TEST(WastePercentage, ZeroWhenNothingRecorded)
{
    Inventory inventory;
    initInventory(&inventory);
    EXPECT_NEAR(0.0, calculateWastePercentage(&inventory), 1e-9);
    EXPECT_NEAR(0.0, calculateWastePercentage(NULL), 1e-9);
}

TEST(WastePercentage, ComputesShareOfWastedUnits)
{
    Inventory inventory;
    initInventory(&inventory);
    inventory.consumedUnits = 30;
    inventory.wastedUnits = 10;
    EXPECT_NEAR(25.0, calculateWastePercentage(&inventory), 1e-9);
}

TEST(WasteRating, MessageChangesAtThresholds)
{
    const char *low = wasteRatingMessage(WASTE_LOW_PERCENT - 0.1);
    const char *moderate = wasteRatingMessage(WASTE_LOW_PERCENT);
    const char *high = wasteRatingMessage(WASTE_HIGH_PERCENT);
    EXPECT_STRNE(low, moderate);
    EXPECT_STRNE(moderate, high);
    EXPECT_STRNE(low, high);
}

TEST(ExpiringReport, PrintsOnlyItemsInsideWindow)
{
    Inventory inventory;
    initInventory(&inventory);
    addTestItem(&inventory, "EXP-1", 1, 18); /* already expired */
    addTestItem(&inventory, "SON-1", 1, 22); /* 2 days */
    addTestItem(&inventory, "FRS-1", 1, 30); /* 10 days */

    FILE *sink = std::tmpfile();
    ASSERT_NE(nullptr, sink);
    EXPECT_EQ(1, printExpiringReport(&inventory, TODAY, 7, sink));
    EXPECT_EQ(0, printExpiringReport(&inventory, TODAY, 1, sink));
    std::fclose(sink);
}

TEST(ExportReport, FailsWhenFileCannotBeOpened)
{
    Inventory inventory;
    initInventory(&inventory);
    EXPECT_EQ(RC_ERR_FILE_OPEN,
              exportReportToFile(&inventory, TODAY, "no_such_dir/report.txt"));
    EXPECT_EQ(RC_ERR_NULL, exportReportToFile(&inventory, TODAY, NULL));
}
