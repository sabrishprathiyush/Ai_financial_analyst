
#ifndef SENSITIVITY_ANALYSIS_HPP
#define SENSITIVITY_ANALYSIS_HPP

#include <vector>
#include "dcf_valuation.hpp"

struct SensitivityResult
{
    double growthRate;
    double discountRate;
    double enterpriseValue;
};

class SensitivityAnalysis
{
public:
    std::vector<SensitivityResult> analyze(
        double currentFCF,
        double baseGrowthRate,
        double baseDiscountRate,
        double terminalGrowthRate
    );
};

#endif
