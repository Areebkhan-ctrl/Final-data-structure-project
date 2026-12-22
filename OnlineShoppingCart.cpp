// Online Shopping Cart - Data Structures Lab
// Compile with C++98 or newer.
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stack>
using namespace std;

struct Product {
    int id;
    string name;
    int price;  // Whole Pakistani rupees
};

// A hash table lets us look up products by ID.
class Store {
private:
    // ID 0 marks an empty slot. All product IDs are positive.
    static const int SIZE = 11;
    Product products[SIZE];

    void insert(int id, string name, int price) {
        int slot = id % SIZE;
        // If two IDs share a slot, try the next one (linear probing).
        for (int i = 0; i < SIZE; i++) {
            if (products[slot].id == 0) {
                products[slot].id = id;
                products[slot].name = name;
                products[slot].price = price;
                return;
            }
            slot = (slot + 1) % SIZE;
        }
    }

public:
    Store() {
        for (int i = 0; i < SIZE; i++)
            products[i].id = 0;

        insert(101, "Mouse", 800);
        insert(102, "Keyboard", 1500);
        insert(103, "Headphones", 2500);
        insert(104, "USB Drive", 1200);
        insert(105, "Laptop Bag", 3000);
    }

    const Product* search(int id) const {
        if (id <= 0)
            return NULL;
        int slot = id % SIZE;
        for (int i = 0; i < SIZE; i++) {
            if (products[slot].id == 0)
                return NULL;
            if (products[slot].id == id)
                return &products[slot];
            slot = (slot + 1) % SIZE;
        }
        return NULL;
    }

    void display() const {
        cout << "\nID    Product           Price (Rs.)\n";
        for (int i = 0; i < SIZE; i++) {
            const Product& p = products[i];
            if (p.id == 0)
                continue;
            cout << left << setw(6) << p.id << setw(18) << p.name
                 << p.price << '\n';
        }
    }
};

class ShoppingCart {
private:
    // Each node stores one product and links to the next node.
    struct Node {
        Product product;
        int quantity;
        Node* next;
    };

    // Undo only needs the product and its previous quantity.
    struct Change {
        Product product;
        int oldQuantity;
    };

    Node* head;
    stack<Change> history;

    Node* findItem(int id) {
        Node* current = head;
        while (current != NULL) {
            if (current->product.id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

    // Setting a quantity to zero removes the node.
    // This helper does not record history, so undo can use it too.
    void setQuantity(const Product& p, int quantity) {
        Node* current = head;
        Node* previous = NULL;

        while (current != NULL && current->product.id != p.id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            if (quantity > 0) {
                Node* item = new Node;
                item->product = p;
                item->quantity = quantity;
                item->next = head;
                head = item;
            }
        } else if (quantity > 0) {
            current->quantity = quantity;
        } else {
            if (previous == NULL)
                head = current->next;
            else
                previous->next = current->next;
            delete current;
        }
    }

    void clear() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        while (!history.empty())
            history.pop();
    }


    // The cart owns its nodes and should not share them with a copy.
    ShoppingCart(const ShoppingCart&);
    ShoppingCart& operator=(const ShoppingCart&);

public:
    ShoppingCart() : head(NULL) {}

    ~ShoppingCart() {
        clear();
    }

    void add(const Product& p, int quantity) {
        Node* item = findItem(p.id);
        int oldQuantity = 0;
        if (item != NULL)
            oldQuantity = item->quantity;

        if (quantity < 1 || quantity > 99 - oldQuantity) {
            cout << "You can have 1 to 99 units per product.\n";
            return;
        }

        Change change = {p, oldQuantity};
        history.push(change);
        setQuantity(p, oldQuantity + quantity);
        cout << p.name << " added. Quantity in cart = "
             << oldQuantity + quantity << '\n';
    }

    void update(int id, int quantity) {
        Node* item = findItem(id);
        if (item == NULL) {
            cout << "Product is not in your cart.\n";
            return;
        }
        if (quantity < 0 || quantity > 99) {
            cout << "Enter a quantity from 0 to 99.\n";
            return;
        }
        if (quantity == item->quantity) {
            cout << "Quantity unchanged.\n";
            return;
        }

        Change change = {item->product, item->quantity};
        history.push(change);
        setQuantity(item->product, quantity);
        if (quantity == 0)
            cout << "Product removed.\n";
        else
            cout << "Quantity updated.\n";
    }

    void undo() {
        if (history.empty()) {
            cout << "Nothing to undo.\n";
            return;
        }
        Change last = history.top();
        history.pop();
        setQuantity(last.product, last.oldQuantity);
        cout << "Undo complete. " << last.product.name
             << " quantity = " << last.oldQuantity << '\n';
    }

    void display() const {
        if (head == NULL) {
            cout << "Your cart is empty.\n";
            return;
        }

        int total = 0;
        cout << "\nID    Product           Price    Qty    Subtotal\n";
        for (Node* item = head; item != NULL; item = item->next) {
            const Product& p = item->product;
            int subtotal = p.price * item->quantity;
            total += subtotal;
            cout << left << setw(6) << p.id << setw(18) << p.name
                 << setw(9) << p.price << setw(7) << item->quantity
                 << subtotal << '\n';
        }
        cout << "Total = Rs. " << total << '\n';
    }

    void checkout() {
        if (head == NULL) {
            cout << "Your cart is empty.\n";
            return;
        }
        cout << "\n====== RECEIPT ======\n";
        display();
        cout << "Order placed. Thank you!\n";
        clear();
    }
};

// Reject letters, decimals and extra characters without crashing.
int readNumber(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line))
            return -1;
        stringstream input(line);
        int number;
        char extra;
        if ((input >> number) && !(input >> extra))
            return number;
        cout << "Please enter a whole number.\n";
    }
}

int main() {
    Store store;
    ShoppingCart cart;

    while (cin) {
        cout << "\n===== ONLINE SHOPPING CART =====\n"
             << "1. Show products\n"
             << "2. Search by product ID\n"
             << "3. Add to cart\n"
             << "4. View cart\n"
             << "5. Update quantity\n"
             << "6. Remove product\n"
             << "7. Undo last change\n"
             << "8. Checkout\n"
             << "0. Exit\n";

        int choice = readNumber("Choose an option: ");
        if (!cin || choice == 0)
            break;

        switch (choice) {
            case 1:
                store.display();
                break;
            case 2:
            case 3: {
                int id = readNumber("Product ID: ");
                const Product* p = store.search(id);
                if (p == NULL) {
                    cout << "Product not found.\n";
                } else if (choice == 2) {
                    cout << p->name << " - Rs. " << p->price << '\n';
                } else {
                    int quantity = readNumber("Quantity to add: ");
                    cart.add(*p, quantity);
                }
                break;
            }
            case 4:
                cart.display();
                break;
            case 5: {
                int id = readNumber("Product ID: ");
                int quantity = readNumber("New quantity (0 to remove): ");
                cart.update(id, quantity);
                break;
            }
            case 6:
                cart.update(readNumber("Product ID to remove: "), 0);
                break;
            case 7:
                cart.undo();
                break;
            case 8:
                cart.checkout();
                break;
            default:
                cout << "Choose an option from 0 to 8.\n";
        }
    }
    cout << "Goodbye!\n";
    return 0;
}
