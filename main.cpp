
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
using namespace std;

// Base Class
class Jewelry {
private:
    int id;
    string name;
    double price;
    int quantity;

protected:
    string type;

public:
    Jewelry(int i, string n, double p, int q, string t) {
        if (p <= 0 || q < 0)
            throw invalid_argument("Invalid price or quantity");

        id = i;
        name = n;
        price = p;
        quantity = q;
        type = t;
    }

    virtual ~Jewelry() {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    double getPrice() const {
        return price;
    }

    int getQuantity() const {
        return quantity;
    }

    void sellOne() {
        if (quantity > 0)
            quantity--;
    }

    virtual void display() const {
        cout << type << " | ID: " << id
             << " | Name: " << name
             << " | Price: " << price
             << " | Quantity: " << quantity << endl;
    }
};

// Inheritance
class GoldJewelry : public Jewelry {
public:
    GoldJewelry(int i, string n, double p, int q)
        : Jewelry(i, n, p, q, "Gold") {}

    void display() const override {
        Jewelry::display();
    }
};

// Inheritance
class SilverJewelry : public Jewelry {
public:
    SilverJewelry(int i, string n, double p, int q)
        : Jewelry(i, n, p, q, "Silver") {}

    void display() const override {
        Jewelry::display();
    }
};

// Customer Class
class Customer {
private:
    string name;

public:
    Customer(string n) {
        name = n;
    }

    string getName() const {
        return name;
    }
};

// Sorting Functions
bool goldPriceLess(const GoldJewelry& a, const GoldJewelry& b) {
    return a.getPrice() < b.getPrice();
}

bool silverPriceLess(const SilverJewelry& a, const SilverJewelry& b) {
    return a.getPrice() < b.getPrice();
}

// Shop Class
class JewelryShop {
private:
    vector<GoldJewelry> goldItems;
    vector<SilverJewelry> silverItems;

public:
    JewelryShop() {}

    ~JewelryShop() {}

    void addGold(GoldJewelry item) {
        goldItems.push_back(item);
    }

    void addSilver(SilverJewelry item) {
        silverItems.push_back(item);
    }

    // Polymorphism
    void showJewelry(const Jewelry& item) const {
        item.display();
    }

    void displayAll() const {
        for (const GoldJewelry& item : goldItems)
            showJewelry(item);

        for (const SilverJewelry& item : silverItems)
            showJewelry(item);
    }

    // Function Overloading: Search by ID
    void searchJewelry(int id) const {
        for (const GoldJewelry& item : goldItems) {
            if (item.getId() == id) {
                showJewelry(item);
                return;
            }
        }

        for (const SilverJewelry& item : silverItems) {
            if (item.getId() == id) {
                showJewelry(item);
                return;
            }
        }

        cout << "Jewelry not found.\n";
    }

    // Function Overloading: Search by Name
    void searchJewelry(string name) const {
        for (const GoldJewelry& item : goldItems) {
            if (item.getName() == name) {
                showJewelry(item);
                return;
            }
        }

        for (const SilverJewelry& item : silverItems) {
            if (item.getName() == name) {
                showJewelry(item);
                return;
            }
        }

        cout << "Jewelry not found.\n";
    }

    void sellJewelry(int id, const Customer& customer) {
        for (GoldJewelry& item : goldItems) {
            if (item.getId() == id) {
                if (item.getQuantity() == 0)
                    throw runtime_error("Item is out of stock");

                item.sellOne();
                cout << "Sale completed for "
                     << customer.getName() << ".\n";
                return;
            }
        }

        for (SilverJewelry& item : silverItems) {
            if (item.getId() == id) {
                if (item.getQuantity() == 0)
                    throw runtime_error("Item is out of stock");

                item.sellOne();
                cout << "Sale completed for "
                     << customer.getName() << ".\n";
                return;
            }
        }

        throw runtime_error("Jewelry ID not found");
    }

    void sortByPrice() {
        sort(goldItems.begin(), goldItems.end(), goldPriceLess);
        sort(silverItems.begin(), silverItems.end(), silverPriceLess);

        cout << "Items sorted by price.\n";
    }
};

// Main Function
int main() {
    JewelryShop shop;
    Customer customer("Guest");

    shop.addGold(GoldJewelry(1, "Ring", 150, 3));
    shop.addSilver(SilverJewelry(2, "Necklace", 70, 2));

    int choice;

    do {
        cout << "\n--- Jewelry Shop ---\n";
        cout << "1. Display items\n";
        cout << "2. Search by ID\n";
        cout << "3. Search by name\n";
        cout << "4. Sell item\n";
        cout << "5. Sort by price\n";
        cout << "0. Exit\n";
        cout << "Choose: ";

        cin >> choice;

        try {
            if (choice == 1) {
                shop.displayAll();
            }
            else if (choice == 2) {
                int id;
                cout << "Enter ID: ";
                cin >> id;
                shop.searchJewelry(id);
            }
            else if (choice == 3) {
                string name;
                cout << "Enter name: ";
                cin >> name;
                shop.searchJewelry(name);
            }
            else if (choice == 4) {
                int id;
                cout << "Enter ID to sell: ";
                cin >> id;
                shop.sellJewelry(id, customer);
            }
            else if (choice == 5) {
                shop.sortByPrice();
                shop.displayAll();
            }
            else if (choice == 0) {
                cout << "Goodbye!\n";
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}
