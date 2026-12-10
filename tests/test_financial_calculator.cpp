
#include <gtest/gtest.h>
#include <stdexcept>
#include "../financial_calculator.hpp"

TEST(FinancialCalculatorTest, RevenueGrowth)
{
    FinancialCalculator calculator;

    double result = calculator.calculateRevenueGrowth(110, 100);

    EXPECT_DOUBLE_EQ(result, 10.0);
}

TEST(FinancialCalculatorTest, ProfitMargin)
{
    FinancialCalculator calculator;

    double result = calculator.calculateProfitMargin(20, 100);

    EXPECT_DOUBLE_EQ(result, 20.0);
}

TEST(FinancialCalculatorTest, DebtToAssetRatio)
{
    FinancialCalculator calculator;

    double result = calculator.calculateDebtToAssetRatio(40, 100);

    EXPECT_DOUBLE_EQ(result, 40.0);
}
TEST(FinancialCalculatorTest, RevenueGrowthRejectsZeroPreviousRevenue)
{
    FinancialCalculator calculator;

    EXPECT_THROW(
        calculator.calculateRevenueGrowth(110, 0),
        std::invalid_argument
    );
}
TEST(FinancialCalculatorTest, ProfitMarginRejectsZeroRevenue)
{
    FinancialCalculator calculator;

    EXPECT_THROW(
        calculator.calculateProfitMargin(20, 0),
        std::invalid_argument
    );
}
TEST(FinancialCalculatorTest, DebtToAssetRatioRejectsZeroAssets)
{
    FinancialCalculator calculator;

    EXPECT_THROW(
        calculator.calculateDebtToAssetRatio(40, 0),
        std::invalid_argument
    );
}
TEST(FinancialCalculatorTest, ReturnOnAssets)
{
    FinancialCalculator calculator;

    double result = calculator.calculateROA(20, 100, 100);

    EXPECT_DOUBLE_EQ(result, 20.0);
}
TEST(FinancialCalculatorTest, ReturnOnAssetsRejectsZeroAssets)
{
    FinancialCalculator calculator;

    EXPECT_THROW(
        calculator.calculateROA(20, 0, 100),
        std::invalid_argument
    );
}