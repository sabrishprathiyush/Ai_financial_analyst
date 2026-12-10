
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

#include "financial_calculator.hpp"
#include "json_parser.hpp"
#include "dcf_valuation.hpp"
#include "sensitivity_analysis.hpp"
#include "investment_decision.hpp"

using namespace std;

struct CompanyResult
{
    string name;
    string ticker;

    double growth;
    double margin;
    double debtRatio;
    double roa;

    DCFResult dcf;
};

int main()
{
    try
    {
        JSONParser parser;
        FinancialCalculator calculator;

        DCFValuation dcfCalculator;
        SensitivityAnalysis sensitivityAnalyzer;
        InvestmentDecision investmentAnalyzer;

        nlohmann::json data =
            parser.loadFile("data/companies.json");

        vector<CompanyResult> results;

        cout << fixed << setprecision(2);

        cout << "\n========== AI FINANCIAL ANALYST ==========\n";

        for (const auto& company : data["companies"])
        {
            auto financials = company;

            if (!company.contains("dcf"))
            {
                throw std::runtime_error("Missing required field: dcf");
            }
            auto dcfData = company["dcf"];

            CompanyResult result;
        // Check whether ticker exists
            if (!company.contains("ticker"))
            {
                throw std::runtime_error("Missing required field: ticker");
            }
            if (!company.contains("name"))
            {
                throw std::runtime_error("Missing required field: name");
            }

            result.name = company["name"];
            result.ticker = company["ticker"];

            // Financial ratio calculations
            result.growth = calculator.calculateRevenueGrowth(
                financials["current_revenue"],
                financials["previous_revenue"]);

            result.margin = calculator.calculateProfitMargin(
                financials["net_profit"],
                financials["total_revenue"]);

            result.debtRatio = calculator.calculateDebtToAssetRatio(
                financials["total_liabilities"],
                financials["total_assets"]);

           result.roa = calculator.calculateROA(
                company["net_profit"],
                company["previous_total_assets"],
                company["total_assets"]
            );
            // DCF valuation
            // JSON rates are decimals, so convert them to percentages.
            result.dcf = dcfCalculator.calculateDCF(
                dcfData["free_cash_flow"],
                dcfData["growth_rate"].get<double>() * 100.0,
                dcfData["discount_rate"].get<double>() * 100.0,
                dcfData["terminal_growth_rate"].get<double>() * 100.0);



                // Investment decision analysis

                    if (!company.contains("investment"))
            {
                throw std::runtime_error("Missing required field: investment");
            }

            auto investmentData = company["investment"];

            if (!investmentData.contains("cash") ||
                !investmentData.contains("total_debt") ||
                !investmentData.contains("shares_outstanding") ||
                !investmentData.contains("market_price"))
            {
                throw std::runtime_error("Missing required investment field");
            }


            InvestmentResult investmentResult = investmentAnalyzer.analyze(
                result.dcf.enterpriseValue,
                investmentData["cash"],
                investmentData["total_debt"],
                investmentData["shares_outstanding"],
                investmentData["market_price"]
            );

            results.push_back(result);

            // Individual company report
            cout << "\n------------------------------------------\n";
            cout << "Company: " << result.name << "\n";
            cout << "Ticker: " << result.ticker << "\n";

            cout << "\nFINANCIAL PERFORMANCE\n";
            cout << "Revenue Growth: " << result.growth << "%\n";
            cout << "Profit Margin: " << result.margin << "%\n";
            cout << "Liabilities-to-Assets Ratio: " << result.debtRatio << "%\n";
            cout << "Return on Assets: " << result.roa << "%\n";

            cout << "\nDCF VALUATION\n";
            cout << "Projected Free Cash Flow:\n";

            for (size_t i = 0; i < result.dcf.projectedFCF.size(); i++)
            {
                cout << "Year " << i + 1
                     << ": " << result.dcf.projectedFCF[i] << "\n";
            }

            cout << "\nPresent Values of Cash Flow:\n";

            for (size_t i = 0; i < result.dcf.presentValues.size(); i++)
            {
                cout << "Year " << i + 1
                     << ": " << result.dcf.presentValues[i] << "\n";
            }

            cout << "\nTerminal Value: "
                 << result.dcf.terminalValue << "\n";

            cout << "Present Value of Terminal Value: "
                 << result.dcf.presentTerminalValue << "\n";

            cout << "Estimated Enterprise Value: "
                 << result.dcf.enterpriseValue << "\n";




                 cout << "\n===== INVESTMENT ANALYSIS =====\n";

                cout << "Estimated Equity Value: "
                    << investmentResult.equityValue << "\n";

                cout << "Intrinsic Value Per Share: "
                    << investmentResult.intrinsicValue << "\n";

                cout << "Market Price Per Share: "
                    << investmentData["market_price"] << "\n";

                cout << "Upside / Downside: "
                    << investmentResult.upsidePercentage << "%\n";
                        
      // Sensitivity analysis
            auto sensitivityResults = sensitivityAnalyzer.analyze(
                dcfData["free_cash_flow"],
                dcfData["growth_rate"].get<double>() * 100.0,
                dcfData["discount_rate"].get<double>() * 100.0,
                dcfData["terminal_growth_rate"].get<double>() * 100.0
            );

            cout << "\n===== DCF SENSITIVITY ANALYSIS =====\n";

            cout << "Growth Rate / Discount Rate\n";

            for (const auto& scenario : sensitivityResults)
            {
                cout << "Growth: " << scenario.growthRate << "%"
                    << " | Discount: " << scenario.discountRate << "%"
                    << " | Enterprise Value: "
                    << scenario.enterpriseValue << "\n";
            }
        }

        // Company comparison
        if (results.size() >= 2)
        {
            cout << "\n========== COMPANY COMPARISON ==========\n";

            const auto& a = results[0];
            const auto& b = results[1];

            cout << "\nDCF Enterprise Value:\n";
            cout << a.name << ": " << a.dcf.enterpriseValue << "\n";
            cout << b.name << ": " << b.dcf.enterpriseValue << "\n";

            cout << "\nHigher estimated enterprise value: ";

            if (a.dcf.enterpriseValue > b.dcf.enterpriseValue)
                cout << a.name << "\n";
            else if (b.dcf.enterpriseValue > a.dcf.enterpriseValue)
                cout << b.name << "\n";
            else
                cout << "Both companies have equal estimated value\n";
        }
    }
    catch (const exception& e)
    {
        cerr << "\nError: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
