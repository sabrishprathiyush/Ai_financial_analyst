
#include "investment_decision.hpp"
#include <stdexcept>

InvestmentResult InvestmentDecision::analyze(
    double enterpriseValue,
    double cash,
    double totalDebt,
    double sharesOutstanding,
    double marketPrice)
{
    if (enterpriseValue < 0 || cash < 0 || totalDebt < 0)
    {
        throw std::invalid_argument(
            "Financial values cannot be negative");
    }

    if (sharesOutstanding <= 0)
    {
        throw std::invalid_argument(
            "Shares outstanding must be positive");
    }

    if (marketPrice <= 0)
    {
        throw std::invalid_argument(
            "Market price must be positive");
    }

    InvestmentResult result;

    result.equityValue =
        enterpriseValue + cash - totalDebt;
     if (result.equityValue <= 0)
    {
        throw std::invalid_argument(
            "Equity value must be positive");
    }
    result.intrinsicValue =
        result.equityValue / sharesOutstanding;

    result.upsidePercentage =
        ((result.intrinsicValue - marketPrice) / marketPrice) * 100;

    return result;
}
