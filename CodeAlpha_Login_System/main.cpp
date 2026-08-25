#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function to check if username already exists in the file
bool isUsernameTaken(const string& username) {
    ifstream file("users.txt");
    string u, p;
    while (file >> u >> p) {
        if (u == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// Function to register a new user
void registerUser() {
    string username, password;
    cout << "\n--- USER REGISTRATION ---" << endl;
    cout << "Enter Username: ";
    cin >> username;

    if (isUsernameTaken(username)) {
        cout << "Error: Username already exists! Please try a different one." << endl;
        return;
    }

    cout << "Enter Password: ";
    cin >> password;

    // Save credentials to file
    ofstream file("users.txt", ios::app);
    if (file.is_open()) {
        file << username << " " << password << endl;
        file.close();
        cout << "Registration successful! You can now log in." << endl;
    } else {
        cout << "Error: Unable to open file for writing." << endl;
    }
}

// Function to log in an existing user
void loginUser() {
    string username, password, u, p;
    bool found = false;

    cout << "\n--- USER LOGIN ---" << endl;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    ifstream file("users.txt");
    if (file.is_open()) {
        while (file >> u >> p) {
            if (u == username && p == password) {
                found = true;
                break;
            }
        }
        file.close();

        if (found) {
            cout << "\nSUCCESS: Welcome, " << username << "! Login successful." << endl;
        } else {
            cout << "\nERROR: Invalid username or password!" << endl;
        }
    } else {
        cout << "\nERROR: No registered users found. Please register first." << endl;
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n========================================" << endl;
        cout << "     LOGIN & REGISTRATION SYSTEM        " << endl;
        cout << "========================================" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice (1-3): ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting system. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please select 1, 2, or 3." << endl;
        }
    }

    return 0;
}