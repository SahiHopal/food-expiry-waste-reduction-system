#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <string>

extern "C" {
#include "file_handler.h"
}

namespace {
const char *TEMP_PATH = "test_tmp_inventory.txt";
}

class FileHandlerTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        initInventory(&inventory);
        std::remove(TEMP_PATH);
    }
    void TearDown() override { std::remove(TEMP_PATH); }

    void writeFile(const std::string &content)
    {
        std::ofstream out(TEMP_PATH);
        out << content;
    }

    Inventory inventory;
};

TEST_F(FileHandlerTest, SaveThenLoadRestoresAllData)
{
    FoodItem item = {};
    std::snprintf(item.id, sizeof(item.id), "MLK-001");
    std::snprintf(item.name, sizeof(item.name), "Full Cream Milk");
    item.category = CAT_DAIRY;
    item.quantity = 4;
    item.unitPrice = 1.25;
    item.purchaseDate = {2026, 12, 15};
    item.expiryDate = {2026, 12, 22};
    ASSERT_EQ(RC_OK, addItem(&inventory, &item));
    inventory.consumedUnits = 7;
    inventory.wastedUnits = 2;
    inventory.consumedValue = 10.5;
    inventory.wastedValue = 2.5;

    ASSERT_EQ(RC_OK, saveInventory(TEMP_PATH, &inventory));

    Inventory loaded;
    initInventory(&loaded);
    ASSERT_EQ(RC_OK, loadInventory(TEMP_PATH, &loaded));
    ASSERT_EQ(1, loaded.count);
    EXPECT_STREQ("MLK-001", loaded.items[0].id);
    EXPECT_STREQ("Full Cream Milk", loaded.items[0].name);
    EXPECT_EQ(4, loaded.items[0].quantity);
    EXPECT_NEAR(1.25, loaded.items[0].unitPrice, 1e-9);
    EXPECT_EQ(22, loaded.items[0].expiryDate.day);
    EXPECT_EQ(7, loaded.consumedUnits);
    EXPECT_EQ(2, loaded.wastedUnits);
    EXPECT_NEAR(2.5, loaded.wastedValue, 1e-9);
}

TEST_F(FileHandlerTest, LoadMissingFileReportsOpenError)
{
    EXPECT_EQ(RC_ERR_FILE_OPEN, loadInventory("test_tmp_does_not_exist.txt", &inventory));
}

TEST_F(FileHandlerTest, LoadRejectsNullArguments)
{
    EXPECT_EQ(RC_ERR_NULL, loadInventory(NULL, &inventory));
    EXPECT_EQ(RC_ERR_NULL, loadInventory(TEMP_PATH, NULL));
    EXPECT_EQ(RC_ERR_NULL, saveInventory(TEMP_PATH, NULL));
}

TEST_F(FileHandlerTest, CorruptLineFailsAndLeavesInventoryUntouched)
{
    FoodItem existing = {};
    std::snprintf(existing.id, sizeof(existing.id), "KEEP-1");
    std::snprintf(existing.name, sizeof(existing.name), "Keep me");
    existing.category = CAT_OTHER;
    existing.quantity = 1;
    existing.unitPrice = 1.0;
    existing.purchaseDate = {2026, 12, 1};
    existing.expiryDate = {2026, 12, 30};
    ASSERT_EQ(RC_OK, addItem(&inventory, &existing));

    writeFile("STATS|0|0|0.00|0.00\nMLK-001|Milk|0|four|1.20|2026-12-15|2026-12-22\n");

    EXPECT_EQ(RC_ERR_FILE_FORMAT, loadInventory(TEMP_PATH, &inventory));
    EXPECT_EQ(1, inventory.count);
    EXPECT_STREQ("KEEP-1", inventory.items[0].id);
}

TEST_F(FileHandlerTest, LoadRejectsWrongFieldCountAndBadDate)
{
    writeFile("STATS|0|0|0.00|0.00\nMLK-001|Milk|0|4|1.20|2026-12-15\n");
    EXPECT_EQ(RC_ERR_FILE_FORMAT, loadInventory(TEMP_PATH, &inventory));

    writeFile("STATS|0|0|0.00|0.00\nMLK-001|Milk|0|4|1.20|2026-12-15|2026-02-30\n");
    EXPECT_EQ(RC_ERR_FILE_FORMAT, loadInventory(TEMP_PATH, &inventory));
}

TEST_F(FileHandlerTest, LoadRejectsDuplicateIdsAndBadStats)
{
    writeFile("STATS|0|0|0.00|0.00\n"
              "MLK-001|Milk|0|4|1.20|2026-12-15|2026-12-22\n"
              "MLK-001|Milk again|0|1|1.20|2026-12-15|2026-12-22\n");
    EXPECT_EQ(RC_ERR_FILE_FORMAT, loadInventory(TEMP_PATH, &inventory));

    writeFile("STATS|-1|0|0.00|0.00\n");
    EXPECT_EQ(RC_ERR_FILE_FORMAT, loadInventory(TEMP_PATH, &inventory));
}

TEST_F(FileHandlerTest, EmptyFileLoadsEmptyInventory)
{
    writeFile("");
    EXPECT_EQ(RC_OK, loadInventory(TEMP_PATH, &inventory));
    EXPECT_EQ(0, inventory.count);
}
