#include "OrderStatus.h"

namespace cafe {

    std::string statusToString(OrderStatus status) {
        switch (status) {
        case OrderStatus::Created:
            return "Created";
        case OrderStatus::Preparing:
            return "Preparing";
        case OrderStatus::Ready:
            return "Ready";
        case OrderStatus::Served:
            return "Served";
        case OrderStatus::Paid:
            return "Paid";
        case OrderStatus::Cancelled:
            return "Cancelled";
        }
        return "Unknown";
    }

}