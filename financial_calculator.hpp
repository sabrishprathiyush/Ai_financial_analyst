#ifndef FINANCIAL_CALCULATOR_HPP
#define FINANCIAL_CALCULATOR_HPP

class FinancialCalculator
{
public:

    double calculateRevenueGrowth(double current, double previous);

    double calculateProfitMargin(double profit, double revenue);

    double calculateDebtToAssetRatio(double liabilities, double assets);
double calculateROA(
    double netProfit,
    double previousTotalAssets,
    double currentTotalAssets
);
};

#endif