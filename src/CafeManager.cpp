#include "CafeManager.h"
#include "Exceptions.h"

#include <algorithm>
#include <numeric>
#include <utility>

namespace cafe {

    void CafeManager::addMenuItem(std::shared_ptr<MenuItem> item) {
        if (!item) {
            throw InvalidArgumentError("MenuItem pointer must not be null");
        }
        int id = item->getId();
        if (menu_.find(id) != menu_.end()) {
            throw InvalidArgumentError("MenuItem with this id already exists");
        }
        menu_.emplace(id, std::move(item));
    }

    void CafeManager::removeMenuItem(int itemId) {
        if (menu_.erase(itemId) == 0) {
            throw NotFoundError("MenuItem not found");
        }
    }

    std::shared_ptr<const MenuItem> CafeManager::getMenuItem(int itemId) const {
        auto it = menu_.find(itemId);
        if (it == menu_.end()) {
            throw NotFoundError("MenuItem not found");
        }
        return it->second;
    }

    std::vector<std::shared_ptr<const MenuItem>> CafeManager::getMenuByCategory(
        const std::string& category) const {
        std::vector<std::shared_ptr<const MenuItem>> result;
        for (const auto& [id, item] : menu_) {
            if (item->getCategory() == category) {
                result.push_back(item);
            }
        }
        std::sort(result.begin(), result.end(),
            [](const auto& a, const auto& b) { return a->getId() < b->getId(); });
        return result;
    }

    std::vector<std::shared_ptr<const MenuItem>> CafeManager::getAllMenuItems() const {
        std::vector<std::shared_ptr<const MenuItem>> result;
        result.reserve(menu_.size());
        for (const auto& [id, item] : menu_) {
            result.push_back(item);
        }
        std::sort(result.begin(), result.end(),
            [](const auto& a, const auto& b) { return a->getId() < b->getId(); });
        return result;
    }

    int CafeManager::createOrder(int tableNumber) {
        Order order(nextOrderId_, tableNumber);
        int id = nextOrderId_;
        orders_.emplace(id, std::move(order));
        ++nextOrderId_;
        return id;
    }

    Order& CafeManager::getOrder(int orderId) {
        auto it = orders_.find(orderId);
        if (it == orders_.end()) {
            throw NotFoundError("Order not found");
        }
        return it->second;
    }

    const Order& CafeManager::getOrder(int orderId) const {
        auto it = orders_.find(orderId);
        if (it == orders_.end()) {
            throw NotFoundError("Order not found");
        }
        return it->second;
    }

    void CafeManager::addItemToOrder(int orderId, int menuItemId, int quantity) {
        Order& order = getOrder(orderId);
        auto item = getMenuItem(menuItemId);
        order.addItem(std::move(item), quantity);
    }

    void CafeManager::updateOrderStatus(int orderId, OrderStatus status) {
        getOrder(orderId).setStatus(status);
    }

    void CafeManager::applyDiscountToOrder(int orderId, std::shared_ptr<const Discount> discount) {
        getOrder(orderId).setDiscount(std::move(discount));
    }

    Receipt CafeManager::closeAndGetReceipt(int orderId) {
        Order& order = getOrder(orderId);
        if (order.getStatus() != OrderStatus::Paid) {
            order.setStatus(OrderStatus::Paid);
        }
        return order.generateReceipt();
    }

    std::vector<int> CafeManager::getOrderIdsByStatus(OrderStatus status) const {
        std::vector<int> result;
        for (const auto& [id, order] : orders_) {
            if (order.getStatus() == status) {
                result.push_back(id);
            }
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    double CafeManager::getTotalRevenue() const {
        return std::accumulate(orders_.begin(), orders_.end(), 0.0,
            [](double acc, const auto& entry) {
                const Order& order = entry.second;
                if (order.getStatus() == OrderStatus::Paid) {
                    return acc + order.getTotal();
                }
                return acc;
            });
    }

    std::vector<const Order*> CafeManager::getActiveOrdersSortedByPrepTime() const {
        std::vector<const Order*> active;
        for (const auto& [id, order] : orders_) {
            OrderStatus st = order.getStatus();
            if (st == OrderStatus::Created ||
                st == OrderStatus::Preparing ||
                st == OrderStatus::Ready) {
                active.push_back(&order);
            }
        }

        std::sort(active.begin(), active.end(), [](const Order* a, const Order* b) {
            if (a->getEstimatedPrepTime() != b->getEstimatedPrepTime()) {
                return a->getEstimatedPrepTime() < b->getEstimatedPrepTime();
            }
            return a->getId() < b->getId();
            });

        return active;
    }

}