#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>
#include <fstream>
#include <vector>
using namespace std;

// GROUP 8 MEMBERS:
// 1. Genavia, Jhon Wilson M.
// 2. Esquilador, Jose Miguel T.
// 3. Pontillas, Rhian Jane P.

    const int BLACK = 0;
    const int DARK_BLUE = 1;
    const int DARK_GREEN = 2;
    const int DARK_CYAN = 3;
    const int DARK_RED = 4;
    const int DARK_PURPLE = 5;
    const int DARK_YELLOW = 6;
    const int GRAY = 7;
    const int DARK_GRAY = 8;    // Color codes for console text
    const int BLUE = 9;
    const int GREEN = 10;
    const int CYAN = 11;
    const int RED = 12;       
    const int PURPLE = 13;
    const int YELLOW = 14;
    const int WHITE = 15;

void setColor(int color) {   // Function to set the console text color
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void countdown() {  // Function to display a countdown from 3 to 1 with color changes
    for (int i = 3; i >= 1; i--) {

        if (i == 3) {
            setColor(WHITE);
        }
        else if (i == 2) {
            setColor(YELLOW);
        }
        else {
            setColor(RED);
        }

        cout << i << "..." << endl;
        Sleep(1000);
    }

    setColor(WHITE);
}

struct User {
    string fullName;
    string email;
    string password;
    string membershipPlan;
    string membershipStatus;
};

// Check each saved account record for a matching email.
bool emailIsRegistered(string email) {   //the variable named emailIsRegistered is a bool containing a string function

    ifstream usersFile("users.txt"); //it reads the file
    string fullName;  
    string savedEmail;  //These three are there to declare temporary string variables to store the account information retrieved from the file.
    string password;
    
				//the while uses getline to include the spaces of the data, and uses the AND function of course to get everything right so no mistakes passes
    while (getline(usersFile, fullName) && getline(usersFile, savedEmail) && getline(usersFile, password)) {
        if (savedEmail == email) {
            return true;
        }
    }
    return false;
}

    // Load the latest saved membership information for an account.
void loadMembership(string email, User& currentUser) {
    ifstream membershipFile("memberships.txt");

    string savedEmail;
    string savedPlan;
    string savedStatus;

    // Default values if the account has no saved membership.
    currentUser.membershipPlan = "None";
    currentUser.membershipStatus = "Inactive";

    while (getline(membershipFile, savedEmail) &&
           getline(membershipFile, savedPlan) &&
           getline(membershipFile, savedStatus)) {

        if (savedEmail == email) {
            currentUser.membershipPlan = savedPlan;
            currentUser.membershipStatus = savedStatus;
        }
    }
}


// Save updated membership information.


bool saveMembership(string email, string plan, string status) {

    struct Membership {
        string email;
        string plan;
        string status;
    };

    vector<Membership> members;
    bool found = false;

    ifstream membershipFile("memberships.txt");

    string savedEmail;
    string savedPlan;
    string savedStatus;

    while (getline(membershipFile, savedEmail) &&
           getline(membershipFile, savedPlan) &&
           getline(membershipFile, savedStatus)) {

        if (savedEmail == email) {

            if (!found) {
                Membership member;

                member.email = email;
                member.plan = plan;
                member.status = status;

                members.push_back(member);
                found = true;
            }

        }
        else {
            Membership member;

            member.email = savedEmail;
            member.plan = savedPlan;
            member.status = savedStatus;

            members.push_back(member);
        }
    }

    membershipFile.close();

    if (!found) {
        Membership member;

        member.email = email;
        member.plan = plan;
        member.status = status;

        members.push_back(member);
    }

    ofstream outputFile("memberships.txt");

    if (!outputFile) {
        return false;
    }

    for (int i = 0; i < members.size(); i++) {
        outputFile << members[i].email << '\n'
                   << members[i].plan << '\n'
                   << members[i].status << '\n';
    }

    outputFile.close();

    return outputFile.good();
}

// ===== PLAN DETAILS =====
void basicPlan() {
    setColor(GREEN);
    cout << "\n=========== BASIC PLAN - $20 ===========" << endl;
    setColor(WHITE);
    cout << "Includes:\n";
    cout << "   - Access to gym equipment\n";
    cout << "   - Locker rooms\n";
}

void standardPlan() {
    setColor(PURPLE);
    cout << "\n========= STANDARD PLAN - $35 =========" << endl;
    setColor(WHITE);
    cout << "Includes:\n";
    cout << "   - Access to gym equipment\n";
    cout << "   - Locker rooms\n";
    cout << "   - Group classes\n";
}

void premiumPlan() {
    setColor(YELLOW);
    cout << "\n========== PREMIUM PLAN - $50 ==========" << endl;
    setColor(WHITE);
    cout << "Includes:\n";
    cout << "   - Access to gym equipment\n";
    cout << "   - Locker rooms\n";
    cout << "   - Group classes\n";
    cout << "   - Personal training sessions\n";
}

void vipPlan() {
    setColor(RED);
    cout << "\n============ VIP PLAN - $100 ============" << endl;
    setColor(WHITE);
    cout << "Includes:\n";
    cout << "   - Access to gym equipment\n";
    cout << "   - Locker rooms\n";
    cout << "   - Group classes\n";
    cout << "   - Personal training sessions\n";
    cout << "   - Exclusive member events\n";
}

// ===== PAYMENT =====
void collectPayment(const string& planName, int price, bool& paid, string& method) {
    short choice;
    paid = false;
    method = "";

    setColor(CYAN);
    cout << "\n--- PAYMENT ---" << endl;
    setColor(WHITE);
    cout << "Plan: " << planName << endl;
    cout << "Amount due: $" << price << endl;
    cout << "\nSelect payment method:\n";
    cout << "   [1] Cash\n";
    cout << "   [2] Credit/Debit Card\n";
    cout << "   [3] GCash\n";
    cout << "   [4] Cancel\n";
    cout << "\nEnter your choice: ";

    if (!(cin >> choice)) {
        cin.clear();
        choice = 0;
    }
    cin.ignore(10000, '\n');

    if (choice == 1) method = "Cash";
    else if (choice == 2) method = "Credit/Debit Card";
    else if (choice == 3) method = "GCash";
    else return;

    char confirm;
    cout << "\nPay $" << price << " via " << method << "? (Y/N): ";
    cin >> confirm;
    cin.ignore(10000, '\n');

    if (confirm == 'Y' || confirm == 'y') paid = true;
    else method = "";
}

void basicPayment(bool& paid, string& method) {
    collectPayment("Basic Plan", 20, paid, method);
}
void standardPayment(bool& paid, string& method) {
    collectPayment("Standard Plan", 35, paid, method);
}
void premiumPayment(bool& paid, string& method) {
    collectPayment("Premium Plan", 50, paid, method);
}
void vipPayment(bool& paid, string& method) {
    collectPayment("VIP Plan", 100, paid, method);
}

int main(){
    short choice;
    short choiceM;
    User currentUser; // Create a User object to store the current user's information

    SetConsoleOutputCP(CP_UTF8);

    // The main menu repeats after registration, login, or logout.
    while (true) {
        system("cls");
        setColor(BLUE);
        cout << R"(  
╔═╗╦ ╦╔╦╗
║ ╦╚╦╝║║║
╚═╝ ╩ ╩ ╩)";
        setColor(CYAN);
        cout << R"(
╔╦╗╔═╗╔╦╗╔╗ ╔═╗╦═╗╔═╗╦ ╦╦╔═╗  ╔═╗╦ ╦╔═╗╔╦╗╔═╗╔╦╗
║║║║╣ ║║║╠╩╗║╣ ╠╦╝╚═╗╠═╣║╠═╝  ╚═╗╚╦╝╚═╗ ║ ║╣ ║║║
╩ ╩╚═╝╩ ╩╚═╝╚═╝╩╚═╚═╝╩ ╩╩╩    ╚═╝ ╩ ╚═╝ ╩ ╚═╝╩ ╩)";

        setColor(GREEN);
        cout << "\nWelcome to the Gym Membership Management System!" << endl;
        setColor(WHITE);

        cout << "Please select an option[1-3]:" << endl;
        cout << "\n   [1] Register Account" << endl;
        cout << "   [2] Log In" << endl;
        cout << "   [3] Exit Program" << endl;
        cout << "\n\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Please try again." << endl;
            continue;
        }
        cin.ignore(10000, '\n');

        bool loggedIn = false;

        // Handle registration and login choices.
        switch (choice) {
        case 1: {
            system("cls");
            setColor(CYAN);
            cout << "Welcome to the Registration Page!" << endl;
            setColor(WHITE);
            while (!loggedIn) {
                cout << "   Full Name: ";
                getline(cin, currentUser.fullName);
                cout << "\n   Email: ";
                getline(cin, currentUser.email);
                cout << "\n   Password: ";
                getline(cin, currentUser.password);
                cout << "\n";

                if (currentUser.fullName.empty() || currentUser.email.empty() || currentUser.password.empty()) {
                    cout << "All fields are required. Please try again." << endl;
                    continue;
                }

                if (emailIsRegistered(currentUser.email)) {
                    cout << "That email is already registered. Please try again." << endl;
                    continue;
                }

                // Save account details as full name, email, and password on separate lines.
                ofstream usersFile("users.txt", ios::app);
                if (!usersFile) {
                    cout << "Could not save your information. Please try again later." << endl;
                    break;
                }

                usersFile << currentUser.fullName << '\n'
                          << currentUser.email << '\n'
                          << currentUser.password << '\n';
                usersFile.flush();

                if (!usersFile) {
                    cout << "Could not save your information. Please try again later." << endl;
                    break;
                }

                cout << "Registration successful. You are now logged in." << endl;
                currentUser.membershipPlan = "None";
                currentUser.membershipStatus = "Inactive";
                loggedIn = true;
            }
            break;
        }

        case 2: {
            system("cls");
            string email;
            string password;
            string savedFullName;
            string savedEmail;
            string savedPassword;

            setColor(CYAN);
            cout << "You selected Log In." << endl;
            setColor(WHITE);
            cout << "\n   Email: ";
            getline(cin, email);
            cout << "\n   Password: ";
            getline(cin, password);

            if (email.empty() || password.empty()) {
                cout << "All fields are required." << endl;
                break;
            }

            ifstream usersFile("users.txt");
            while (getline(usersFile, savedFullName) && getline(usersFile, savedEmail) && getline(usersFile, savedPassword)) {
                if (savedEmail == email && savedPassword == password) {
                    currentUser.fullName = savedFullName;
                    currentUser.email = savedEmail;
                    currentUser.password = savedPassword;

                loadMembership(currentUser.email, currentUser);

loggedIn = true;
                    break;
                }
            }

            if (loggedIn) {
                cout << "Login successful." << endl;
            } else {
                cout << "Incorrect email or password." << endl;
            }
            break;
        }

        case 3:
            cout << "Exiting the program." << endl;
            return 0;

        default:
            cout << "Invalid choice. Please try again." << endl;

            countdown();
            break;
        }

        // Keep showing the member dashboard until the user logs out.
        while (loggedIn) {

            system("cls"); // Clear the console screen for a fresh display of the member dashboard.

    setColor(CYAN);
            cout << R"(
            ╔╦╗╔═╗╔╗╔╦ ╦
            ║║║║╣ ║║║║ ║
            ╩ ╩╚═╝╝╚╝╚═╝)" << endl;

    setColor(GREEN);
            cout << "\n           Welcome, " << currentUser.fullName << "!" << endl;

    setColor(YELLOW);
            cout << "\n          MEMBER DASHBOARD\n";
    setColor(WHITE);
            cout << "\n  [1] Membership Plans\n";
            cout << "  [2] My Account Information\n";
            cout << "  [3] Edit Account Information\n";
            cout << "  [4] Renew Membership\n";
            cout << "  [5] Payment and Billing\n";
            cout << "  [6] Logout\n";
            cout << "\n\nEnter your choice: ";

            if (!(cin >> choiceM)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid choice. Please try again." << endl;
                continue;
            }
            cin.ignore(10000, '\n');

            switch (choiceM) {
           
            case 1: 
            {
                system("cls");
                short plan;
                    setColor(CYAN);
                cout << "\nYou selected: Membership Plans." << endl;
                    setColor(WHITE);
                
                cout << "\nAvailable Membership Plans:\n";
                    setColor(GREEN);
                cout << "   [1] Basic Plan - $20\n";
                    setColor(PURPLE);
                cout << "   [2] Standard Plan - $35\n";
                    setColor(YELLOW);
                cout << "   [3] Premium Plan - $50\n";
                    setColor(RED);
                cout << "   [4] VIP Plan - $100\n";
                    setColor(WHITE);
                cout << "\nChoose a plan to view details: ";

                if (!(cin >> plan)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    plan = 0;
                } else {
                    cin.ignore(10000, '\n');

                }
                               string previousPlan = currentUser.membershipPlan;
                string previousStatus = currentUser.membershipStatus;
                string newPlan = "";
                bool paid = false;
                string paidWith = "";

                if (plan == 1) {
                    newPlan = "Basic Plan";
                    basicPlan();
                    basicPayment(paid, paidWith);
                } else if (plan == 2) {
                    newPlan = "Standard Plan";
                    standardPlan();
                    standardPayment(paid, paidWith);
                } else if (plan == 3) {
                    newPlan = "Premium Plan";
                    premiumPlan();
                    premiumPayment(paid, paidWith);
                } else if (plan == 4) {
                    newPlan = "VIP Plan";
                    vipPlan();
                    vipPayment(paid, paidWith);
                } else {
                    setColor(RED);
                    cout << "\nInvalid plan selection." << endl;
                }
                setColor(WHITE);

                if (!newPlan.empty()) {
                    if (!paid) {
                        setColor(RED);
                        cout << "\nPayment cancelled. No plan was activated." << endl;
                    } else {
                        currentUser.membershipPlan = newPlan;
                        currentUser.membershipStatus = "Active";

                        if (saveMembership(currentUser.email, currentUser.membershipPlan, currentUser.membershipStatus)) {
                            setColor(GREEN);
                            cout << "\nPayment successful via " << paidWith << "! Your " << newPlan << " is now active." << endl;
                        } else {
                            currentUser.membershipPlan = previousPlan;
                            currentUser.membershipStatus = previousStatus;
                            setColor(RED);
                            cout << "\nFailed to save membership. Payment was not recorded." << endl;
                        }
                    }
                    setColor(WHITE);
                }

                cout << "\nPress Enter to return to the dashboard... ";
                cin.get();
                break;
            }

            case 2:
                system("cls");
                    setColor(CYAN);
                cout << "\nYou selected: My Account Information." << endl;
                    setColor(WHITE);
                cout << "\nFull Name: " << currentUser.fullName << endl;
                cout << "Email: " << currentUser.email << endl;
                cout << "Membership Plan: " << currentUser.membershipPlan << endl;
                cout << "Membership Status: " << currentUser.membershipStatus << endl;
                cout << "\nPress any key to return to the dashboard..." << endl;
                cin.get();
                break;

            case 3:
                system("cls");
                setColor(CYAN);
                cout << "\nYou selected: Edit Account Information." << endl;
                setColor(WHITE);
                break;

            case 4:
                system("cls");
                    setColor(CYAN);
                cout << "\nYou selected: Renew Membership." << endl;
                    setColor(WHITE);

                if (currentUser.membershipPlan == "None") {
                    cout << "Please select a membership plan first." << endl;
                } 
                else if (saveMembership(currentUser.email, currentUser.membershipPlan, "Active")) {
                    currentUser.membershipStatus = "Active";
                    cout << "Membership renewed successfully." << endl;
                } 
                else {
                    cout << "Failed to save membership information." << endl;
                }

            break;

            case 5:
                system("cls");
                setColor(CYAN);
                cout << "\nYou selected: Payment and Billing." << endl;
                setColor(WHITE);

                if (currentUser.membershipPlan == "None") {
                    cout << "Please select a membership plan first." << endl;
                }
                else if (saveMembership(currentUser.email, currentUser.membershipPlan, "Active")) {
                    currentUser.membershipStatus = "Active";
                    cout << "Payment completed successfully for the "
                         << currentUser.membershipPlan << "." << endl;
                }
                else {
                    cout << "Failed to save membership information." << endl;
                }
                break;

            case 6:
        system("cls");
                setColor(CYAN);
                cout << "\nYou selected: Logout." << endl;
                setColor(GREEN);
                cout << "Logging out..." << endl;
                setColor(WHITE);
                Sleep(600); // Pause for 0.6 seconds to simulate logout process

                system("cls");

                loggedIn = false;
                break;

            default:
                system("cls");
                setColor(CYAN);
                cout << "\n\n\n\nInvalid choice. Please try again." << endl;
                setColor(WHITE);

                cout << "\nGoing back to the menu in " << flush;
                
                countdown();
                
                cout << endl;
                system("cls");
                break;
            }
        }
    }
}