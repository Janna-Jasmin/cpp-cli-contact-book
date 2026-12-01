#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

using namespace std;

// 1. Data Structure
struct Contact {
    string name;
    string phone;
    string email;
    string address;
};

const string FILENAME = "contacts.csv";

// Helper: Convert string to lowercase for case-insensitive search
string toLower(const string& str) {
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

// Helper: Print a single contact cleanly
void printContact(const Contact& c, int index) {
    cout << left << setw(4) << index + 1
         << setw(22) << c.name
         << setw(16) << c.phone
         << setw(26) << c.email
         << c.address << "\n";
}

// 2. File Persistence: Load contacts on startup
void loadContacts(vector<Contact>& contacts) {
    ifstream inFile(FILENAME);
    if (!inFile.is_open()) {
        return; // File doesn't exist yet on first run
    }

    contacts.clear();
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Contact c;
        getline(ss, c.name, '|');
        getline(ss, c.phone, '|');
        getline(ss, c.email, '|');
        getline(ss, c.address, '|');
        contacts.push_back(c);
    }
    inFile.close();
}

// 3. File Persistence: Save contacts to file
void saveContacts(const vector<Contact>& contacts) {
    ofstream outFile(FILENAME);
    if (!outFile.is_open()) {
        cerr << "Error: Could not open file for saving.\n";
        return;
    }

    for (const auto& c : contacts) {
        outFile << c.name << "|" << c.phone << "|" << c.email << "|" << c.address << "\n";
    }
    outFile.close();
}

// 4. Add Contact
void addContact(vector<Contact>& contacts) {
    Contact c;
    cout << "\n--- Add New Contact ---\n";
    cout << "Enter Name: ";
    getline(cin, c.name);
    cout << "Enter Phone: ";
    getline(cin, c.phone);
    cout << "Enter Email: ";
    getline(cin, c.email);
    cout << "Enter Address: ";
    getline(cin, c.address);

    contacts.push_back(c);
    saveContacts(contacts);
    cout << "Contact added and saved successfully!\n";
}

// 5. Display All Contacts
void viewContacts(const vector<Contact>& contacts) {
    cout << "\n--- All Contacts (" << contacts.size() << ") ---\n";
    if (contacts.empty()) {
        cout << "No contacts found.\n";
        return;
    }

    cout << left << setw(4) << "ID"
         << setw(22) << "Name"
         << setw(16) << "Phone"
         << setw(26) << "Email"
         << "Address\n";
    cout << string(85, '-') << "\n";

    for (size_t i = 0; i < contacts.size(); ++i) {
        printContact(contacts[i], i);
    }
}

// 6. Search by Name or Phone
void searchContacts(const vector<Contact>& contacts) {
    cout << "\n--- Search Contacts ---\n";
    cout << "Enter Name or Phone to search: ";
    string query;
    getline(cin, query);
    string lowerQuery = toLower(query);

    bool found = false;
    cout << "\nSearch Results:\n";
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (toLower(contacts[i].name).find(lowerQuery) != string::npos ||
            contacts[i].phone.find(query) != string::npos) {
            if (!found) {
                cout << left << setw(4) << "ID"
                     << setw(22) << "Name"
                     << setw(16) << "Phone"
                     << setw(26) << "Email"
                     << "Address\n";
                cout << string(85, '-') << "\n";
            }
            printContact(contacts[i], i);
            found = true;
        }
    }

    if (!found) {
        cout << "No matching contacts found.\n";
    }
}

// 7. Edit Contact
void editContact(vector<Contact>& contacts) {
    viewContacts(contacts);
    if (contacts.empty()) return;

    cout << "\nEnter the ID of the contact to edit (0 to cancel): ";
    int id;
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input.\n";
        return;
    }
    cin.ignore(); // Clear newline buffer

    if (id <= 0 || id > static_cast<int>(contacts.size())) {
        cout << "Edit cancelled or invalid ID.\n";
        return;
    }

    Contact& c = contacts[id - 1];
    string input;

    cout << "Editing [" << c.name << "] (Press Enter to keep current value)\n";

    cout << "New Name (" << c.name << "): ";
    getline(cin, input);
    if (!input.empty()) c.name = input;

    cout << "New Phone (" << c.phone << "): ";
    getline(cin, input);
    if (!input.empty()) c.phone = input;

    cout << "New Email (" << c.email << "): ";
    getline(cin, input);
    if (!input.empty()) c.email = input;

    cout << "New Address (" << c.address << "): ";
    getline(cin, input);
    if (!input.empty()) c.address = input;

    saveContacts(contacts);
    cout << "Contact updated successfully!\n";
}

// 8. Delete Contact
void deleteContact(vector<Contact>& contacts) {
    viewContacts(contacts);
    if (contacts.empty()) return;

    cout << "\nEnter the ID of the contact to delete (0 to cancel): ";
    int id;
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input.\n";
        return;
    }
    cin.ignore();

    if (id <= 0 || id > static_cast<int>(contacts.size())) {
        cout << "Deletion cancelled or invalid ID.\n";
        return;
    }

    cout << "Deleted contact: " << contacts[id - 1].name << "\n";
    contacts.erase(contacts.begin() + (id - 1));
    saveContacts(contacts);
}

// Main CLI Menu Loop
int main() {
    vector<Contact> contacts;
    loadContacts(contacts);

    int choice = 0;
    while (true) {
        cout << "\n==============================\n";
        cout << "   CLI CONTACT BOOK MANAGER   \n";
        cout << "==============================\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact (Name/Phone)\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Save & Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }
        cin.ignore(); // Flush newline before using getline

        switch (choice) {
            case 1: addContact(contacts); break;
            case 2: viewContacts(contacts); break;
            case 3: searchContacts(contacts); break;
            case 4: editContact(contacts); break;
            case 5: deleteContact(contacts); break;
            case 6:
                saveContacts(contacts);
                cout << "All contacts saved to " << FILENAME << ". Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option. Try again.\n";
        }
    }
}
