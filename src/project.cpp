#include "project.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

// =====================================
// ActivityLog linked list
// =====================================

ActivityLog::ActivityLog() {
    head = nullptr;
}

ActivityLog::~ActivityLog() {
    clear();
}

void ActivityLog::addActivity(string message) {
    ActivityNode* newNode = new ActivityNode;

    newNode->message = message;
    newNode->next = head;

    head = newNode;
}

int ActivityLog::countActivities() const {
    int count = 0;

    const ActivityNode* current = head;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}

bool ActivityLog::containsActivity(string message) const {
    const ActivityNode* current = head;

    while (current != nullptr) {
        if (current->message == message) {
            return true;
        }

        current = current->next;
    }

    return false;
}

void ActivityLog::printActivities() const {
    if (head == nullptr) {
        cout << "No activity recorded." << endl;
        return;
    }

    cout << endl;
    cout << "Activity History" << endl;

    const ActivityNode* current = head;

    while (current != nullptr) {
        cout << "- " << current->message << endl;
        current = current->next;
    }
}

void ActivityLog::clear() {
    ActivityNode* current = head;

    while (current != nullptr) {
        ActivityNode* nextNode = current->next;

        delete current;

        current = nextNode;
    }

    head = nullptr;
}

bool ActivityLog::isEmpty() const {
    return head == nullptr;
}

// =====================================
// Validation
// =====================================

bool isValidQuantity(int quantity) {
    return quantity >= 0;
}

bool isValidPrice(double price) {
    return price >= 0.0;
}

bool isValidMenuChoice(int choice) {
    return choice >= 0 && choice <= 6;
}

// =====================================
// Inventory calculations
// =====================================

double calculateItemValue(const InventoryItem& item) {
    if (!isValidQuantity(item.quantity) ||
        !isValidPrice(item.price)) {
        return 0.0;
    }

    return item.quantity * item.price;
}

double calculateTotalInventoryValue(
    const InventoryItem items[],
    int count
) {
    if (items == nullptr || count <= 0) {
        return 0.0;
    }

    double total = 0.0;

    for (int i = 0; i < count; i++) {
        total += calculateItemValue(items[i]);
    }

    return total;
}

// =====================================
// Searching
// =====================================

int findItemBySku(
    const InventoryItem items[],
    int count,
    string sku
) {
    if (items == nullptr || count <= 0) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        if (items[i].sku == sku) {
            return i;
        }
    }

    return -1;
}

int findHighestValueItemIndex(
    const InventoryItem items[],
    int count
) {
    if (items == nullptr || count <= 0) {
        return -1;
    }

    int highestIndex = 0;

    for (int i = 1; i < count; i++) {
        if (calculateItemValue(items[i]) >
            calculateItemValue(items[highestIndex])) {
            highestIndex = i;
        }
    }

    return highestIndex;
}

// =====================================
// Adding items
// =====================================

bool addInventoryItem(
    InventoryItem items[],
    int& count,
    int maxItems,
    InventoryItem item
) {
    if (items == nullptr ||
        count < 0 ||
        count >= maxItems) {
        return false;
    }

    if (item.sku.empty() ||
        item.name.empty() ||
        !isValidQuantity(item.quantity) ||
        !isValidPrice(item.price)) {
        return false;
    }

    if (findItemBySku(items, count, item.sku) != -1) {
        return false;
    }

    items[count] = item;
    count++;

    return true;
}

// =====================================
// Sorting
// =====================================

void sortInventoryByValue(
    InventoryItem items[],
    int count
) {
    if (items == nullptr || count <= 1) {
        return;
    }

    for (int start = 0; start < count - 1; start++) {
        int highestIndex = start;

        for (int i = start + 1; i < count; i++) {
            if (calculateItemValue(items[i]) >
                calculateItemValue(items[highestIndex])) {
                highestIndex = i;
            }
        }

        InventoryItem temp = items[start];
        items[start] = items[highestIndex];
        items[highestIndex] = temp;
    }
}

// =====================================
// File input
// =====================================

int loadInventoryFromFile(
    string filename,
    InventoryItem items[],
    int maxItems
) {
    if (items == nullptr || maxItems <= 0) {
        return 0;
    }

    ifstream input(filename);

    if (!input.is_open()) {
        return 0;
    }

    int count = 0;
    InventoryItem item;

    while (count < maxItems &&
           input >> item.sku
                 >> item.name
                 >> item.quantity
                 >> item.price) {

        if (isValidQuantity(item.quantity) &&
            isValidPrice(item.price)) {
            items[count] = item;
            count++;
        }
    }

    input.close();

    return count;
}

// =====================================
// Output functions
// =====================================

void printInventory(
    const InventoryItem items[],
    int count
) {
    if (items == nullptr || count <= 0) {
        cout << "No inventory items." << endl;
        return;
    }

    cout << endl;
    cout << left
         << setw(10) << "SKU"
         << setw(15) << "Name"
         << right
         << setw(10) << "Quantity"
         << setw(12) << "Price"
         << setw(12) << "Value"
         << endl;

    cout << fixed << setprecision(2);

    for (int i = 0; i < count; i++) {
        cout << left
             << setw(10) << items[i].sku
             << setw(15) << items[i].name
             << right
             << setw(10) << items[i].quantity
             << setw(12) << items[i].price
             << setw(12) << calculateItemValue(items[i])
             << endl;
    }
}

void printInventorySummary(
    const InventoryItem items[],
    int count
) {
    cout << fixed << setprecision(2);

    cout << endl;
    cout << "Inventory Summary" << endl;
    cout << "Number of items: " << count << endl;

    cout << "Total inventory value: $"
         << calculateTotalInventoryValue(items, count)
         << endl;

    int highestIndex =
        findHighestValueItemIndex(items, count);

    if (highestIndex != -1) {
        cout << "Highest value item: "
             << items[highestIndex].sku
             << " "
             << items[highestIndex].name
             << " ($"
             << calculateItemValue(items[highestIndex])
             << ")"
             << endl;
    }
}

// =====================================
// Menu
// =====================================

void printMenu() {
    cout << endl;
    cout << "Inventory Manager" << endl;
    cout << "1. Display inventory" << endl;
    cout << "2. Search by SKU" << endl;
    cout << "3. Add inventory item" << endl;
    cout << "4. Sort inventory by value" << endl;
    cout << "5. Show activity history" << endl;
    cout << "6. Show inventory summary" << endl;
    cout << "0. Exit" << endl;
    cout << "Choice: ";
}