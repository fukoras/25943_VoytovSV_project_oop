#include "CafeManager.h"
#include "Discount.h"
#include "Dish.h"
#include "Drink.h"
#include "Exceptions.h"

#include <iostream>
#include <memory>

int main() {
    using namespace cafe;

    CafeManager manager;

    manager.addMenuItem(std::make_shared<Dish>(1, "Carbonara", 450.0, 15, 320, false));
    manager.addMenuItem(std::make_shared<Dish>(2, "Greek Salad", 320.0, 8, 250, true));
    manager.addMenuItem(std::make_shared<Dish>(3, "Grilled Tormentor", 680.0, 20, 280, false, true, 120.0));
    manager.addMenuItem(std::make_shared<Drink>(4, "Cappuccino", 180.0, 4, 300, DrinkSize::Medium, true));
    manager.addMenuItem(std::make_shared<Drink>(5, "Lemonade", 150.0, 3, 400, DrinkSize::Large, false));

    int order1 = manager.createOrder(5);
    manager.addItemToOrder(order1, 1, 1);
    manager.addItemToOrder(order1, 4, 2);
    manager.applyDiscountToOrder(order1, std::make_shared<ComboDiscount>("Lunch Combo 15%", 15.0));

    int order2 = manager.createOrder(2);
    manager.addItemToOrder(order2, 2, 1);
    manager.addItemToOrder(order2, 5, 1);
    manager.applyDiscountToOrder(order2, std::make_shared<FixedDiscount>("Coupon 100", 100.0, 400.0));

    manager.updateOrderStatus(order1, OrderStatus::Preparing);
    manager.updateOrderStatus(order2, OrderStatus::Preparing);

    std::cout << "Active orders sorted by prep time:\n";
    for (const Order* ord : manager.getActiveOrdersSortedByPrepTime()) {
        std::cout << "  Order #" << ord->getId()
            << " (table " << ord->getTableNumber() << "): "
            << ord->getEstimatedPrepTime() << " min\n";
    }

    manager.updateOrderStatus(order1, OrderStatus::Ready);
    manager.updateOrderStatus(order1, OrderStatus::Served);
    Receipt receipt1 = manager.closeAndGetReceipt(order1);
    std::cout << "\n" << receipt1;

    try {
        manager.updateOrderStatus(order1, OrderStatus::Cancelled);
    }
    catch (const InvalidStatusTransitionError& ex) {
        std::cout << "Expected error: " << ex.what() << "\n";
    }

    std::cout << "Total revenue: " << manager.getTotalRevenue() << "\n";
    return 0;
}