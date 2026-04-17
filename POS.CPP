#include <iostream>
#include <map>
#include <queue>
#include <vector>
#include <sstream>

using namespace std;

// ================= OOP =================
class Order {
public:
    int id;
    string customer;
    int total;
    string status;
    bool paid;

    Order(int i, string c, int t) {
        id = i;
        customer = c;
        total = t;
        status = "Pending";
        paid = false;
    }

    virtual void show() {
        cout << "Order ID: " << id << endl;
        cout << "Customer: " << customer << endl;
        cout << "Total: Rs " << total << endl;
        cout << "Status: " << status << endl;
        cout << "Payment: " << (paid ? "Paid" : "Unpaid") << endl;
    }
};

// Polymorphism
class PremiumOrder : public Order {
public:
    PremiumOrder(int i, string c, int t) : Order(i,c,t) {}

    void show() {
        cout << "[PRIORITY ORDER]" << endl;
        cout << "Order ID: " << id << endl;
        cout << "Customer: " << customer << endl;
        cout << "Total: Rs " << total << endl;
        cout << "Status: " << status << endl;
        cout << "Payment: " << (paid ? "Paid" : "Unpaid") << endl;
    }
};

// ================= LOGIN =================
bool login() {
    string user, pass;

    cout << "===== LOGIN =====\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if(user == "admin" && pass == "1234") {
        cout << "Login Successful!\n\n";
        return true;
    } else {
        cout << "Invalid Login!\n";
        return false;
    }
}

// ================= MAIN =================
int main() {

    if(!login()) return 0;

    map<int,string> itemName;
    itemName[1] = "Coffee";
    itemName[2] = "Tea";
    itemName[3] = "Burger";
    itemName[4] = "Pizza";

    map<int,int> price;
    price[1] = 50;
    price[2] = 30;
    price[3] = 120;
    price[4] = 200;

    queue<Order*> orderQueue;
    vector<Order*> allOrders;

    int orderCounter = 100;
    int totalSales = 0;

    char cont = 'y';

    // ===== ORDER ENTRY =====
    while(cont == 'y' || cont == 'Y') {

        string customer;
        cout << "\nEnter Customer Name: ";
        cin >> customer;

        int choice, qty;
        int total = 0;
        string bill = "";

        do {
            cout << "\n1.Coffee(50)\n2.Tea(30)\n3.Burger(120)\n4.Pizza(200)\n0.Exit\n";
            cout << "Choice: ";
            cin >> choice;

            if(choice>=1 && choice<=4) {
                cout << "Quantity: ";
                cin >> qty;

                int cost = price[choice] * qty;
                total += cost;

                stringstream ss;
                ss << itemName[choice] << " x" << qty << " = Rs " << cost << "\n";
                bill += ss.str();
            }

        } while(choice != 0);

        // Prevent empty order
        if(total == 0) {
            cout << "No items selected. Order cancelled.\n";
            continue;
        }

        cout << "\n------ BILL ------\n";
        cout << "Order ID: " << orderCounter << endl;
        cout << "Customer: " << customer << endl;
        cout << bill;
        cout << "TOTAL = Rs " << total << endl;

        Order* order;

        if(total > 300)
            order = new PremiumOrder(orderCounter, customer, total);
        else
            order = new Order(orderCounter, customer, total);

        orderQueue.push(order);
        allOrders.push_back(order);

        totalSales += total;
        orderCounter++;

        cout << "\nOrder added!\n";
        cout << "\nAdd another order? (y/n): ";
        cin >> cont;
    }

    // ===== MENU =====
    int option;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Search Order\n";
        cout << "2. Process Orders\n";
        cout << "3. View Total Sales\n";
        cout << "4. Pay Order\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> option;

        switch(option) {

            case 1: {
                int id;
                cout << "Enter Order ID: ";
                cin >> id;

                bool found = false;

                for(int i=0;i<allOrders.size();i++) {
                    if(allOrders[i]->id == id) {
                        cout << "\nOrder Found:\n";
                        allOrders[i]->show();
                        found = true;
                    }
                }

                if(!found)
                    cout << "Order not found!\n";

                break;
            }

            case 2: {
                cout << "\n=== PROCESSING ORDERS ===\n";

                while(!orderQueue.empty()) {
                    Order* current = orderQueue.front();

                    current->status = "Preparing";
                    current->show();

                    cout << "------------------\n";

                    current->status = "Completed";
                    current->show();

                    cout << "==================\n";

                    orderQueue.pop();
                }

                break;
            }

            case 3:
                cout << "\nTotal Cafe Sales = Rs " << totalSales << endl;
                break;

            case 4: {
                int id;
                cout << "Enter Order ID to pay: ";
                cin >> id;

                bool found = false;

                for(int i=0;i<allOrders.size();i++) {
                    if(allOrders[i]->id == id) {

                        if(allOrders[i]->paid)
                            cout << "Already Paid!\n";
                        else {
                            allOrders[i]->paid = true;
                            cout << "Payment Successful!\n";
                        }

                        found = true;
                    }
                }

                if(!found)
                    cout << "Order not found!\n";

                break;
            }

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while(option != 5);

    return 0;
}
