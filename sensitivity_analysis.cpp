
#include "sensitivity_analysis.hpp"

#include <stdexcept>

std::vector<SensitivityResult> SensitivityAnalysis::analyze(
    double currentFCF,
    double baseGrowthRate,
    double baseDiscountRate,
    double terminalGrowthRate)
{
    DCFValuation calculator;

    // Test three growth assumptions
    double growthRates[] = {
        baseGrowthRate - 2.0,
        baseGrowthRate,
        baseGrowthRate + 2.0
    };

    // Test three discount rate assumptions
    double discountRates[] = {
        baseDiscountRate - 1.0,
        baseDiscountRate,
        baseDiscountRate + 1.0
    };

    std::vector<SensitivityResult> results;

    for (double discount : discountRates)
    {
        for (double growth : growthRates)
        {
            DCFResult dcf = calculator.calculateDCF(
                currentFCF,
                growth,
                discount,
                terminalGrowthRate
            );

            SensitivityResult result;

            result.growthRate = growth;
            result.discountRate = discount;
            result.enterpriseValue = dcf.enterpriseValue;

            results.push_back(result);
        }
    }

    return results;
}
