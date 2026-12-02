#include "Dish.h"
#include "Drink.h"
#include "Exceptions.h"

#include <gtest/gtest.h>
#include <memory>

using namespace cafe;

TEST(MenuItemTest, DishPriceAndDescription) {
    Dish plainDish(1, "Steak", 500.0, 20, 300, false);
    EXPECT_DOUBLE_EQ(plainDish.getPrice(), 500.0);
    EXPECT_EQ(plainDish.getCategory(), "Dish");
    EXPECT_EQ(plainDish.getDescription(), "Steak (300 g)");

    Dish vegWithGarnish(2, "Salad", 300.0, 10, 250, true, true, 50.0);
    EXPECT_DOUBLE_EQ(vegWithGarnish.getPrice(), 350.0);
    EXPECT_EQ(vegWithGarnish.getDescription(), "Salad (250 g, veg, +garnish)");

    vegWithGarnish.setExtraGarnish(false);
    EXPECT_DOUBLE_EQ(vegWithGarnish.getPrice(), 300.0);
}

TEST(MenuItemTest, DrinkSizePricingAndDescription) {
    Drink smallTea(3, "Tea", 100.0, 3, 250, DrinkSize::Small, true);
    Drink mediumLatte(4, "Latte", 200.0, 4, 350, DrinkSize::Medium, true);
    Drink largeCola(5, "Cola", 100.0, 1, 500, DrinkSize::Large, false);

    EXPECT_DOUBLE_EQ(smallTea.getPrice(), 100.0);
    EXPECT_DOUBLE_EQ(mediumLatte.getPrice(), 220.0);
    EXPECT_DOUBLE_EQ(largeCola.getPrice(), 125.0);

    EXPECT_EQ(smallTea.getCategory(), "Drink");
    EXPECT_EQ(smallTea.getCapacityMl(), 250);
    EXPECT_TRUE(smallTea.isHot());
    EXPECT_EQ(largeCola.getDescription(), "Cola (L, 500 ml, frost)");
}

TEST(MenuItemTest, PolymorphicAccessThroughBasePointer) {
    std::shared_ptr<MenuItem> dish = std::make_shared<Dish>(1, "Soup", 250.0, 12, 350, true);
    std::shared_ptr<MenuItem> drink = std::make_shared<Drink>(2, "Juice", 120.0, 2, 300, DrinkSize::Medium, false);

    EXPECT_DOUBLE_EQ(dish->getPrice(), 250.0);
    EXPECT_DOUBLE_EQ(drink->getPrice(), 132.0);
}

TEST(MenuItemTest, InvalidArgumentsThrow) {
    EXPECT_THROW(Dish(0, "Steak", 500.0, 20, 300, false), InvalidArgumentError);
    EXPECT_THROW(Dish(1, "", 500.0, 20, 300, false), InvalidArgumentError);
    EXPECT_THROW(Dish(1, "Steak", -10.0, 20, 300, false), InvalidArgumentError);
    EXPECT_THROW(Dish(1, "Steak", 500.0, -5, 300, false), InvalidArgumentError);
    EXPECT_THROW(Dish(1, "Steak", 500.0, 20, 0, false), InvalidArgumentError);
    EXPECT_THROW(Dish(1, "Steak", 500.0, 20, 300, false, true, -20.0), InvalidArgumentError);
    EXPECT_THROW(Drink(2, "Water", 50.0, 1, 0, DrinkSize::Small, false), InvalidArgumentError);
}