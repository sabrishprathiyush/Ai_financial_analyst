
#include <gtest/gtest.h>
#include "../sensitivity_analysis.hpp"

TEST(SensitivityAnalysisTest, GeneratesNineScenarios)
{
    SensitivityAnalysis analysis;

    std::vector<SensitivityResult> results = analysis.analyze(
        100,  // Current FCF
        8,    // Base growth rate
        10,   // Base discount rate
        3     // Terminal growth rate
    );

    // Check that nine scenarios are generated
    EXPECT_EQ(results.size(), 9);
}

TEST(SensitivityAnalysisTest, IncludesBaseCase)
{
    SensitivityAnalysis analysis;
    DCFValuation dcf;

    auto results = analysis.analyze(100, 8, 10, 3);

    DCFResult baseResult = dcf.calculateDCF(100, 8, 10, 3);

    // The middle scenario is the base case
    EXPECT_DOUBLE_EQ(results[4].growthRate, 8);
    EXPECT_DOUBLE_EQ(results[4].discountRate, 10);

    EXPECT_NEAR(
        results[4].enterpriseValue,
        baseResult.enterpriseValue,
        0.01
    );
}
