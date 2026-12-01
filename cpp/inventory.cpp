// Inventory Management System (C++)
// A console program to add, view, search, update and delete stock items.
// Items are saved to inventory.csv so they are still there next time.
//
// Build:  g++ -std=c++11 -o inventory inventory.cpp
// Run:    ./inventory        (Windows: inventory.exe)

#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "inventory.csv";
const int LOW_STOCK_LIMIT = 5;

struct Item {
    int id;
    string name;
    int quantity;
    double price;
};

class Inventory {
public:
    void load();
    void save() const;

    void addItem();
    void listItems() const;
    void searchItems() const;
    void updateQuantity();
    void updatePrice();
    void deleteItem();
    void lowStockReport() const;
    void totalValue() const;

private:
    vector<Item> items;
    int nextId = 1;

    Item* findById(int id);
    static void printHeader();
    static void printRow(const Item& item);
};

// ---------- input helpers ----------

// Stop cleanly if the input ends (for example Ctrl+Z / Ctrl+D, or a piped file)
void exitIfInputEnded() {
    if (cin.eof()) {
        cout << "\nInput ended. Goodbye!\n";
        exit(0);
    }
}

int readInt(const string& prompt, int minValue) {
    while (true) {
        cout << prompt;
        int value;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        exitIfInputEnded();
        cout << "  Please enter a whole number of at least " << minValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readPrice(const string& prompt) {
    while (true) {
        cout << prompt;
        double value;
        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        exitIfInputEnded();
        cout << "  Please enter a price of 0 or more.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        exitIfInputEnded();
        if (!line.empty() && line.find(',') == string::npos) return line;
        cout << "  Please enter a name (commas are not allowed).\n";
    }
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return tolower(c); });
    return s;
}

// ---------- file storage ----------

void Inventory::load() {
    ifstream file(DATA_FILE);
    if (!file) return; // first run: no file yet

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream row(line);
        string id, name, qty, price;
        if (!getline(row, id, ',') || !getline(row, name, ',') || !getline(row, qty, ',') || !getline(row, price)) continue;
        Item item{stoi(id), name, stoi(qty), stod(price)};
        items.push_back(item);
        nextId = max(nextId, item.id + 1);
    }
}

void Inventory::save() const {
    ofstream file(DATA_FILE);
    for (const Item& item : items) {
        file << item.id << ',' << item.name << ',' << item.quantity << ',' << fixed << setprecision(2) << item.price << '\n';
    }
}

// ---------- display ----------

void Inventory::printHeader() {
    cout << left << setw(5) << "ID" << setw(24) << "Name" << right << setw(8) << "Qty" << setw(12) << "Price" << '\n';
    cout << string(49, '-') << '\n';
}

void Inventory::printRow(const Item& item) {
    cout << left << setw(5) << item.id << setw(24) << item.name.substr(0, 23) << right << setw(8) << item.quantity
         << setw(12) << fixed << setprecision(2) << item.price << '\n';
}

Item* Inventory::findById(int id) {
    for (Item& item : items)
        if (item.id == id) return &item;
    return nullptr;
}

// ---------- menu actions ----------

void Inventory::addItem() {
    Item item;
    item.id = nextId++;
    item.name = readLine("Item name: ");
    item.quantity = readInt("Quantity: ", 0);
    item.price = readPrice("Price per unit: ");
    items.push_back(item);
    save();
    cout << "Added \"" << item.name << "\" with ID " << item.id << ".\n";
}

void Inventory::listItems() const {
    if (items.empty()) {
        cout << "The inventory is empty.\n";
        return;
    }
    printHeader();
    for (const Item& item : items) printRow(item);
}

void Inventory::searchItems() const {
    string query = toLower(readLine("Search for: "));
    bool found = false;
    for (const Item& item : items) {
        if (toLower(item.name).find(query) != string::npos) {
            if (!found) printHeader();
            printRow(item);
            found = true;
        }
    }
    if (!found) cout << "No items match \"" << query << "\".\n";
}

void Inventory::updateQuantity() {
    Item* item = findById(readInt("Item ID: ", 1));
    if (!item) {
        cout << "No item with that ID.\n";
        return;
    }
    cout << "Current quantity of " << item->name << ": " << item->quantity << '\n';
    cout << "1) Stock in   2) Stock out\n";
    int choice = readInt("Choose: ", 1);
    int amount = readInt("How many? ", 1);
    if (choice == 1) {
        item->quantity += amount;
    } else if (choice == 2) {
        if (amount > item->quantity) {
            cout << "Only " << item->quantity << " in stock. Nothing changed.\n";
            return;
        }
        item->quantity -= amount;
    } else {
        cout << "Unknown option. Nothing changed.\n";
        return;
    }
    save();
    cout << "New quantity: " << item->quantity << '\n';
}

void Inventory::updatePrice() {
    Item* item = findById(readInt("Item ID: ", 1));
    if (!item) {
        cout << "No item with that ID.\n";
        return;
    }
    item->price = readPrice("New price for " + item->name + ": ");
    save();
    cout << "Price updated.\n";
}

void Inventory::deleteItem() {
    int id = readInt("Item ID to delete: ", 1);
    auto it = find_if(items.begin(), items.end(), [id](const Item& item) { return item.id == id; });
    if (it == items.end()) {
        cout << "No item with that ID.\n";
        return;
    }
    cout << "Deleted \"" << it->name << "\".\n";
    items.erase(it);
    save();
}

void Inventory::lowStockReport() const {
    bool found = false;
    for (const Item& item : items) {
        if (item.quantity <= LOW_STOCK_LIMIT) {
            if (!found) {
                cout << "Items with " << LOW_STOCK_LIMIT << " or fewer in stock:\n";
                printHeader();
            }
            printRow(item);
            found = true;
        }
    }
    if (!found) cout << "Every item has more than " << LOW_STOCK_LIMIT << " in stock.\n";
}

void Inventory::totalValue() const {
    double total = 0;
    int units = 0;
    for (const Item& item : items) {
        total += item.quantity * item.price;
        units += item.quantity;
    }
    cout << items.size() << " items, " << units << " units in stock.\n";
    cout << "Total stock value: " << fixed << setprecision(2) << total << '\n';
}

// ---------- main ----------

int main() {
    Inventory inventory;
    inventory.load();

    while (true) {
        cout << "\n===== Inventory Management System =====\n"
             << "1) Add item\n"
             << "2) View all items\n"
             << "3) Search by name\n"
             << "4) Stock in / stock out\n"
             << "5) Change price\n"
             << "6) Delete item\n"
             << "7) Low-stock report\n"
             << "8) Total stock value\n"
             << "0) Exit\n";
        int choice = readInt("Choose an option: ", 0);
        cout << '\n';

        switch (choice) {
            case 1: inventory.addItem(); break;
            case 2: inventory.listItems(); break;
            case 3: inventory.searchItems(); break;
            case 4: inventory.updateQuantity(); break;
            case 5: inventory.updatePrice(); break;
            case 6: inventory.deleteItem(); break;
            case 7: inventory.lowStockReport(); break;
            case 8: inventory.totalValue(); break;
            case 0:
                inventory.save();
                cout << "Saved. Goodbye!\n";
                return 0;
            default: cout << "Please choose a number from the menu.\n";
        }
    }
}
