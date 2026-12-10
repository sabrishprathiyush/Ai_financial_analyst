# AI Financial Analyst – C++ Financial Analysis & Valuation Tool

A modular C++17 financial analysis application that evaluates company financial performance, estimates intrinsic value using Discounted Cash Flow (DCF), performs sensitivity analysis, and compares estimated intrinsic value with market price.

The project uses structured JSON input and includes automated unit testing with GoogleTest.

## Features

- **Financial Ratio Analysis**
  - Revenue Growth
  - Profit Margin
  - Debt-to-Asset Ratio
  - Return on Assets (ROA)

- **DCF Valuation**
  - Five-year Free Cash Flow projections
  - Present Value calculations
  - Terminal Value estimation
  - Enterprise Value calculation

- **Sensitivity Analysis**
  - Nine valuation scenarios
  - Varying revenue growth and discount rate assumptions
  - Base-case comparison

- **Investment Analysis**
  - Equity Value calculation
  - Intrinsic Value per Share
  - Upside / Downside percentage compared with market price

- **Input Validation**
  - Rejects invalid financial inputs
  - Handles missing JSON fields and file errors
  - Uses exceptions for error handling

- **Automated Testing**
  - 24 GoogleTest unit tests
  - Tests calculations and invalid input scenarios

## Technologies Used

- C++17
- Object-Oriented Programming
- CMake
- GoogleTest
- nlohmann/json
- Linux / Ubuntu (WSL)

## Project Structure

```text
AI-Financial-Analyst/
│
├── data/
│   └── companies.json
│
├── tests/
│   ├── test_financial_calculator.cpp
│   ├── test_dcf_valuation.cpp
│   ├── test_sensitivity_analysis.cpp
│   └── test_investment_decision.cpp
│
├── main.cpp
├── financial_calculator.cpp
├── financial_calculator.hpp
├── json_parser.cpp
├── json_parser.hpp
├── dcf_valuation.cpp
├── dcf_valuation.hpp
├── sensitivity_analysis.cpp
├── sensitivity_analysis.hpp
├── investment_decision.cpp
├── investment_decision.hpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```

## How to Build and Run

### Prerequisites

- C++ compiler supporting C++17
- CMake
- GoogleTest
- nlohmann/json library

On Ubuntu:

```bash
sudo apt update
sudo apt install g++ cmake libgtest-dev nlohmann-json3-dev
```

### Build

```bash
cmake -S . -B build
cmake --build build
```

### Run

```bash
./build/financial_analyst
```

### Run Automated Tests

```bash
ctest --test-dir build --output-on-failure
```

## Sample Analysis

The application analyses Infosys and TCS using financial data entered in the JSON input file.

Illustrative results from the current dataset:

| Metric | Infosys | TCS |
|---|---:|---:|
| Revenue Growth | 6.06% | 5.99% |
| Profit Margin | 16.41% | 19.11% |
| Debt-to-Asset Ratio | 35.39% | 40.00% |
| Return on Assets | 18.66% | 31.89% |
| Intrinsic Value / Share | ₹1,580.91 | ₹2,299.36 |
| Market Price | ₹1,570.65 | ₹3,606.15 |
| Upside / Downside | +0.65% | -36.24% |

*These results depend on the financial inputs and valuation assumptions in the JSON file. They are not investment recommendations.*

## Financial Data and Assumptions

The sample dataset uses FY2024–25 consolidated company financial information.

- Historical market prices are based on March 28, 2025.
- DCF growth, discount and terminal growth rates are illustrative assumptions, not company-reported figures.
- Free Cash Flow is calculated using the cash flow and capital expenditure definitions documented in the project.
- Cash and debt inputs use the categories specified in the dataset.

Actual valuation results can differ depending on financial definitions, assumptions and market conditions.

## Learning Outcomes

Through this project, I practised:

- Modular C++ application development
- Object-oriented design
- Financial calculations and DCF valuation
- JSON parsing and data validation
- Exception handling
- CMake-based project configuration
- Unit testing using GoogleTest
- Debugging and compiler warning analysis

## Disclaimer

This application is an educational financial analysis project. Its outputs are estimates based on user-provided financial data and assumptions. They should not be treated as financial advice or relied upon as the sole basis for investment decisions.

## Author

Developed as a C++ financial technology project to explore the intersection of software engineering, financial analysis and valuation.
