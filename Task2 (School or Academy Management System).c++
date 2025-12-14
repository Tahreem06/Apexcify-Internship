#include <iostream>
#include <fstream>
#include <string>

using namespace std;

bool usernameExists(const string& username) {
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

void registerUser() {
    string username, password;

    cout << "\n--- User Registration ---\n";
    cout << "Enter username: ";
    cin >> username;

    if (usernameExists(username)) {
        cout << "❌ Username already exists! Try another.\n";
        return;
    }

    cout << "Enter password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;
    file.close();

    cout << "✅ Registration successful!\n";
}

void loginUser() {
    string username, password;
    bool found = false;

    cout << "\n--- User Login ---\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");
    string u, p;

    while (file >> u >> p) {
        if (u == username && p == password) {
            found = true;
            break;
        }
    }
    file.close();

    if (found) {
        cout << "✅ Login successful! Welcome, " << username << ".\n";
    } else {
        cout << "❌ Invalid username or password!\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n=============================\n";
        cout << " School Management System\n";
        cout << "=============================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2:
            loginUser();
            break;
        case 3:
            cout << "👋 Exiting system...\n";
            break;
        default:
            cout << "❌ Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}