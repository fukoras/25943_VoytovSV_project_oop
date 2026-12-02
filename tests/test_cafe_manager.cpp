#include "CafeManager.h"
#include "Discount.h"
#include "Dish.h"
#include "Drink.h"
#include "Exceptions.h"

#include <gtest/gtest.h>
#include <memory>

using namespace cafe;

class CafeManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        manager.addMenuItem(std::make_shared<Dish>(1, "Carbonara", 450.0, 15, 320, false));
        manager.addMenuItem(std::make_shared<Dish>(2, "Salad", 300.0, 8, 250, true));
        manager.addMenuItem(std::make_shared<Drink>(3, "Espresso", 120.0, 2, 60, DrinkSize::Small, true));
    }

    CafeManager manager;
};

TEST_F(CafeManagerTest, MenuManagementAndFiltering) {
    EXPECT_THROW(
        manager.addMenuItem(std::make_shared<Dish>(1, "Duplicate", 100.0, 5, 100, true)),
        InvalidArgumentError);

    auto dishes = manager.getMenuByCategory("Dish");
    ASSERT_EQ(dishes.size(), 2u);
    EXPECT_EQ(dishes[0]->getId(), 1);
    EXPECT_EQ(dishes[1]->getId(), 2);

    manager.removeMenuItem(2);
    EXPECT_THROW(manager.getMenuItem(2), NotFoundError);
}

TEST_F(CafeManagerTest, ActiveOrdersSortingAndRevenueCalculation) {
    int id1 = manager.createOrder(1);
    manager.addItemToOrder(id1, 1, 1);
    manager.updateOrderStatus(id1, OrderStatus::Preparing);

    int id2 = manager.createOrder(2);
    manager.addItemToOrder(id2, 2, 1);
    manager.updateOrderStatus(id2, OrderStatus::Preparing);

    int id3 = manager.createOrder(3);
    manager.addItemToOrder(id3, 3, 2);
    manager.updateOrderStatus(id3, OrderStatus::Preparing);

    auto sorted = manager.getActiveOrdersSortedByPrepTime();
    ASSERT_EQ(sorted.size(), 3u);
    EXPECT_EQ(sorted[0]->getId(), id3);
    EXPECT_EQ(sorted[1]->getId(), id2);
    EXPECT_EQ(sorted[2]->getId(), id1);

    manager.updateOrderStatus(id1, OrderStatus::Ready);
    manager.updateOrderStatus(id1, OrderStatus::Served);
    manager.closeAndGetReceipt(id1);

    manager.updateOrderStatus(id3, OrderStatus::Cancelled);

    EXPECT_DOUBLE_EQ(manager.getTotalRevenue(), 450.0);

    auto paidIds = manager.getOrderIdsByStatus(OrderStatus::Paid);
    ASSERT_EQ(paidIds.size(), 1u);
    EXPECT_EQ(paidIds[0], id1);
}