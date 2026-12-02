add_library(cafe_core
    CafeManager.cpp
    Discount.cpp
    Dish.cpp
    Drink.cpp
    MenuItem.cpp
    Order.cpp
    OrderStatus.cpp
    Receipt.cpp
)

target_include_directories(cafe_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(cafe_app main.cpp)
target_link_libraries(cafe_app PRIVATE cafe_core)