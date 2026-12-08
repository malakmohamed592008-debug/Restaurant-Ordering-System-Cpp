#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Constant values
const double DISCOUNT_LIMIT = 500;
const double HIGH_DISCOUNT_LIMIT = 1000;
const double DISCOUNT_RATE = 0.10;
const double HIGH_DISCOUNT_RATE = 0.15;
const string HISTORY_FILE = "orders_history.txt";

// Function to display the menu
void showMenu()
{
    cout << "\n==================== RESTAURANT MENU ====================\n";

    cout << "1.  Burger             - 150 LE\n";
    cout << "2.  Pizza              - 200 LE\n";
    cout << "3.  Sandwich           - 80 LE\n";
    cout << "4.  French Fries       - 50 LE\n";
    cout << "5.  Juice              - 40 LE\n";
    cout << "6.  Grilled Chicken    - 220 LE\n";
    cout << "7.  Fried Chicken      - 190 LE\n";
    cout << "8.  Beef Steak         - 320 LE\n";
    cout << "9.  Pasta Alfredo      - 160 LE\n";
    cout << "10. Pasta Bolognese    - 155 LE\n";
    cout << "11. Chicken Shawarma   - 95 LE\n";
    cout << "12. Beef Shawarma      - 105 LE\n";
    cout << "13. Chicken Nuggets    - 110 LE\n";
    cout << "14. Mozzarella Sticks  - 85 LE\n";
    cout << "15. Onion Rings        - 65 LE\n";
    cout << "16. Caesar Salad       - 90 LE\n";
    cout << "17. Cola / Soda        - 30 LE\n";
    cout << "18. Iced Coffee        - 75 LE\n";
    cout << "19. Chocolate Cake     - 85 LE\n";
    cout << "20. Ice Cream          - 55 LE\n";
    cout << "0.  Exit\n";

    cout << "=========================================================\n";
}

// Function to get item price
double getPrice(int choice)
{
    switch (choice)
    {
    case 1: return 150;
    case 2: return 200;
    case 3: return 80;
    case 4: return 50;
    case 5: return 40;
    case 6: return 220;
    case 7: return 190;
    case 8: return 320;
    case 9: return 160;
    case 10: return 155;
    case 11: return 95;
    case 12: return 105;
    case 13: return 110;
    case 14: return 85;
    case 15: return 65;
    case 16: return 90;
    case 17: return 30;
    case 18: return 75;
    case 19: return 85;
    case 20: return 55;

    default:
        return 0;
    }
}

// Function to save order to file
void saveOrderToFile(const string &customerName,
                     double total, double discount,
                     double finalTotal)
{
    ofstream outFile(HISTORY_FILE, ios::app);

    if (outFile.is_open())
    {
        outFile << "Customer: " << customerName
                << " | Total: " << total << " LE"
                << " | Discount: " << discount << " LE"
                << " | Final Total: " << finalTotal << " LE\n";

        outFile.close();
    }
    else
    {
        cout << "Warning: Could not save order history.\n";
    }
}

// Function to display previous orders
void showOrderHistory()
{
    ifstream inFile(HISTORY_FILE);
    string line;

    cout << "\n===== PREVIOUS ORDERS =====\n";

    if (inFile.is_open())
    {
        bool hasData = false;

        while (getline(inFile, line))
        {
            cout << line << "\n";
            hasData = true;
        }

        if (!hasData)
        {
            cout << "No previous orders found.\n";
        }

        inFile.close();
    }
    else
    {
        cout << "No history file yet.\n";
    }

    cout << "===========================\n";
}

// Function to calculate and display bill
void showBill(const string &customerName, double total)
{
    double discount = 0;
    double discountRate = 0;
    double finalTotal;

    // Nested If for discount calculation
    if (total >= DISCOUNT_LIMIT)
    {
        if (total >= HIGH_DISCOUNT_LIMIT)
        {
            discountRate = HIGH_DISCOUNT_RATE;
        }
        else
        {
            discountRate = DISCOUNT_RATE;
        }
    }
    else
    {
        discountRate = 0;
    }

    discount = total * discountRate;
    finalTotal = total - discount;

    cout << "\n===== YOUR BILL =====\n";
    cout << "Customer Name: " << customerName << "\n";
    cout << "Total: " << total << " LE\n";
    cout << "Discount: " << discount << " LE\n";
    cout << "Final Total: " << finalTotal << " LE\n";

    for (int i = 0; i < 25; i++)
    {
        cout << "=";
    }

    cout << "\nThank you for visiting our restaurant!\n";

    saveOrderToFile(customerName, total, discount, finalTotal);
}

// Main function
int main()
{
    string customerName;
    char viewHistory;

    int choice;
    int quantity;

    double price;
    double itemTotal;
    double total = 0;

    char answer = 'y';

    cout << "Welcome to our Restaurant!\n";

    cout << "Do you want to view previous orders? (y/n): ";
    cin >> viewHistory;
    cin.ignore();

    if (viewHistory == 'y' || viewHistory == 'Y')
    {
        showOrderHistory();
    }

    cout << "\nEnter customer name: ";
    getline(cin, customerName);

    do
    {
        showMenu();

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 0)
        {
            break;
        }

        price = getPrice(choice);

        if (price == 0)
        {
            cout << "Invalid choice! Try again.\n";
        }
        else
        {
            cout << "Enter quantity (1-10): ";
            cin >> quantity;

            while (quantity < 1 || quantity > 10)
            {
                cout << "Invalid quantity! Enter again: ";
                cin >> quantity;
            }

            // For loop to calculate item total
            itemTotal = 0;

            for (int i = 1; i <= quantity; i++)
            {
                itemTotal = itemTotal + price;
            }

            total = total + itemTotal;

            cout << "Item total: " << itemTotal << " LE\n";

            cout << "Do you want to order another item? (y/n): ";
            cin >> answer;
        }

    } while (answer == 'y' || answer == 'Y');

    showBill(customerName, total);

    return 0;
}
