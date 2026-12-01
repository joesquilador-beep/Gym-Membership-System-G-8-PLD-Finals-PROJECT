#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>
#include <fstream>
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

    Membership members[100];
    int count = 0;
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
                members[count].email = email;
                members[count].plan = plan;
                members[count].status = status;
                count++;
                found = true;
            }

        }
        else {
            if (count >= 100) {
                membershipFile.close();
                return false;
            }

            members[count].email = savedEmail;
            members[count].plan = savedPlan;
            members[count].status = savedStatus;
            count++;
        }
    }

    membershipFile.close();

    if (!found) {
        if (count >= 100) {
            return false;
        }

        members[count].email = email;
        members[count].plan = plan;
        members[count].status = status;
        count++;
    }

    ofstream outputFile("memberships.txt");

    if (!outputFile) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        outputFile << members[i].email << '\n'
                   << members[i].plan << '\n'
                   << members[i].status << '\n';
    }

    outputFile.close();

    return outputFile.good();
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
        cout << "\nHello, welcome to the Gym Membership Management System!" << endl;
        setColor(WHITE);

        cout << "Please select an option[1-3]:" << endl;
        cout << "\n   [1] Register" << endl;
        cout << "   [2] Login" << endl;
        cout << "   [3] Exit" << endl;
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
            cout << "You selected Login." << endl;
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
            cout << "  [6] Membership Status\n";
            cout << "  [7] Logout\n";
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
                if (plan == 1) {

                    currentUser.membershipPlan = "Basic Plan";
                    cout << "\nYou selected the Basic Plan. This plan includes access to gym equipment and locker rooms." << endl;

                } else if (plan == 2) {

                    currentUser.membershipPlan = "Standard Plan";
                    cout << "\nYou selected the Standard Plan. This plan includes access to gym equipment, locker rooms, and group classes." << endl;

                } else if (plan == 3) {
                    currentUser.membershipPlan = "Premium Plan";
                    cout << "\nYou selected the Premium Plan. This plan includes access to gym equipment, locker rooms, group classes, and personal training sessions." << endl;

                } else if (plan == 4) {

                    currentUser.membershipPlan = "VIP Plan";
                    cout << "\nYou selected the VIP Plan. This plan includes access to gym equipment, locker rooms, group classes, personal training sessions, and exclusive member events." << endl;
                }
                else {
                    setColor(RED);
                    cout << "\nInvalid plan selection. Returning to the dashboard in:\n";
                    for (int i = 3; i >= 1; i--) {
                        setColor(i == 3 ? WHITE : (i == 2 ? YELLOW : RED));
                        cout << i << "..." << endl;
                        Sleep(1000);
                    }
                    setColor(WHITE);
                
                }
                 if (plan >= 1 && plan <= 4) {

                     if (saveMembership(currentUser.email, currentUser.membershipPlan, currentUser.membershipStatus)) {
                       cout << "\nMembership plan saved successfully." << endl;
                    } else {
                         currentUser.membershipPlan = previousPlan;
                         cout << "\nFailed to save membership plan." << endl;
                    }
}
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
            

                setColor(CYAN);

            cout << "\nYou selected: Membership Status." << endl;

                setColor(WHITE);

            cout << "\nMembership Plan: " << currentUser.membershipPlan << endl;
            cout << "Membership Status: " << currentUser.membershipStatus << endl;
            Sleep(5000); // Pause for 2 seconds to allow the user to read the information
            break;

            case 7:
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

                cout << "\nGoing back to the menu in ";
                cout.flush();
                for (int i = 3; i >= 1; i--) {
                    setColor(i == 3 ? WHITE : (i == 2 ? YELLOW : RED));
                    cout << i << flush;
                    Sleep(1000);
                    cout << "\b \b" << flush;
                }
                setColor(WHITE);

                cout << endl;
                system("cls");
                break;
            }
        }
    }
}