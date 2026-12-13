#include <iostream>
#include <string>

using namespace std;
const int SIZE = 10;
struct Customer {
    string name;
    string order;    
};

class Order{
    private:
    int front, rear, count;
    Customer queue[SIZE];
    public:
    Order() {
        front = 0; rear = -1; count = 0;
    }
    
    bool Is_Empty() { return count == 0; }
    bool Is_Full() { return count == SIZE; }

    void Add_an_Order(string name, string order) {
        if (Is_Full()) {
            cout << "ERROR : Cannot add new order." << endl;
            return;
        }
        rear = (rear + 1) % SIZE;
        queue[rear].name = name;
        queue[rear].order = order;
        count++;
    }
    void Serve_next_Order() {
        if (Is_Empty()) {
            cout << "ERROR : No order to serve." << endl;
            return;
        }
        cout << "Serving Order for Customer: " << queue[front].name
             << ", Order: " << queue[front].order << endl;
        front = (front + 1) % SIZE;
        count--;
    } 
    void Display_All_Orders() {
        if (Is_Empty()) {
            cout << "ERROR : No pending orders." << endl;
            return;
        }
        int X = 1;
        for (int i = 0; i < count; i++) {
            int index = (front + i) % SIZE;
            cout << X << ". Customer_Name: " << queue[index].name
                 << ", Order: " << queue[index].order << endl;
            X++;
        }
    }
};
void MainMenu() {
    Order orderQueue;
    while (true) {
        cout << "\n===========================================\n";
        cout << "         Cafe Order Management\n";
        cout << "===========================================\n";
        cout << "1. Add New Order \n";
        cout << "2. Serve Next Order \n";
        cout << "3. Display All Pending Orders \n";
        cout << "0. Exit \n";
        cout << "===========================================\n";
        int choice;
        string name, order;
        cout << "Enter Your Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "ERROR : Invalid input.\n";
            continue;
        }
        if (choice == 0) break;

        switch (choice) {
            case 1:
                cin.ignore(10000, '\n');
                cout << "Enter Customer Name: ";
                getline(cin, name);
                if (name.empty()) { cout << "ERROR : Input cannot be empty.\n"; continue; }
                cout << "Enter Order: ";
                getline(cin, order);
                if (order.empty()) { cout << "ERROR : Input cannot be empty.\n"; continue; }
                orderQueue.Add_an_Order(name, order);
                break;
            case 2:
                orderQueue.Serve_next_Order();
                break;
            case 3:
                orderQueue.Display_All_Orders();
                break;
            default:
                cout << "ERROR : Invalid choice.\n";
                break;
        }
    }
}


int main() {
    MainMenu();
    return 0;
}

