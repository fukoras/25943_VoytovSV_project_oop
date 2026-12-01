#include "Receipt.h"

#include <iomanip>
#include <sstream>

namespace cafe {

    std::string Receipt::format() const {
        std::ostringstream os;
        os << std::fixed << std::setprecision(2);

        os << "========================================\n";
        os << "Order #" << orderId << " | Table " << tableNumber
            << " | Status: " << statusToString(status) << "\n";
        os << "----------------------------------------\n";

        for (const OrderLine& line : lines) {
            os << line.item->getDescription()
                << " x" << line.quantity
                << " @ " << line.unitPrice
                << " = " << line.lineTotal() << "\n";
        }

        os << "----------------------------------------\n";
        os << "Subtotal: " << subtotal << "\n";
        if (!discountName.empty()) {
            os << "Discount (" << discountName << "): -" << discountAmount << "\n";
        }
        else {
            os << "Discount: 0.00\n";
        }
        os << "Total:    " << total << "\n";
        os << "Est. prep time: " << estimatedPrepMinutes << " min\n";
        os << "========================================\n";

        return os.str();
    }

    std::ostream& operator<<(std::ostream& os, const Receipt& receipt) {
        os << receipt.format();
        return os;
    }

}