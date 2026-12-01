#include "Order.h"
#include "Exceptions.h"

#include <algorithm>
#include <cmath>
#include <utility>

namespace cafe {

    Order::Order(int id, int tableNumber)
        : id_(id), tableNumber_(tableNumber), status_(OrderStatus::Created) {
        if (id_ <= 0) {
            throw InvalidArgumentError("Order id must be positive");
        }
        if (tableNumber_ <= 0) {
            throw InvalidArgumentError("Table number must be positive");
        }
    }

    int Order::getId() const {
        return id_;
    }

    int Order::getTableNumber() const {
        return tableNumber_;
    }

    OrderStatus Order::getStatus() const {
        return status_;
    }

    const std::vector<OrderLine>& Order::getItems() const {
        return items_;
    }

    std::shared_ptr<const Discount> Order::getDiscount() const {
        return discount_;
    }

    bool Order::isEmpty() const {
        return items_.empty();
    }

    void Order::addItem(std::shared_ptr<const MenuItem> item, int quantity) {
        if (status_ != OrderStatus::Created) {
            throw InvalidStatusTransitionError("Items can only be added while order is in Created status");
        }
        if (!item) {
            throw InvalidArgumentError("MenuItem pointer must not be null");
        }
        if (quantity <= 0) {
            throw InvalidArgumentError("Quantity must be positive");
        }

        double priceSnapshot = item->getPrice();
        for (auto& line : items_) {
            if (line.item->getId() == item->getId() &&
                std::abs(line.unitPrice - priceSnapshot) < 1e-9) {
                line.quantity += quantity;
                return;
            }
        }

        items_.push_back(OrderLine{ std::move(item), quantity, priceSnapshot });
    }

    void Order::removeItem(int menuItemId, int quantity) {
        if (status_ != OrderStatus::Created) {
            throw InvalidStatusTransitionError("Items can only be removed while order is in Created status");
        }
        if (quantity <= 0) {
            throw InvalidArgumentError("Quantity to remove must be positive");
        }

        for (auto it = items_.begin(); it != items_.end(); ++it) {
            if (it->item->getId() == menuItemId) {
                if (quantity >= it->quantity) {
                    items_.erase(it);
                }
                else {
                    it->quantity -= quantity;
                }
                return;
            }
        }

        throw NotFoundError("Item not found in order");
    }

    void Order::setDiscount(std::shared_ptr<const Discount> discount) {
        if (status_ == OrderStatus::Paid || status_ == OrderStatus::Cancelled) {
            throw InvalidStatusTransitionError("Cannot apply discount to closed or cancelled order");
        }
        if (!discount) {
            throw InvalidArgumentError("Discount pointer must not be null");
        }
        discount_ = std::move(discount);
    }

    void Order::clearDiscount() {
        if (status_ == OrderStatus::Paid || status_ == OrderStatus::Cancelled) {
            throw InvalidStatusTransitionError("Cannot clear discount on closed or cancelled order");
        }
        discount_.reset();
    }

    bool Order::canTransitionTo(OrderStatus next) const {
        switch (status_) {
        case OrderStatus::Created:
            return next == OrderStatus::Preparing || next == OrderStatus::Cancelled;
        case OrderStatus::Preparing:
            return next == OrderStatus::Ready || next == OrderStatus::Cancelled;
        case OrderStatus::Ready:
            return next == OrderStatus::Served || next == OrderStatus::Cancelled;
        case OrderStatus::Served:
            return next == OrderStatus::Paid;
        case OrderStatus::Paid:
        case OrderStatus::Cancelled:
            return false;
        }
        return false;
    }

    void Order::setStatus(OrderStatus newStatus) {
        if (!canTransitionTo(newStatus)) {
            throw InvalidStatusTransitionError(
                "Invalid transition from " + statusToString(status_) +
                " to " + statusToString(newStatus));
        }
        if (status_ == OrderStatus::Created && newStatus == OrderStatus::Preparing && items_.empty()) {
            throw InvalidStatusTransitionError("Cannot start preparing an empty order");
        }
        status_ = newStatus;
    }

    double Order::getSubtotal() const {
        double sum = 0.0;
        for (const auto& line : items_) {
            sum += line.lineTotal();
        }
        return sum;
    }

    double Order::getDiscountAmount() const {
        if (!discount_) {
            return 0.0;
        }
        double subtotal = getSubtotal();
        return std::clamp(discount_->calculate(*this), 0.0, subtotal);
    }

    double Order::getTotal() const {
        return std::max(0.0, getSubtotal() - getDiscountAmount());
    }

    int Order::getEstimatedPrepTime() const {
        int maxTime = 0;
        for (const auto& line : items_) {
            maxTime = std::max(maxTime, line.item->getPrepTimeMinutes());
        }
        return maxTime;
    }

    Receipt Order::generateReceipt() const {
        Receipt receipt;
        receipt.orderId = id_;
        receipt.tableNumber = tableNumber_;
        receipt.status = status_;
        receipt.lines = items_;
        receipt.subtotal = getSubtotal();
        receipt.discountName = discount_ ? discount_->getName() : "";
        receipt.discountAmount = getDiscountAmount();
        receipt.total = getTotal();
        receipt.estimatedPrepMinutes = getEstimatedPrepTime();
        return receipt;
    }

}