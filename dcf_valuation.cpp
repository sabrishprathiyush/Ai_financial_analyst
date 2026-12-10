
#include "dcf_valuation.hpp"

#include <cmath>
#include <stdexcept>

DCFResult DCFValuation::calculateDCF(
    double currentFCF,
    double growthRate,
    double discountRate,
    double terminalGrowthRate)
{
    // VALIDATION SECTION STARTS HERE

    if (!std::isfinite(currentFCF) ||
        !std::isfinite(growthRate) ||
        !std::isfinite(discountRate) ||
        !std::isfinite(terminalGrowthRate))
    {
        throw std::invalid_argument(
            "DCF inputs must be finite numbers");
    }

    if (currentFCF < 0)
    {
        throw std::invalid_argument(
            "Current FCF cannot be negative");
    }

    if (growthRate <= -100)
    {
        throw std::invalid_argument(
            "Growth rate must be greater than -100%");
    }

    if (discountRate <= 0)
    {
        throw std::invalid_argument(
            "Discount rate must be positive");
    }

    if (discountRate <= terminalGrowthRate)
    {
        throw std::invalid_argument(
            "Discount rate must be greater than terminal growth rate");
    }

    if (terminalGrowthRate < 0)
    {
        throw std::invalid_argument(
            "Terminal growth rate cannot be negative");
    }

    

   



    // Convert percentages into decimal rates
    double growth = growthRate / 100.0;
    double discount = discountRate / 100.0;
    double terminalGrowth = terminalGrowthRate / 100.0;

    DCFResult result;

    double projectedFCF = currentFCF;
    double totalPresentValue = 0.0;

    // Project and discount five years of free cash flow
    for (int year = 1; year <= 5; year++)
    {
        projectedFCF *= (1.0 + growth);

        double presentValue =
            projectedFCF / std::pow(1.0 + discount, year);

        result.projectedFCF.push_back(projectedFCF);
        result.presentValues.push_back(presentValue);

        totalPresentValue += presentValue;
    }

    // Calculate terminal value using year-five FCF
    double finalFCF = result.projectedFCF.back();

    result.terminalValue =
        (finalFCF * (1.0 + terminalGrowth)) /
        (discount - terminalGrowth);

    // Discount terminal value back to today
    result.presentTerminalValue =
        result.terminalValue / std::pow(1.0 + discount, 5);

    // Enterprise value = PV of forecast FCF + PV of terminal value
    result.enterpriseValue =
        totalPresentValue + result.presentTerminalValue;

    return result;
}
