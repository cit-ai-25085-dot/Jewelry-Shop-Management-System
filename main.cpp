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

    virtual ~Jewelry() {
    }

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
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Price: " << price << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Type: " << type << endl;
    }
};

// Gold Jewelry Class
class GoldJewelry : public Jewelry {
public:
    GoldJewelry(int i, string n, double p, int q)
        : Jewelry(i, n, p, q, "Gold") {
    }

    void display() const override {
        cout << "\n--- Gold Jewelry ---" << endl;
        Jewelry::display();
    }
};

// Silver Jewelry Class
class SilverJewelry : public Jewelry {
public:
    SilverJewelry(int i, string n, double p, int q)
        : Jewelry(i, n, p, q, "Silver") {
    }

    void display() const override {
        cout << "\n--- Silver Jewelry ---" << endl;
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
bool compareGoldPrice(const GoldJewelry& a, const GoldJewelry& b) {
    return a.getPrice() < b.getPrice();
}

bool compareSilverPrice(const SilverJewelry& a, const SilverJewelry& b) {
    return a.getPrice() < b.getPrice();
}

// Jewelry Shop Class
class JewelryShop {
private:
    vector<GoldJewelry> goldItems;
    vector<SilverJewelry> silverItems;

    vector<string> soldItems;
    vector<double> soldPrices;

public:
    JewelryShop() {
    }

    ~JewelryShop() {
    }

    void addGold(GoldJewelry item) {
        goldItems.push_back(item);
    }

    void addSilver(SilverJewelry item) {
        silverItems.push_back(item);
    }

    void showJewelry(const Jewelry& item) {
        item.display();
    }

    void displayAll() {
        cout << "\n===== Gold Jewelry =====" << endl;

        for (int i = 0; i < goldItems.size(); i++) {
            showJewelry(goldItems[i]);
        }

        cout << "\n===== Silver Jewelry =====" << endl;

        for (int i = 0; i < silverItems.size(); i++) {
            showJewelry(silverItems[i]);
        }
    }

    // Search by ID
    void searchJewelry(int id) {
        for (int i = 0; i < goldItems.size(); i++) {
            if (goldItems[i].getId() == id) {
                showJewelry(goldItems[i]);
                return;
            }
        }

        for (int i = 0; i < silverItems.size(); i++) {
            if (silverItems[i].getId() == id) {
                showJewelry(silverItems[i]);
                return;
            }
        }

        cout << "Jewelry not found!" << endl;
    }

    // Search by Name
    void searchJewelry(string name) {
        for (int i = 0; i < goldItems.size(); i++) {
            if (goldItems[i].getName() == name) {
                showJewelry(goldItems[i]);
                return;
            }
        }

        for (int i = 0; i < silverItems.size(); i++) {
            if (silverItems[i].getName() == name) {
                showJewelry(silverItems[i]);
                return;
            }
        }

        cout << "Jewelry not found!" << endl;
    }

    // Sell Jewelry
    void sellJewelry(int id, const Customer& customer) {
        for (int i = 0; i < goldItems.size(); i++) {
            if (goldItems[i].getId() == id) {
                if (goldItems[i].getQuantity() == 0)
                    throw runtime_error("Item is out of stock!");

                goldItems[i].sellOne();

                soldItems.push_back(goldItems[i].getName());
                soldPrices.push_back(goldItems[i].getPrice());

                cout << "Sale completed for " << customer.getName() << endl;
                cout << "Remaining quantity: "
                     << goldItems[i].getQuantity() << endl;
                return;
            }
        }

        for (int i = 0; i < silverItems.size(); i++) {
            if (silverItems[i].getId() == id) {
                if (silverItems[i].getQuantity() == 0)
                    throw runtime_error("Item is out of stock!");

                silverItems[i].sellOne();

                soldItems.push_back(silverItems[i].getName());
                soldPrices.push_back(silverItems[i].getPrice());

                cout << "Sale completed for " << customer.getName() << endl;
                cout << "Remaining quantity: "
                     << silverItems[i].getQuantity() << endl;
                return;
            }
        }

        throw runtime_error("Jewelry ID not found!");
    }

    // Show Receipt
    void showReceipt() {
        double total = 0;

        cout << "\n===== Purchase Receipt =====" << endl;

        for (int i = 0; i < soldItems.size(); i++) {
            cout << soldItems[i] << " : "
                 << soldPrices[i] << endl;

            total += soldPrices[i];
        }

        cout << "Total Price: " << total << endl;
        cout << "Thank You for Shopping!" << endl;

        soldItems.clear();
        soldPrices.clear();
    }

    // Sort Jewelry by Price
    void sortByPrice() {
        sort(goldItems.begin(), goldItems.end(), compareGoldPrice);
        sort(silverItems.begin(), silverItems.end(), compareSilverPrice);

        cout << "Items sorted by price within each type." << endl;
    }
};

// Main Function
int main() {
    JewelryShop shop;
    Customer customer("Guest");

    shop.addGold(GoldJewelry(1, "Gold Ring", 150, 3));
    shop.addGold(GoldJewelry(2, "Gold Bracelet", 200, 2));

    shop.addSilver(SilverJewelry(3, "Silver Necklace", 70, 4));
    shop.addSilver(SilverJewelry(4, "Silver Earrings", 50, 5));

    int choice;

    do {
        cout << "\n===== Jewelry Shop Management System =====" << endl;
        cout << "1. Display All Jewelry" << endl;
        cout << "2. Search Jewelry by ID" << endl;
        cout << "3. Search Jewelry by Name" << endl;
        cout << "4. Sell Jewelry" << endl;
        cout << "5. Sort Jewelry by Price" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                shop.displayAll();
            }
            else if (choice == 2) {
                int id;
                cout << "Enter Jewelry ID: ";
                cin >> id;

                shop.searchJewelry(id);
            }
            else if (choice == 3) {
                string name;
                cout << "Enter Jewelry Name: ";
                cin >> name;

                shop.searchJewelry(name);
            }
            else if (choice == 4) {
                char again;

                do {
                    int id;

                    cout << "Enter Jewelry ID to sell: ";
                    cin >> id;

                    shop.sellJewelry(id, customer);

                    cout << "Add another item? (y/n): ";
                    cin >> again;

                } while (again == 'y' || again == 'Y');

                shop.showReceipt();
            }
            else if (choice == 5) {
                shop.sortByPrice();
            }
            else if (choice == 0) {
                cout << "Goodbye!" << endl;
            }
            else {
                cout << "Invalid choice!" << endl;
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}
