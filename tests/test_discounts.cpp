#include "Discount.h"
#include "Dish.h"
#include "Drink.h"
#include "Exceptions.h"
#include "Order.h"

#include <gtest/gtest.h>
#include <memory>

using namespace cafe;

TEST(DiscountTest, PercentageDiscountCalculation) {
    Order order(1, 3);
    order.addItem(std::make_shared<Dish>(1, "Pasta", 400.0, 15, 300, false), 1);
    order.addItem(std::make_shared<Drink>(2, "Tea", 100.0, 2, 250, DrinkSize::Small, true), 1);

    PercentageDiscount discount("VIP 10%", 10.0);
    EXPECT_DOUBLE_EQ(discount.calculate(order), 50.0);
}

TEST(DiscountTest, FixedDiscountThresholdAndCap) {
    Order order(1, 3);
    order.addItem(std::make_shared<Dish>(1, "Salad", 350.0, 8, 250, true), 1);

    FixedDiscount coupon("Promo 150", 150.0, 400.0);
    EXPECT_DOUBLE_EQ(coupon.calculate(order), 0.0);

    order.addItem(std::make_shared<Drink>(2, "Coffee", 150.0, 3, 200, DrinkSize::Small, true), 1);
    EXPECT_DOUBLE_EQ(coupon.calculate(order), 150.0);

    FixedDiscount hugeCoupon("Mega 1000", 1000.0, 0.0);
    EXPECT_DOUBLE_EQ(hugeCoupon.calculate(order), 500.0);
}

TEST(DiscountTest, ComboDiscountRequiresBothDishAndDrink) {
    auto dish = std::make_shared<Dish>(1, "Burger", 400.0, 15, 350, false);
    auto drink = std::make_shared<Drink>(2, "Cola", 100.0, 1, 300, DrinkSize::Small, false);
    ComboDiscount combo("Combo 20%", 20.0);

    Order onlyDishOrder(1, 1);
    onlyDishOrder.addItem(dish, 1);
    EXPECT_DOUBLE_EQ(combo.calculate(onlyDishOrder), 0.0);

    Order onlyDrinkOrder(2, 2);
    onlyDrinkOrder.addItem(drink, 2);
    EXPECT_DOUBLE_EQ(combo.calculate(onlyDrinkOrder), 0.0);

    Order comboOrder(3, 3);
    comboOrder.addItem(dish, 1);
    comboOrder.addItem(drink, 1);
    EXPECT_DOUBLE_EQ(combo.calculate(comboOrder), 100.0);
}

TEST(DiscountTest, InvalidDiscountParametersThrow) {
    EXPECT_THROW(PercentageDiscount("", 10.0), InvalidArgumentError);
    EXPECT_THROW(PercentageDiscount("Bad", -5.0), InvalidArgumentError);
    EXPECT_THROW(PercentageDiscount("Bad", 105.0), InvalidArgumentError);
    EXPECT_THROW(FixedDiscount("Bad", -10.0, 0.0), InvalidArgumentError);
    EXPECT_THROW(FixedDiscount("Bad", 50.0, -1.0), InvalidArgumentError);
    EXPECT_THROW(ComboDiscount("Bad", 120.0), InvalidArgumentError);
}