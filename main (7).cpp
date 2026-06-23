#include <iostream>
#include <string>

struct MenuItem {
    int id;
    std::string name;
    double price;
};

struct OrderItem {
    MenuItem item;
    int quantity;
};

void displayMenu(const MenuItem menu[], int menuSize) {
    std::cout << "============= Welcome =============\n";
    std::cout << "------------ Today's Menu ------------\n";
    std::cout << "ID\tItem\t\tPrice\n";
    std::cout << "------------------------------------\n";
    for (int i = 0; i < menuSize; ++i) {
        std::cout << menu[i].id << "\t" << menu[i].name << "\t" << menu[i].price << "\n";
    }
    std::cout << "====================================\n";
}

void calculateAndDisplayBill(const OrderItem order[], int orderSize) {
    double subtotal = 0.0;
    double taxRate = 0.06;
    double discountRate = 0.10;

    std::cout << "\n\n=========== Your Invoice ===========\n";
    std::cout << "Item\t\tQty\tPrice\tSubtotal\n";
    std::cout << "--------------------------------------------------\n";

    for (int i = 0; i < orderSize; ++i) {
        double itemTotal = order[i].item.price * order[i].quantity;
        subtotal += itemTotal;
        std::cout << order[i].item.name << "\t"
                  << order[i].quantity << "\t"
                  << order[i].item.price << "\t"
                  << itemTotal << "\n";
    }
    
    std::cout << "--------------------------------------------------\n";

    double tax = subtotal * taxRate;
    double discount = subtotal * discountRate;
    double finalTotal = subtotal + tax - discount;

    std::cout << "Subtotal:\t\t" << subtotal << "\n";
    std::cout << "Service Tax (6%):\t" << tax << "\n";
    std::cout << "Discount (10%):\t-" << discount << "\n";
    std::cout << "==================================================\n";
    std::cout << "Final Total:\t\t" << finalTotal << "\n";
    std::cout << "=========== Thank You! ===========\n";
}

int main() {
    MenuItem menu[] = {
        {1, "Cheese Pizza  ", 35.50},
        {2, "Beef Burger   ", 22.00},
        {3, "Creamy Pasta  ", 28.80},
        {4, "Caesar Salad  ", 18.00},
        {5, "Coke          ", 5.00}
    };
    int menuSize = 5;

    OrderItem currentOrder[20];
    int orderCount = 0;
    int choice = -1;
    
    while (true) {
        displayMenu(menu, menuSize);
        std::cout << "\nEnter the ID of the item (Enter 0 to finish): ";
        std::cin >> choice;

        if (choice == 0) {
            break;
        }

        int quantity = 0;
        std::cout << "Please enter the quantity: ";
        std::cin >> quantity;

        for (int i = 0; i < menuSize; ++i) {
            if (menu[i].id == choice) {
                currentOrder[orderCount].item = menu[i];
                currentOrder[orderCount].quantity = quantity;
                orderCount++;
                std::cout << "Added to your order.\n\n";
                break;
            }
        }
    }

    if (orderCount == 0) {
        std::cout << "You did not order anything. Thank you!" << std::endl;
    } else {
        calculateAndDisplayBill(currentOrder, orderCount);
    }

    return 0;
}

