# Stock Market Portfolio & Risk Analyzer (C++)

## Overview
A C++ application to manage a stock portfolio, import price data from CSV, compute profit/loss, moving averages, volatility, and provide simple buy/hold/sell recommendations.

Ideal for finance/stock-broking roles — highlights OOP, STL, file handling, algorithms, and basic quantitative analysis.

## Features
- Add / remove / view stocks in portfolio
- Import daily prices from CSV (`date,symbol,price`)
- Compute current market value and P&L
- 7-day moving average and volatility for trend/risk assessment
- Simple recommendation engine
- Interactive CLI menu

## Tech
- C++17
- STL: vector, unordered_map, sort
- File I/O: ifstream / ofstream
- OOP: classes & encapsulation

## Usage
Compile:

g++ -std=c++17 -O2 main.cpp -o portfolio


Run:

./portfolio prices.csv


Or run without args for interactive mode:

./portfolio


## CSV format

date,symbol,price
YYYY-MM-DD,TSLA,730.00


## Resume line
`Stock Market Portfolio & Risk Analyzer | C++ — Built a C++ application to manage stock portfolios, import CSV price data, compute P&L, moving averages and volatility; used OOP and STL containers; implemented a basic recommendation engine.`

## Author
Panathala Rohith