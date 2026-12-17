#ifndef ATM_H
#define ATM_H
#include <array>
#include <string>
#include <vector>
#include <limits>

struct Transaction {
    std::string description;
    long long change;
    long long balance;
};

struct Account {
    std::string name;
    std::string password;
    long long balance;
    std::vector<Transaction> history;
};

// Educational simulation: money is represented as whole currency units.
class ATM {
    std::array<Account, 3> users{{
        {"malik", "1234", 10000, {}},
        {"ahmed", "4321", 5000, {}},
        {"ali", "1000", 8000, {}}
    }};
    int cnt = -1;
    void record(Account& user, const std::string& text, long long change) {
        user.history.push_back({text, change, user.balance});
    }
public:
    bool login(const std::string& name, const std::string& pin) {
        logout();
        for (int i = 0; i < static_cast<int>(users.size()); ++i) {
            if (users[i].name == name && users[i].password == pin) {
                cnt = i;
                return true;
            }
        }
        return false;
    }
    void logout() { cnt = -1; }
    const Account* current() const { return cnt < 0 ? nullptr : &users[cnt]; }
    std::vector<std::string> recipients() const {
        std::vector<std::string> names;
        if (cnt >= 0)
            for (int i = 0; i < static_cast<int>(users.size()); ++i)
                if (i != cnt) names.push_back(users[i].name);
        return names;
    }
    bool withdraw(long long amount) {
        if (cnt < 0 || amount <= 0 || amount > users[cnt].balance) return false;
        auto& user = users[cnt];
        user.balance -= amount;
        record(user, "Cash withdrawal", -amount);
        return true;
    }
    bool deposit(long long amount) {
        if (cnt < 0 || amount <= 0 ||
            amount > std::numeric_limits<long long>::max() - users[cnt].balance) return false;
        auto& user = users[cnt];
        user.balance += amount;
        record(user, "Cash deposit", amount);
        return true;
    }
    bool transfer(const std::string& receiver, long long amount) {
        if (cnt < 0 || amount <= 0 || amount > users[cnt].balance) return false;
        for (int i = 0; i < static_cast<int>(users.size()); ++i) {
            if (i == cnt || users[i].name != receiver) continue;
            auto& sender = users[cnt];
            auto& recipient = users[i];
            if (amount > std::numeric_limits<long long>::max() - recipient.balance) return false;
            sender.balance -= amount;
            recipient.balance += amount;
            record(sender, "Transfer to " + recipient.name, -amount);
            record(recipient, "Transfer from " + sender.name, amount);
            return true;
        }
        return false;
    }
    bool changePassword(const std::string& oldPin, const std::string& newPin) {
        if (cnt < 0 || users[cnt].password != oldPin || newPin.size() != 4) return false;
        for (char c : newPin) if (c < '0' || c > '9') return false;
        users[cnt].password = newPin;
        return true;
    }
};
#endif
