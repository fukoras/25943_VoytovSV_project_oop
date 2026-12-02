include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(cafe_tests
    test_menu_items.cpp
    test_discounts.cpp
    test_order.cpp
    test_cafe_manager.cpp
)

target_link_libraries(cafe_tests PRIVATE cafe_core GTest::gtest_main)

set_target_properties(cafe_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

include(GoogleTest)
gtest_discover_tests(cafe_tests)