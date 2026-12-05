#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include <stdexcept>
using namespace std;

class Donation {
public:
    string donor, fund;
    double amount;

    Donation(string d, string f, double a) : donor(d), fund(f), amount(a) {
        if (a <= 0) throw invalid_argument("Amount must be greater than zero.");
        if (d.empty() || d.find('|') != string::npos)
            throw invalid_argument("Invalid donor name.");
    }
};

class Fund {
    string name;
    double balance;
    static int receipts;

public:
    Fund(string n, double b = 0) : name(n), balance(b) {}
    Fund& operator+=(double amount) {
        if (amount <= 0) throw invalid_argument("Invalid donation amount.");
        balance += amount;
        return *this;
    }
    Fund operator+(const Fund& other) const {
        return Fund(name + " + " + other.name, balance + other.balance);
    }
    string getName() const { return name; }
    double getBalance() const { return balance; }
    static int getReceipts() { return receipts; }
    static void setReceipts(int n) { receipts = n; }
    void show() const {
        cout << left << setw(22) << name << "Rs. "
             << fixed << setprecision(2) << balance << '\n';
    }
};
int Fund::receipts = 0;

class NGO {
    Fund funds[4] = {
        Fund("Education Fund", 10000),
        Fund("Health Fund", 15000),
        Fund("Food Fund", 8000),
        Fund("Emergency Fund", 0)
    };
    const string dataFile = "donations.txt";

    int findFund(const string& name) const {
        for (int i = 0; i < 4; ++i)
            if (funds[i].getName() == name) return i;
        return -1;
    }

    void loadData() {
        ifstream file(dataFile);
        string line;
        int highest = 0;

        while (getline(file, line)) {
            stringstream ss(line);
            string id, fund, donor, amountText;
            if (!getline(ss, id, '|') || !getline(ss, fund, '|') ||
                !getline(ss, donor, '|') || !getline(ss, amountText)) continue;

            try {
                int index = findFund(fund + " Fund");
                int receipt = stoi(id);
                double amount = stod(amountText);
                if (index >= 0 && amount > 0) {
                    funds[index] += amount;
                    if (receipt > highest) highest = receipt;
                }
            } catch (...) {}
        }
        Fund::setReceipts(highest);
    }

    void donate(int index) {
        string donor;
        double amount;
        cout << "Donor name: ";
        getline(cin >> ws, donor);
        cout << "Amount (Rs.): ";
        if (!(cin >> amount)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter a valid number.\n";
            return;
        }

        try {
            Donation d(donor, funds[index].getName().substr(0,
                funds[index].getName().find(" Fund")), amount);
            ofstream file(dataFile, ios::app);
            if (!file) throw runtime_error("Cannot open donation file.");

            int receipt = Fund::getReceipts() + 1;
            file << receipt << '|' << d.fund << '|' << d.donor << '|'
                 << fixed << setprecision(2) << d.amount << '\n';
            if (!file) throw runtime_error("Could not save donation.");

            funds[index] += d.amount;
            Fund::setReceipts(receipt);

            cout << "\n--- DONATION RECEIPT ---\n"
                 << "Receipt: " << receipt << "\nDonor: " << d.donor
                 << "\nFund: " << d.fund << "\nAmount: Rs. "
                 << fixed << setprecision(2) << d.amount << "\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }

    void showFunds() const {
        cout << "\n--- FUND BALANCES ---\n";
        double total = 0;
        for (const Fund& f : funds) {
            f.show();
            total += f.getBalance();
        }
        cout << "Total: Rs. " << fixed << setprecision(2) << total << '\n';
        cout << "Receipts: " << Fund::getReceipts() << '\n';
    }

    void mergeFunds() const {
        int a, b;
        cout << "Select two different funds (1-4): ";
        if (!(cin >> a >> b) || a < 1 || a > 4 || b < 1 || b > 4 || a == b) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid selection.\n";
            return;
        }
        Fund merged = funds[a - 1] + funds[b - 1];
        cout << "Combined balance: ";
        merged.show();
    }

    void history() const {
        ifstream file(dataFile);
        string line;
        if (!file) {
            cout << "No donation history yet.\n";
            return;
        }
        cout << "\nReceipt | Fund | Donor | Amount\n";
        while (getline(file, line)) cout << line << '\n';
    }

    void report() const {
        double total = 0;
        for (const Fund& f : funds) total += f.getBalance();
        const string names[] = {"Education", "Healthcare", "Food Support", "Emergency Relief"};
        const double rates[] = {40, 30, 20, 10};

        ofstream file("allocation_report.txt");
        if (!file) {
            cout << "Could not create report.\n";
            return;
        }
        cout << "\n--- FUND ALLOCATION (Total Rs. " << fixed
             << setprecision(2) << total << ") ---\n";
        file << "NGO FUND ALLOCATION REPORT\n";
        for (int i = 0; i < 4; ++i) {
            double value = total * rates[i] / 100;
            cout << names[i] << ": " << rates[i] << "% = Rs. " << value << '\n';
            file << names[i] << ": " << rates[i] << "% = Rs. " << value << '\n';
        }
        cout << "Report saved to allocation_report.txt\n";
    }

public:
    NGO() { loadData(); }

    void run() {
        int choice;
        do {
            cout << "\n===== NGO DONATION MANAGEMENT =====\n"
                 << "1. Donate - Education\n2. Donate - Health\n"
                 << "3. Donate - Food\n4. Donate - Emergency\n"
                 << "5. Show fund balances\n6. Merge funds\n"
                 << "7. Donation history\n8. Allocation report\n"
                 << "9. Exit\nChoice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter a valid menu number.\n";
                continue;
            }

            if (choice >= 1 && choice <= 4) donate(choice - 1);
            else switch (choice) {
                case 5: showFunds(); break;
                case 6: mergeFunds(); break;
                case 7: history(); break;
                case 8: report(); break;
                case 9: cout << "Thank you!\n"; break;
                default: cout << "Choose from 1 to 9.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    try {
        NGO app;
        app.run();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
