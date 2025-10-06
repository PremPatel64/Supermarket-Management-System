#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

class Product {
private:
    int id;
    string name;
    double price;
    int stock;

public:
    Product() : id(0), name(""), price(0.0), stock(0) {}
    Product(int id, string name, double price, int stock)
        : id(id), name(name), price(price), stock(stock) {}

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    void updateStock(int quantity) {
        if (stock + quantity >= 0) {
            stock += quantity;
        } else {
            cout << "Error: Not enough stock to remove." << endl;
        }
    }

    void display() const {
        cout << left << setw(10) << id
             << setw(30) << name
             << setw(15) << fixed << setprecision(2) << price
             << setw(10) << stock << endl;
    }
};

class Inventory {
private:
    map<int, Product> products;
    int next_product_id = 101;

public:
    void addProduct(const Product& product) {
        products[product.getId()] = product;
    }

    Product& findProductById(int id) {
        if (products.find(id) == products.end()) {
            throw runtime_error("Product not found.");
        }
        return products.at(id);
    }

    void displayInventory() const {
        cout << "\n--- Supermarket Inventory ---\n";
        cout << "------------------------------------------------------------------\n";
        cout << left << setw(10) << "ID"
             << setw(30) << "Name"
             << setw(15) << "Price ($)"
             << setw(10) << "Stock" << endl;
        cout << "------------------------------------------------------------------\n";
        if (products.empty()) {
            cout << "Inventory is currently empty." << endl;
        } else {
            for (const auto& pair : products) {
                pair.second.display();
            }
        }
        cout << "------------------------------------------------------------------\n\n";
    }
};

class Billing {
private:
    Inventory& inventory;
    map<int, int> cart;

public:
    Billing(Inventory& inv) : inventory(inv) {}

    void addItemToCart(int productId, int quantity) {
        Product& product = inventory.findProductById(productId);
        if (product.getStock() < quantity) {
            throw runtime_error("Not enough stock available for " + product.getName());
        }
        cart[productId] += quantity;
        cout << "Added " << quantity << " x " << product.getName() << " to cart." << endl;
    }

    void generateBill() {
        if (cart.empty()) {
            cout << "Cart is empty. Nothing to bill." << endl;
            return;
        }

        double total = 0.0;
        cout << "\n\n--- Final Bill ---\n";
        cout << "-------------------------------------------------------------\n";
        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(10) << "Quantity"
             << setw(10) << "Price"
             << setw(10) << "Subtotal" << endl;
        cout << "-------------------------------------------------------------\n";

        for (const auto& pair : cart) {
            int productId = pair.first;
            int quantity = pair.second;
            Product& product = inventory.findProductById(productId);
            double subtotal = product.getPrice() * quantity;
            total += subtotal;

            cout << left << setw(10) << productId
                 << setw(20) << product.getName()
                 << setw(10) << quantity
                 << setw(10) << fixed << setprecision(2) << product.getPrice()
                 << setw(10) << subtotal << endl;

            product.updateStock(-quantity);
        }

        cout << "-------------------------------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "TOTAL: $" << total << endl;
        cout << "-------------------------------------------------------------\n\n";
        cart.clear();
    }
};

void showMenu() {
    cout << "===== Supermarket Management System =====\n";
    cout << "1. Display Inventory\n";
    cout << "2. Start Billing\n";
    cout << "3. Add New Product (Admin)\n";
    cout << "4. Exit\n";
    cout << "=========================================\n";
    cout << "Enter your choice: ";
}

void handleBilling(Inventory& inventory) {
    Billing billing(inventory);
    int productId, quantity;
    char addMore;

    do {
        try {
            cout << "Enter Product ID: ";
            cin >> productId;
            cout << "Enter Quantity: ";
            cin >> quantity;

            if (cin.fail() || quantity <= 0) {
                throw runtime_error("Invalid quantity. Please enter a positive number.");
            }

            billing.addItemToCart(productId, quantity);
        } catch (const runtime_error& e) {
            cerr << "Error: " << e.what() << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Add another item? (y/n): ";
        cin >> addMore;
    } while (addMore == 'y' || addMore == 'Y');

    billing.generateBill();
}

int main() {
    Inventory inventory;
    inventory.addProduct(Product(101, "Milk (1L)", 2.50, 50));
    inventory.addProduct(Product(102, "Bread", 1.75, 100));
    inventory.addProduct(Product(103, "Eggs (dozen)", 3.00, 40));
    inventory.addProduct(Product(104, "Apples (kg)", 4.50, 30));

    int choice;
    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                inventory.displayInventory();
                break;
            case 2:
                handleBilling(inventory);
                break;
            case 3:
                cout << "Admin features like adding products would be here.\n";
                break;
            case 4:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 4);

    return 0;
}
