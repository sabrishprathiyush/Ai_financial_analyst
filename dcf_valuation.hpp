
#ifndef DCF_VALUATION_HPP
#define DCF_VALUATION_HPP

#include <vector>

struct DCFResult
{
    std::vector<double> projectedFCF;
    std::vector<double> presentValues;

    double terminalValue;
    double presentTerminalValue;
    double enterpriseValue;
};

class DCFValuation
{
public:
    DCFResult calculateDCF(
        double currentFCF,
        double growthRate,
        double discountRate,
        double terminalGrowthRate
    );
};

#endif
