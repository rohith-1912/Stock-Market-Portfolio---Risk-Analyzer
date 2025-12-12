// main.cpp
// Stock Market Portfolio & Risk Analyzer
// Features: OOP modelling of Stock, portfolio management (add/remove/view),
// CSV price import, P&L computation, 7-day moving average, volatility (variance/stddev),
// basic recommendation engine.
// Compile: g++ -std=c++17 -O2 main.cpp -o portfolio

#include <bits/stdc++.h>
using namespace std;

struct PricePoint {
    string date;
    double price;
};

class Stock {
public:
    string symbol;
    string name;
    double buy_price;
    int quantity;
    vector<PricePoint> history; // sorted by date ascending

    Stock() = default;
    Stock(const string& sym, const string& nm, double bp, int qty)
        : symbol(sym), name(nm), buy_price(bp), quantity(qty) {}

    double current_price() const {
        if (history.empty()) return buy_price;
        return history.back().price;
    }

    double market_value() const {
        return current_price() * quantity;
    }

    double profit_loss() const {
        return (current_price() - buy_price) * quantity;
    }

    // compute n-day moving average for last n days (or as many as available)
    double moving_average(size_t n = 7) const {
        if (history.empty()) return current_price();
        size_t cnt = min(n, history.size());
        double sum = 0.0;
        for (size_t i = history.size() - cnt; i < history.size(); ++i) sum += history[i].price;
        return sum / cnt;
    }

    // compute sample standard deviation of last n days
    double volatility(size_t n = 7) const {
        if (history.size() <= 1) return 0.0;
        size_t cnt = min(n, history.size());
        double mean = 0.0;
        for (size_t i = history.size() - cnt; i < history.size(); ++i) mean += history[i].price;
        mean /= cnt;
        double var = 0.0;
        for (size_t i = history.size() - cnt; i < history.size(); ++i) {
            double d = history[i].price - mean;
            var += d * d;
        }
        var /= (cnt); // population variance; alternative: (cnt-1) for sample
        return sqrt(var);
    }

    string risk_label() const {
        double vol = volatility();
        if (vol > 5.0) return "High";
        if (vol > 1.5) return "Medium";
        return "Low";
    }

    string trend_label(size_t n = 7) const {
        double ma = moving_average(n);
        double cur = current_price();
        if (cur > ma * 1.02) return "Uptrend";
        if (cur < ma * 0.98) return "Downtrend";
        return "Sideways";
    }

    void append_price(const string& date, double price) {
        // assuming input CSV may not be sorted; ensure ascending order by date later
        history.push_back({date, price});
    }

    // Ensure history sorted by date (lexicographic assuming YYYY-MM-DD)
    void sort_history() {
        sort(history.begin(), history.end(), [](const PricePoint &a, const PricePoint &b){
            return a.date < b.date;
        });
    }
};

class Portfolio {
private:
    unordered_map<string, Stock> stocks; // symbol -> stock
public:
    Portfolio() = default;

    bool add_stock(const string& symbol, const string& name, double buy_price, int qty) {
        string s = symbol;
        if (qty <= 0 || buy_price <= 0) return false;
        if (stocks.find(s) != stocks.end()) {
            // if exists, increase quantity and update average buy price (weighted)
            Stock &st = stocks[s];
            double total_cost = st.buy_price * st.quantity + buy_price * qty;
            st.quantity += qty;
            st.buy_price = total_cost / st.quantity;
            if (!name.empty()) st.name = name;
        } else {
            stocks[s] = Stock(symbol, name, buy_price, qty);
        }
        return true;
    }

    bool remove_stock(const string& symbol) {
        return stocks.erase(symbol) > 0;
    }

    bool update_prices_from_csv(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            cerr << "Error: cannot open file " << filename << "\n";
            return false;
        }
        // Expect CSV format: date,symbol,price
        string line;
        // skip header if present (detect non-numeric in price column)
        // We'll parse all lines robustly
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string date, symbol, price_str;
            if (!getline(ss, date, ',')) continue;
            if (!getline(ss, symbol, ',')) continue;
            if (!getline(ss, price_str, ',')) continue;
            // trim
            auto trim = [](string &s){ 
                while(!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
                while(!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
            };
            trim(date); trim(symbol); trim(price_str);
            // skip header rows if present
            if (symbol == "symbol" || price_str == "price" || date == "date") continue;
            double price;
            try {
                price = stod(price_str);
            } catch (...) {
                continue;
            }
            // If the symbol exists in portfolio, append price; else create a placeholder stock with 0 qty
            if (stocks.find(symbol) == stocks.end()) {
                // create placeholder with buy_price = price, qty = 0
                stocks[symbol] = Stock(symbol, "", price, 0);
            }
            stocks[symbol].append_price(date, price);
        }
        fin.close();
        // sort each history
        for (auto &p : stocks) p.second.sort_history();
        return true;
    }

