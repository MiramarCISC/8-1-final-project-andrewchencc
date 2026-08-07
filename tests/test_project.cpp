#include "project.hpp"
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

bool nearlyEqual(
    double actual,
    double expected,
    double tolerance = 0.0001
) {
    return fabs(actual - expected) <= tolerance;
}

// =====================================
// Week 1: Program Basics
// =====================================

void testWeek1ProgramBasics() {
    InventoryItem item = {
        "A100",
        "Apples",
        10,
        1.50
    };

    double value = calculateItemValue(item);

    assert(nearlyEqual(value, 15.0));

    InventoryItem items[2] = {
        {"A100", "Apples", 10, 1.50},
        {"B200", "Bread", 5, 3.25}
    };

    double total =
        calculateTotalInventoryValue(items, 2);

    assert(nearlyEqual(total, 31.25));
}

// =====================================
// Week 2: Decisions and Loops
// =====================================

void testWeek2DecisionsAndLoops() {
    assert(isValidQuantity(0));
    assert(isValidQuantity(10));
    assert(!isValidQuantity(-1));

    assert(isValidPrice(0.0));
    assert(isValidPrice(5.25));
    assert(!isValidPrice(-2.0));

    assert(isValidMenuChoice(0));
    assert(isValidMenuChoice(6));
    assert(!isValidMenuChoice(7));
    assert(!isValidMenuChoice(-1));
}

// =====================================
// Week 3: Functions and Program Design
// =====================================

void testWeek3FunctionsAndProgramDesign() {
    InventoryItem item = {
        "X100",
        "Keyboard",
        4,
        25.0
    };

    double result = calculateItemValue(item);

    assert(nearlyEqual(result, 100.0));

    item.quantity = -1;

    assert(nearlyEqual(
        calculateItemValue(item),
        0.0
    ));
}

// =====================================
// Week 4: Arrays, Searching, Sorting
// =====================================

void testWeek4ArraysSearchingSorting() {
    InventoryItem items[3] = {
        {"A100", "Apples", 10, 1.50},
        {"B200", "Bread", 5, 3.25},
        {"C300", "Cereal", 8, 4.75}
    };

    assert(
        findItemBySku(items, 3, "B200") == 1
    );

    assert(
        findItemBySku(items, 3, "Z999") == -1
    );

    sortInventoryByValue(items, 3);

    assert(items[0].sku == "C300");
    assert(items[1].sku == "B200");
    assert(items[2].sku == "A100");
}

// =====================================
// Week 5: Strings and Structures
// =====================================

void testWeek5StringsAndStructures() {
    InventoryItem item;

    item.sku = "D400";
    item.name = "Donuts";
    item.quantity = 6;
    item.price = 2.50;

    assert(item.sku == "D400");
    assert(item.name == "Donuts");
    assert(item.quantity == 6);
    assert(nearlyEqual(item.price, 2.50));

    InventoryItem items[5];
    int count = 0;

    assert(
        addInventoryItem(
            items,
            count,
            5,
            item
        )
    );

    assert(count == 1);
    assert(items[0].name == "Donuts");
}

// =====================================
// Week 6: Pointers, Dynamic Memory,
// Linked Lists
// =====================================

void testWeek6PointersDynamicMemoryLinkedLists() {
    ActivityLog log;

    assert(log.isEmpty());

    log.addActivity("Added A100");
    log.addActivity("Searched B200");

    assert(!log.isEmpty());
    assert(log.countActivities() == 2);

    assert(
        log.containsActivity("Added A100")
    );

    assert(
        log.containsActivity("Searched B200")
    );

    assert(
        !log.containsActivity("Missing activity")
    );

    log.clear();

    assert(log.isEmpty());
    assert(log.countActivities() == 0);
}

// =====================================
// Week 7: File I/O and Integration
// =====================================

void testWeek7FileIOAndIntegration() {
    string filename =
        "tests/resources/test_inventory_input.txt";

    ofstream output(filename);

    output << "A100 Apples 10 1.50" << endl;
    output << "B200 Bread 5 3.25" << endl;
    output << "C300 Cereal 8 4.75" << endl;

    output.close();

    InventoryItem items[10];

    int count = loadInventoryFromFile(
        filename,
        items,
        10
    );

    assert(count == 3);

    assert(items[0].sku == "A100");
    assert(items[1].name == "Bread");
    assert(items[2].quantity == 8);

    assert(
        nearlyEqual(
            calculateTotalInventoryValue(
                items,
                count
            ),
            69.25
        )
    );
}

int main() {
    testWeek1ProgramBasics();
    testWeek2DecisionsAndLoops();
    testWeek3FunctionsAndProgramDesign();
    testWeek4ArraysSearchingSorting();
    testWeek5StringsAndStructures();
    testWeek6PointersDynamicMemoryLinkedLists();
    testWeek7FileIOAndIntegration();

    cout << "All Inventory Manager tests passed!"
         << endl;

    return 0;
}