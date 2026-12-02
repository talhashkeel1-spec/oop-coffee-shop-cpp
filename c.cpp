#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

class MenuItem {
protected:
    string itemName;
    double basePrice;

public:
    MenuItem(string itemName, double basePrice)
        : itemName(move(itemName)), basePrice(basePrice) {}

    virtual ~MenuItem() = default;

    virtual double getPrice() const {
        return basePrice;
    }

    virtual string getSummary() const {
        return itemName + " - $" + formatMoney(getPrice());
    }

protected:
    static string formatMoney(double amount) {
        string text = to_string(amount);
        auto dot = text.find('.');
        if (dot != string::npos && dot + 3 <= text.size()) {
            return text.substr(0, dot + 3);
        }
        return text;
    }
};

class Drink : public MenuItem {
private:
    string size;
    vector<string> addOns;

    double sizeFactor() const {
        if (size == "small") return 1.0;
        if (size == "large") return 1.5;
        return 1.25;
    }

public:
    Drink(string itemName, double basePrice, string size = "medium", vector<string> addOns = {})
        : MenuItem(move(itemName), basePrice), size(move(size)), addOns(move(addOns)) {}

    double getPrice() const override {
        return basePrice * sizeFactor() + addOns.size() * 0.75;
    }

    string getSummary() const override {
        string summary = size + " " + itemName;
        if (!addOns.empty()) {
            summary += " with ";
            for (size_t i = 0; i < addOns.size(); ++i) {
                if (i > 0) summary += ", ";
                summary += addOns[i];
            }
        }
        return summary + " - $" + formatMoney(getPrice());
    }
};

class CustomerOrder {
private:
    string customerName;
    vector<unique_ptr<MenuItem>> items;

public:
    explicit CustomerOrder(string customerName) : customerName(move(customerName)) {}

    void addItem(unique_ptr<MenuItem> item) {
        items.push_back(move(item));
    }

    double calculateTotal() const {
        double total = 0.0;
        for (const auto& item : items) {
            total += item->getPrice();
        }
        return total;
    }

    void showReceipt() const {
        cout << "Receipt for " << customerName << "\n";
        cout << "------------------------\n";
        for (const auto& item : items) {
            cout << item->getSummary() << "\n";
        }
        cout << "------------------------\n";
        cout << "Total: $" << fixed << setprecision(2) << calculateTotal() << "\n";
    }
};

int main() {
    CustomerOrder order("Bilal");
    order.addItem(make_unique<Drink>("Caramel Latte", 4.00, "large", vector<string>{"oat milk", "extra shot"}));
    order.addItem(make_unique<MenuItem>("Blueberry Muffin", 3.25));
    order.showReceipt();
    return 0;
}
