
#include <gtest/gtest.h>
#include "../investment_decision.hpp"

TEST(InvestmentDecisionTest, CalculatesEquityValue)
{
    InvestmentDecision decision;

    InvestmentResult result = decision.analyze(
        1000,  // Enterprise value
        200,   // Cash
        100,   // Total debt
        100,   // Shares outstanding
        10     // Market price
    );

    EXPECT_DOUBLE_EQ(result.equityValue, 1100.0);
}

TEST(InvestmentDecisionTest, CalculatesIntrinsicValue)
{
    InvestmentDecision decision;

    InvestmentResult result = decision.analyze(
        1000, 200, 100, 100, 10
    );

    EXPECT_DOUBLE_EQ(result.intrinsicValue, 11.0);
}

TEST(InvestmentDecisionTest, CalculatesUpsidePercentage)
{
    InvestmentDecision decision;

    InvestmentResult result = decision.analyze(
        1000, 200, 100, 100, 10
    );

    EXPECT_DOUBLE_EQ(result.upsidePercentage, 10.0);
}

TEST(InvestmentDecisionTest, RejectsNegativeEnterpriseValue)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(-100, 200, 100, 100, 10),
        std::invalid_argument
    );
}

TEST(InvestmentDecisionTest, RejectsNegativeCash)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(1000, -200, 100, 100, 10),
        std::invalid_argument
    );
}

TEST(InvestmentDecisionTest, RejectsNegativeDebt)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(1000, 200, -100, 100, 10),
        std::invalid_argument
    );
}

TEST(InvestmentDecisionTest, RejectsZeroShares)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(1000, 200, 100, 0, 10),
        std::invalid_argument
    );
}

TEST(InvestmentDecisionTest, RejectsZeroMarketPrice)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(1000, 200, 100, 100, 0),
        std::invalid_argument
    );
}

TEST(InvestmentDecisionTest, RejectsNonPositiveEquityValue)
{
    InvestmentDecision decision;

    EXPECT_THROW(
        decision.analyze(100, 0, 200, 100, 10),
        std::invalid_argument
    );
}
