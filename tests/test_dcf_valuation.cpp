
#include <gtest/gtest.h>
#include <stdexcept>
#include "../dcf_valuation.hpp"

TEST(DCFValuationTest, CalculatesEnterpriseValue)
{
    DCFValuation dcf;

    DCFResult result = dcf.calculateDCF(
        100,   // Current free cash flow
        0,     // Growth rate: 0%
        10,    // Discount rate: 10%
        0      // Terminal growth rate: 0%
    );

    EXPECT_NEAR(result.enterpriseValue, 1000.0, 0.01);
}
TEST(DCFValuationTest, RejectsNegativeFreeCashFlow)
{
    DCFValuation dcf;

    EXPECT_THROW(
        dcf.calculateDCF(-100, 8, 10, 3),
        std::invalid_argument
    );
}
TEST(DCFValuationTest, RejectsGrowthRateBelowMinus100)
{
    DCFValuation dcf;

    EXPECT_THROW(
        dcf.calculateDCF(100, -100, 10, 3),
        std::invalid_argument
    );
}
TEST(DCFValuationTest, RejectsZeroDiscountRate)
{
    DCFValuation dcf;

    EXPECT_THROW(
        dcf.calculateDCF(100, 8, 0, 3),
        std::invalid_argument
    );
}
TEST(DCFValuationTest, RejectsTerminalGrowthGreaterThanDiscountRate)
{
    DCFValuation dcf;

    EXPECT_THROW(
        dcf.calculateDCF(100, 8, 3, 5),
        std::invalid_argument
    );
}