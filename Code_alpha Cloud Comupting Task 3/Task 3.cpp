#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// Record Class
class Record {

public:
    string data;

    Record(string d) {
        data = d;
    }
};

// Global Vector Database
vector<Record> database;

// Load Data from File
void loadData() {

    ifstream file("database.txt");

    if (!file.is_open()) {
        return;
    }

    string line;

    while (getline(file, line)) {

        database.push_back(Record(line));
    }

    file.close();
}

// Save Data into File
void saveData() {

    ofstream file("database.txt");

    for (int i = 0; i < database.size(); i++) {

        file << database[i].data << endl;
    }

    file.close();
}

// Duplicate Checking
bool isDuplicate(string newData) {

    for (int i = 0; i < database.size(); i++) {

        if (database[i].data == newData) {

            return true;
        }
    }

    return false;
}

// Add New Data
void addData() {

    string newData;

    cin.ignore();

    cout << "\nEnter New Data: ";
    getline(cin, newData);

    // Validation System
    if (newData.empty()) {

        cout << "Invalid Data! Empty Input Not Allowed.\n";
        return;
    }

    // Duplicate Detection
    if (isDuplicate(newData)) {

        cout << "Duplicate Data Found!\n";
        cout << "Data Not Added.\n";
    }
    else {

        database.push_back(Record(newData));

        saveData();

        cout << "Unique Data Added Successfully!\n";
    }
}

// View Database
void viewDatabase() {

    if (database.size() == 0) {

        cout << "\nDatabase is Empty!\n";
        return;
    }

    cout << "\n----- DATABASE RECORDS -----\n";

    for (int i = 0; i < database.size(); i++) {

        cout << i + 1 << ". "
             << database[i].data << endl;
    }
}

// Search Data
void searchData() {

    string search;

    cin.ignore();

    cout << "\nEnter Data to Search: ";
    getline(cin, search);

    bool found = false;

    for (int i = 0; i < database.size(); i++) {

        if (database[i].data == search) {

            cout << "Record Found: "
                 << database[i].data << endl;

            found = true;
        }
    }

    if (!found) {

        cout << "Record Not Found!\n";
    }
}

// Delete Data
void deleteData() {

    if (database.size() == 0) {

        cout << "\nDatabase is Empty!\n";
        return;
    }

    viewDatabase();

    int number;

    cout << "\nEnter Record Number to Delete: ";
    cin >> number;

    // Validation
    if (number < 1 || number > database.size()) {

        cout << "Invalid Record Number!\n";
        return;
    }

    database.erase(database.begin() + (number - 1));

    saveData();

    cout << "Data Deleted Successfully!\n";
}

// Login System
bool login() {

    string username;
    string password;

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    if (username == "admin" && password == "1234") {

        return true;
    }

    return false;
}

// Main Function
int main() {

    // Login Authentication
    if (!login()) {

        cout << "Access Denied!\n";
        return 0;
    }

    loadData();

    int choice;

    while (true) {

        cout << "\n----------------------------------\n";
        cout << " DATA REDUNDANCY REMOVAL SYSTEM\n";
        cout << "----------------------------------\n";

        cout << "1. Add New Data\n";
        cout << "2. View Database\n";
        cout << "3. Search Data\n";
        cout << "4. Delete Data\n";
        cout << "5. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1) {

            addData();
        }
        else if (choice == 2) {

            viewDatabase();
        }
        else if (choice == 3) {

            searchData();
        }
        else if (choice == 4) {

            deleteData();
        }
        else if (choice == 5) {

            cout << "\nExiting Program...\n";
            break;
        }
        else {

            cout << "Invalid Choice!\n";
        }
    }

    return 0;
}
