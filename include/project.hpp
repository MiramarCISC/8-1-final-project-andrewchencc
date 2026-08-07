#ifndef PROJECT_HPP
#define PROJECT_HPP

#include <string>

const int MAX_INVENTORY_ITEMS = 100;

struct InventoryItem {
    std::string sku;
    std::string name;
    int quantity;
    double price;
};

struct ActivityNode {
    std::string message;
    ActivityNode* next;
};

class ActivityLog {
private:
    ActivityNode* head;

public:
    ActivityLog();
    ActivityLog(const ActivityLog& other) = delete;
    ActivityLog& operator=(const ActivityLog& other) = delete;
    ~ActivityLog();

    void addActivity(std::string message);
    int countActivities() const;
    bool containsActivity(std::string message) const;
    void printActivities() const;
    void clear();
    bool isEmpty() const;
};

bool isValidQuantity(int quantity);
bool isValidPrice(double price);
bool isValidMenuChoice(int choice);

double calculateItemValue(const InventoryItem& item);
double calculateTotalInventoryValue(const InventoryItem items[], int count);

int findItemBySku(
    const InventoryItem items[],
    int count,
    std::string sku
);

int findHighestValueItemIndex(
    const InventoryItem items[],
    int count
);

bool addInventoryItem(
    InventoryItem items[],
    int& count,
    int maxItems,
    InventoryItem item
);

void sortInventoryByValue(
    InventoryItem items[],
    int count
);

int loadInventoryFromFile(
    std::string filename,
    InventoryItem items[],
    int maxItems
);

void printInventory(
    const InventoryItem items[],
    int count
);

void printInventorySummary(
    const InventoryItem items[],
    int count
);

void printMenu();

#endif