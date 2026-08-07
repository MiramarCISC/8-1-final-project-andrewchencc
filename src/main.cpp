#include "project.hpp"
#include <iostream>
#include <string>

using namespace std;

int main() {
    InventoryItem items[MAX_INVENTORY_ITEMS];

    int count = loadInventoryFromFile(
        "data/inventory.txt",
        items,
        MAX_INVENTORY_ITEMS
    );

    ActivityLog activityLog;

    activityLog.addActivity(
        "Loaded inventory from data/inventory.txt"
    );

    int choice = -1;

    cout << "CISC 192 Final Project" << endl;
    cout << "Inventory Manager" << endl;
    cout << "Loaded " << count << " item(s)." << endl;

    do {
        printMenu();
        cin >> choice;

        while (!isValidMenuChoice(choice)) {
            cout << "Invalid choice. Enter 0-6: ";
            cin >> choice;
        }

        switch (choice) {
            case 1: {
                printInventory(items, count);

                activityLog.addActivity(
                    "Displayed inventory"
                );

                break;
            }

            case 2: {
                string sku;

                cout << "Enter SKU: ";
                cin >> sku;

                int index =
                    findItemBySku(items, count, sku);

                if (index == -1) {
                    cout << "Item not found." << endl;
                } else {
                    cout << "Item found:" << endl;
                    cout << "SKU: "
                         << items[index].sku
                         << endl;

                    cout << "Name: "
                         << items[index].name
                         << endl;

                    cout << "Quantity: "
                         << items[index].quantity
                         << endl;

                    cout << "Price: "
                         << items[index].price
                         << endl;

                    cout << "Total value: "
                         << calculateItemValue(items[index])
                         << endl;
                }

                activityLog.addActivity(
                    "Searched for SKU " + sku
                );

                break;
            }

            case 3: {
                InventoryItem newItem;

                cout << "Enter SKU: ";
                cin >> newItem.sku;

                cout << "Enter item name: ";
                cin >> newItem.name;

                cout << "Enter quantity: ";
                cin >> newItem.quantity;

                while (!isValidQuantity(newItem.quantity)) {
                    cout << "Invalid quantity. Enter 0 or greater: ";
                    cin >> newItem.quantity;
                }

                cout << "Enter price: ";
                cin >> newItem.price;

                while (!isValidPrice(newItem.price)) {
                    cout << "Invalid price. Enter 0 or greater: ";
                    cin >> newItem.price;
                }

                if (addInventoryItem(
                        items,
                        count,
                        MAX_INVENTORY_ITEMS,
                        newItem
                    )) {

                    cout << "Item added." << endl;

                    activityLog.addActivity(
                        "Added item " + newItem.sku
                    );

                } else {
                    cout << "Unable to add item. "
                         << "The SKU may already exist."
                         << endl;
                }

                break;
            }

            case 4: {
                sortInventoryByValue(items, count);

                cout << "Inventory sorted from highest "
                     << "value to lowest value."
                     << endl;

                activityLog.addActivity(
                    "Sorted inventory by value"
                );

                break;
            }

            case 5: {
                activityLog.printActivities();
                break;
            }

            case 6: {
                printInventorySummary(items, count);

                activityLog.addActivity(
                    "Displayed inventory summary"
                );

                break;
            }

            case 0: {
                cout << "Goodbye!" << endl;
                break;
            }

            default: {
                cout << "Unexpected choice." << endl;
                break;
            }
        }

    } while (choice != 0);

    return 0;
}