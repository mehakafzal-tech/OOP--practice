#include <iostream>
#include <string>
using namespace std;

// Maximum number of invoices
const int MAX_INVOICES = 100;

// ==================== Invoice Class ====================
class Invoice {
protected:
    string invoiceID;
    string customerName;
    string invoiceDate;
    double amount;
    string dueDate;

public:
    Invoice() {
        invoiceID = "";
        customerName = "";
        invoiceDate = "";
        amount = 0;
        dueDate = "";
    }

    void inputInvoice() {
        cout << "Enter Invoice ID: ";
        cin >> invoiceID;
        cout << "Enter Customer Name: ";
        cin.ignore();
        getline(cin, customerName);
        cout << "Enter Invoice Date (dd-mm-yyyy): ";
        cin >> invoiceDate;
        cout << "Enter Amount: ";
        cin >> amount;
        cout << "Enter Due Date (dd-mm-yyyy): ";
        cin >> dueDate;
    }

    void displayInvoice() {
        cout << "Invoice ID: " << invoiceID << endl;
        cout << "Customer Name: " << customerName << endl;
        cout << "Invoice Date: " << invoiceDate << endl;
        cout << "Amount: " << amount << endl;
        cout << "Due Date: " << dueDate << endl;
    }

    string getInvoiceID() {
        return invoiceID;
    }

    string getCustomerName() {
        return customerName;
    }

    double getAmount() {
        return amount;
    }

    string getDueDate() {
        return dueDate;
    }

    void updateInvoice() {
        cout << "Update Customer Name: ";
        cin.ignore();
        getline(cin, customerName);
        cout << "Update Amount: ";
        cin >> amount;
        cout << "Update Due Date: ";
        cin >> dueDate;
        cout << "Invoice updated successfully.\n";
    }
};

// ==================== PaidInvoice Subclass ====================
class PaidInvoice : public Invoice {
private:
    double amountPaid;
    string paymentDate;
    bool isPaid;

public:
    PaidInvoice() {
        amountPaid = 0;
        paymentDate = "";
        isPaid = false;
    }

    void inputPaymentDetails() {
        inputInvoice();
        cout << "Enter Amount Paid: ";
        cin >> amountPaid;
        cout << "Enter Payment Date (dd-mm-yyyy): ";
        cin >> paymentDate;
        isPaid = (amountPaid >= amount);
    }

    void displayInvoice() {
        Invoice::displayInvoice();
        cout << "Amount Paid: " << amountPaid << endl;
        cout << "Payment Date: " << paymentDate << endl;
        cout << "Payment Status: " << (isPaid ? "Fully Paid" : "Partially Paid") << endl;
    }
};

// ==================== InvoiceManager ====================
class InvoiceManager {
private:
    Invoice invoices[MAX_INVOICES];
    int count;

public:
    InvoiceManager() {
        count = 0;
    }

    void addInvoice() {
        if (count >= MAX_INVOICES) {
            cout << "Cannot add more invoices. Storage full." << endl;
            return;
        }
        invoices[count].inputInvoice();
        count++;
        cout << "Invoice added successfully!" << endl;
    }

    void displayAllInvoices() {
        if (count == 0) {
            cout << "No invoices to display." << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << "\n--- Invoice " << (i + 1) << " ---" << endl;
            invoices[i].displayInvoice();
        }
    }

    void deleteInvoice() {
        string id;
        cout << "Enter Invoice ID to delete: ";
        cin >> id;
        bool found = false;

        for (int i = 0; i < count; i++) {
            if (invoices[i].getInvoiceID() == id) {
                for (int j = i; j < count - 1; j++) {
                    invoices[j] = invoices[j + 1];
                }
                count--;
                found = true;
                cout << "Invoice deleted successfully." << endl;
                break;
            }
        }

        if (!found) {
            cout << "Invoice ID not found!" << endl;
        }
    }

    void searchInvoice() {
        string key;
        cout << "Enter Invoice ID or Customer Name to search: ";
        cin.ignore();
        getline(cin, key);
        bool found = false;

        for (int i = 0; i < count; i++) {
            if (invoices[i].getInvoiceID() == key || invoices[i].getCustomerName() == key) {
                invoices[i].displayInvoice();
                found = true;
            }
        }

        if (!found) {
            cout << "Invoice not found." << endl;
        }
    }

    void updateInvoice() {
        string id;
        cout << "Enter Invoice ID to update: ";
        cin >> id;
        bool found = false;

        for (int i = 0; i < count; i++) {
            if (invoices[i].getInvoiceID() == id) {
                invoices[i].updateInvoice();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Invoice ID not found." << endl;
        }
    }

    void sortByAmountDescending() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (invoices[i].getAmount() < invoices[j].getAmount()) {
                    Invoice temp = invoices[i];
                    invoices[i] = invoices[j];
                    invoices[j] = temp;
                }
            }
        }
        cout << "Invoices sorted by amount (descending)." << endl;
    }

    void sortByIDAscending() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (invoices[i].getInvoiceID() > invoices[j].getInvoiceID()) {
                    Invoice temp = invoices[i];
                    invoices[i] = invoices[j];
                    invoices[j] = temp;
                }
            }
        }
        cout << "Invoices sorted by ID (ascending)." << endl;
    }
};

// ==================== Main UI ====================
int main() {
    InvoiceManager manager;
    int choice;

    do {
        cout << "\n===== Invoice Management System =====\n";
        cout << "1. Add New Invoice\n";
        cout << "2. Display All Invoices\n";
        cout << "3. Search Invoice\n";
        cout << "4. Delete Invoice\n";
        cout << "5. Update Invoice\n";
        cout << "6. Sort by Amount (Descending)\n";
        cout << "7. Sort by Invoice ID (Ascending)\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                manager.addInvoice();
                break;
            case 2:
                manager.displayAllInvoices();
                break;
            case 3:
                manager.searchInvoice();
                break;
            case 4:
                manager.deleteInvoice();
                break;
            case 5:
                manager.updateInvoice();
                break;
            case 6:
                manager.sortByAmountDescending();
                break;
            case 7:
                manager.sortByIDAscending();
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
