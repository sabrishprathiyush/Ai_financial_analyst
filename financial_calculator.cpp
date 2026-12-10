
#include "financial_calculator.hpp"
#include <stdexcept>

double FinancialCalculator::calculateRevenueGrowth(
    double current, double previous)
{
    if (current <= 0)
        throw std::invalid_argument("Current revenue must be positive");

    if (previous <= 0)
        throw std::invalid_argument("Previous revenue must be positive");

    return ((current - previous) / previous) * 100;
}

double FinancialCalculator::calculateProfitMargin(
    double profit, double revenue)
{
    if (profit < 0)
        throw std::invalid_argument("Profit cannot be negative");

    if (revenue <= 0)
        throw std::invalid_argument("Revenue must be positive");

    return (profit / revenue) * 100;
}

double FinancialCalculator::calculateDebtToAssetRatio(
    double liabilities, double assets)
{
    if (liabilities < 0)
        throw std::invalid_argument("Liabilities cannot be negative");

    if (assets <= 0)
        throw std::invalid_argument("Assets must be positive");

    return (liabilities / assets) * 100;
}

double FinancialCalculator::calculateROA(
    double netProfit,
    double previousTotalAssets,
    double currentTotalAssets)
{
    if (previousTotalAssets <= 0)
        throw std::invalid_argument("Previous total assets must be positive");

    if (currentTotalAssets <= 0)
        throw std::invalid_argument("Current total assets must be positive");

    double averageAssets =
        (previousTotalAssets + currentTotalAssets) / 2.0;

    return (netProfit / averageAssets) * 100;
}
