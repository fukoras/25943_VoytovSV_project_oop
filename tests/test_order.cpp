#include "Discount.h"
#include "Dish.h"
#include "Drink.h"
#include "Exceptions.h"
#include "Order.h"

#include <gtest/gtest.h>
#include <memory>

using namespace cafe;

TEST(OrderTest, AddMergeAndRemoveItems) {
    Order order(1, 4);
    auto dish = std::make_shared<Dish>(1, "Pizza", 550.0, 18, 450, false);

    order.addItem(dish, 1);
    order.addItem(dish, 2);
    ASSERT_EQ(order.getItems().size(), 1u);
    EXPECT_EQ(order.getItems()[0].quantity, 3);
    EXPECT_DOUBLE_EQ(order.getSubtotal(), 1650.0);

    order.removeItem(1, 1);
    EXPECT_EQ(order.getItems()[0].quantity, 2);

    order.removeItem(1, 2);
    EXPECT_TRUE(order.isEmpty());
    EXPECT_THROW(order.removeItem(1, 1), NotFoundError);
}

TEST(OrderTest, PriceSnapshotIsolatesOrderFromMenuPriceChanges) {
    Order order(1, 2);
    auto dish = std::make_shared<Dish>(1, "Risotto", 420.0, 16, 300, true);

    order.addItem(dish, 2);
    dish->setBasePrice(600.0);

    EXPECT_DOUBLE_EQ(order.getSubtotal(), 840.0);
}

TEST(OrderTest, EstimatedPrepTimeIsMaximumAcrossItems) {
    Order order(1, 7);
    order.addItem(std::make_shared<Drink>(1, "Espresso", 120.0, 2, 60, DrinkSize::Small, true), 2);
    order.addItem(std::make_shared<Dish>(2, "Steak", 700.0, 22, 320, false), 1);
    order.addItem(std::make_shared<Dish>(3, "Salad", 300.0, 7, 220, true), 1);

    EXPECT_EQ(order.getEstimatedPrepTime(), 22);
}

TEST(OrderTest, StatusStateMachineTransitions) {
    Order order(1, 1);
    EXPECT_THROW(order.setStatus(OrderStatus::Preparing), InvalidStatusTransitionError);

    auto dish = std::make_shared<Dish>(1, "Soup", 250.0, 10, 300, true);
    order.addItem(dish, 1);

    EXPECT_THROW(order.setStatus(OrderStatus::Paid), InvalidStatusTransitionError);

    order.setStatus(OrderStatus::Preparing);
    EXPECT_THROW(order.addItem(dish, 1), InvalidStatusTransitionError);

    order.setStatus(OrderStatus::Ready);
    order.setStatus(OrderStatus::Served);
    EXPECT_THROW(order.setStatus(OrderStatus::Cancelled), InvalidStatusTransitionError);

    order.setStatus(OrderStatus::Paid);
    EXPECT_THROW(order.setDiscount(std::make_shared<PercentageDiscount>("Late", 10.0)),
        InvalidStatusTransitionError);
}

TEST(OrderTest, ReceiptContainsExpectedTotals) {
    Order order(10, 6);
    order.addItem(std::make_shared<Dish>(1, "Pasta", 400.0, 15, 300, false), 1);
    order.setDiscount(std::make_shared<FixedDiscount>("Coupon", 50.0, 0.0));
    order.setStatus(OrderStatus::Preparing);
    order.setStatus(OrderStatus::Ready);
    order.setStatus(OrderStatus::Served);
    order.setStatus(OrderStatus::Paid);

    Receipt receipt = order.generateReceipt();
    EXPECT_EQ(receipt.orderId, 10);
    EXPECT_EQ(receipt.tableNumber, 6);
    EXPECT_DOUBLE_EQ(receipt.subtotal, 400.0);
    EXPECT_DOUBLE_EQ(receipt.discountAmount, 50.0);
    EXPECT_DOUBLE_EQ(receipt.total, 350.0);

    std::string text = receipt.format();
    EXPECT_NE(text.find("Order #10"), std::string::npos);
    EXPECT_NE(text.find("Total:    350.00"), std::string::npos);
}