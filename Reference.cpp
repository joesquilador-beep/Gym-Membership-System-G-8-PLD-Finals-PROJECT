
#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

int main() {

    short choice;
    short choiceM;

    string fullName, email, password;

    int running = 1;
    int loggedIn = 0;

    SetConsoleOutputCP(CP_UTF8);

    while (running == 1) {

        if (loggedIn == 0) {

            // START MENU

            cout << "1. Register\n";
            cout << "2. Login\n";
            cout << "3. Exit\n";
            cout << "Enter choice: ";

            cin >> choice;
            cin.ignore(10000, '\n');

            switch (choice) {

                case 1: {

                    // REGISTRATION

                    int valid = 0;

                    while (valid == 0) {

                        cout << "Full Name: ";
                        getline(cin, fullName);

                        cout << "Email: ";
                        getline(cin, email);

                        cout << "Password: ";
                        getline(cin, password);

                        if (fullName.empty() ||
                            email.empty() ||
                            password.empty()) {

                            cout << "All fields are required.\n";

                        }
                        else {

                            valid = 1;
                            loggedIn = 1;

                        }

                    }

                    break;
                }

                case 2: {

                    // LOGIN

                    cout << "Email: ";
                    getline(cin, email);

                    cout << "Password: ";
                    getline(cin, password);

                    if (email.empty() || password.empty()) {

                        cout << "All fields are required.\n";

                    }
                    else {

                        loggedIn = 1;

                    }

                    break;
                }

                case 3:

                    cout << "Exiting program...\n";
                    running = 0;
                    break;

                default:

                    cout << "Invalid choice.\n";
                    break;

            }

        }

        else {

            // MEMBER DASHBOARD

            cout << "\nWelcome, " << fullName << "!\n";

            cout << "\n[1] View Membership Plans\n";
            cout << "[2] View My Account\n";
            cout << "[3] Update My Account Details\n";
            cout << "[4] Renew My Membership\n";
            cout << "[5] Make a Payment\n";
            cout << "[6] Check My Membership Status\n";
            cout << "[7] Logout\n";

            cout << "\nEnter your choice: ";
            cin >> choiceM;
            cin.ignore(10000, '\n');

            switch (choiceM) {

                case 1:
                    cout << "View Membership Plans.\n";
                    break;

                case 2:
                    cout << "View My Account.\n";
                    break;

                case 3:
                    cout << "Update My Account Details.\n";
                    break;

                case 4:
                    cout << "Renew My Membership.\n";
                    break;

                case 5:
                    cout << "Make a Payment.\n";
                    break;

                case 6:
                    cout << "Check My Membership Status.\n";
                    break;

                case 7:
                    cout << "Logging out...\n";
                    loggedIn = 0;
                    break;

                default:
                    cout << "Invalid choice.\n";
                    break;

            }

        }

    }

    return 0;
}
