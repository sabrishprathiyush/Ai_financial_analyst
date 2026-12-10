
cmake_minimum_required(VERSION 3.16)

project(AIFinancialAnalyst)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# Enable compiler warnings
add_compile_options(-Wall -Wextra -Wpedantic)

# Main application
add_executable(financial_analyst
    main.cpp
    financial_calculator.cpp
    json_parser.cpp
    dcf_valuation.cpp
    sensitivity_analysis.cpp
    investment_decision.cpp
)

# Enable automated testing
enable_testing()

# Find GoogleTest
find_package(GTest REQUIRED)

# Create test executable
add_executable(financial_calculator_tests
    tests/test_financial_calculator.cpp
    financial_calculator.cpp
)

# Link GoogleTest
target_link_libraries(financial_calculator_tests
    PRIVATE
    GTest::gtest_main
)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(financial_calculator_tests)

# DCF automated tests
add_executable(dcf_valuation_tests
    tests/test_dcf_valuation.cpp
    dcf_valuation.cpp
)

# Link GoogleTest
target_link_libraries(dcf_valuation_tests
    PRIVATE
    GTest::gtest_main
)

# Register DCF tests
gtest_discover_tests(dcf_valuation_tests)
# Sensitivity Analysis automated tests
add_executable(sensitivity_analysis_tests
    tests/test_sensitivity_analysis.cpp
    sensitivity_analysis.cpp
    dcf_valuation.cpp
)

# Link GoogleTest
target_link_libraries(sensitivity_analysis_tests
    PRIVATE
    GTest::gtest_main
)

# Register tests
gtest_discover_tests(sensitivity_analysis_tests)

# Investment Decision automated tests
add_executable(investment_decision_tests
    tests/test_investment_decision.cpp
    investment_decision.cpp
)

# Link GoogleTest
target_link_libraries(investment_decision_tests
    PRIVATE
    GTest::gtest_main
)

# Register Investment Decision tests
gtest_discover_tests(investment_decision_tests)