    void print_summary() const {
        cout << fixed << setprecision(2);
        double total_value = 0.0, total_cost = 0.0;
        cout << "Portfolio Summary:\n";
        cout << left << setw(8) << "Symbol" << setw(18) << "Name" 
             << setw(10) << "Qty" << setw(12) << "BuyPrice" << setw(12) << "CurPrice"
             << setw(12) << "MktValue" << setw(12) << "P&L" << setw(10) << "Risk" << setw(10) << "Trend\n";
        cout << string(110, '-') << "\n";
        for (const auto &p : stocks) {
            const Stock &s = p.second;
            double cur = s.current_price();
            double mkt = s.market_value();
            double pl = s.profit_loss();
            cout << left << setw(8) << s.symbol << setw(18) << s.name 
                 << setw(10) << s.quantity << setw(12) << s.buy_price << setw(12) << cur
                 << setw(12) << mkt << setw(12) << pl << setw(10) << s.risk_label() << setw(10) << s.trend_label() << "\n";
            total_value += mkt;
            total_cost += s.buy_price * s.quantity;
        }
        cout << string(110, '-') << "\n";
        cout << "Total Market Value: " << total_value << "    Total Cost Basis: " << total_cost 
             << "    Total P&L: " << (total_value - total_cost) << "\n";
    }

    // recommendation per stock
    void print_recommendations() const {
        cout << "\nRecommendations:\n";
        for (const auto &p : stocks) {
            const Stock &s = p.second;
            double ma = s.moving_average();
            double cur = s.current_price();
            string rec;
            if (s.quantity == 0) {
                rec = "Watchlist - no holdings";
            } else {
                if (cur > ma * 1.03 && s.risk_label() != "High") rec = "Consider Hold / Buy more";
                else if (cur < ma * 0.97 && s.risk_label() == "High") rec = "Consider Sell (High risk & downtrend)";
                else if (cur < s.buy_price) rec = "Consider Hold or Buy Dip (below buy price)";
                else rec = "Hold";
            }
            cout << s.symbol << ": " << rec << " (Cur=" << cur << ", MA=" << ma << ", Vol=" << s.volatility() << ")\n";
        }
    }

    // simple interactive menu
    void interactive_menu() {
        while (true) {
            cout << "\nMenu:\n1) Add Stock\n2) Remove Stock\n3) Import Prices from CSV\n4) Show Summary\n5) Show Recommendations\n6) Exit\nChoose option: ";
            int opt; if (!(cin >> opt)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
            if (opt == 1) {
                string sym, name; double bp; int qty;
                cout << "Symbol: "; cin >> sym;
                cout << "Name (no spaces, or use _): "; cin >> name;
                cout << "Buy Price: "; cin >> bp;
                cout << "Quantity: "; cin >> qty;
                if (add_stock(sym, name, bp, qty)) cout << "Added/updated " << sym << "\n";
                else cout << "Invalid input\n";
            } else if (opt == 2) {
                string sym; cout << "Symbol to remove: "; cin >> sym;
                if (remove_stock(sym)) cout << "Removed " << sym << "\n";
                else cout << "Not found\n";
            } else if (opt == 3) {
                string file; cout << "CSV filename (e.g., prices.csv): "; cin >> file;
                if (update_prices_from_csv(file)) cout << "Prices imported\n"; else cout << "Import failed\n";
            } else if (opt == 4) {
                print_summary();
            } else if (opt == 5) {
                print_recommendations();
            } else if (opt == 6) {
                cout << "Exiting...\n"; break;
            } else {
                cout << "Invalid option\n";
            }
        }
    }
};

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Portfolio pf;

    // Example: Preload some stocks (demo)
    pf.add_stock("AAPL", "Apple", 150.0, 10);
    pf.add_stock("TSLA", "Tesla", 650.0, 5);
    pf.add_stock("INFY", "Infosys", 1000.0, 8); // example local symbol

    cout << "Stock Portfolio & Risk Analyzer\n";
    cout << "You can use the interactive menu to manage portfolio and import prices.\n";
    cout << "If you have a prices.csv file, import it using menu option 3.\n";

    // If CSV provided as commandline, import it immediately
    if (argc >= 2) {
        string fname = argv[1];
        if (pf.update_prices_from_csv(fname)) {
            cout << "Imported prices from " << fname << "\n";
            pf.print_summary();
            pf.print_recommendations();
            return 0;
        } else {
            cerr << "Failed to import " << fname << "\n";
        }
    }

    // otherwise, go to interactive menu
    pf.interactive_menu();

    return 0;
}
