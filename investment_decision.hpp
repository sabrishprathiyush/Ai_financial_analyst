
#ifndef INVESTMENT_DECISION_HPP
#define INVESTMENT_DECISION_HPP

struct InvestmentResult
{
    double equityValue;
    double intrinsicValue;
    double upsidePercentage;
};

class InvestmentDecision
{
public:
    InvestmentResult analyze(
        double enterpriseValue,
        double cash,
        double totalDebt,
        double sharesOutstanding,
        double marketPrice
    );
};

#endif
