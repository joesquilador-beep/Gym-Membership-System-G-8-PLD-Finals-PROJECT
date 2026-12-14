#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>
#include <fstream>
#include <vector>
#include <cstdio>
using namespace std;

//GROUP 8 MEMBERS:
// 1. Genavia, Jhon Wilson M.
// 2. Esquilador, Jose Miguel T.
// 3. Pontillas, Rhian Jane P.


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

const int BLACK = 0;
const int DARK_BLUE = 1;
const int DARK_GREEN = 2;
const int DARK_CYAN = 3;
const int DARK_RED = 4;
const int DARK_PURPLE = 5;
const int DARK_YELLOW = 6;
const int GRAY = 7;
const int DARK_GRAY = 8;      // Color codes for console text
const int BLUE = 9;
const int GREEN = 10;
const int CYAN = 11;
const int RED = 12;
const int PURPLE = 13;
const int YELLOW = 14;
const int WHITE = 15;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//For basic color control, you can use the following function to set the console text color:
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

//For more advanced color control, you can use ANSI escape codes to set RGB colors in the console. 
//The following function allows you to set a hex color code for the text:
void setHexColor(string hex) {
    unsigned int r, g, b;

    if (sscanf(hex.c_str(), "#%2x%2x%2x", &r, &g, &b) != 3) {
        return;
    }

    cout << "\033[38;2;" << r << ";" << g << ";" << b << "m";
}

void bold(){
    cout << "\033[1m";
}
void unbold(){
    cout << "\033[22m";
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//To simulate countdown its 3 secs
void countdown() {
    for (int i = 3; i >= 1; i--) {
        if (i == 3) {setColor(WHITE);}
        else if (i == 2) {setColor(YELLOW);}
        else {setColor(RED);}
        cout << i << flush;
        Sleep(1000);

        cout << "\b \b" << flush;
    }
    setColor(WHITE);}
void loading(int seconds) {
    for (int i = 0; i < seconds; i++) {
        cout << ".";
        Sleep(1000);}
        cout << endl;
        }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//It makes your text Centered
void centered(string text) {
    int consoleWidth = 120;
    int spaces = (consoleWidth - text.length()) / 2;

    if (spaces < 0) {spaces = 0;}

    cout << string(spaces, ' ') << text;
    }

//Just the Logo with gradient thats it
void LOGO() {
    int spaces = 26;
    cout << "\n";
    cout << "\033[1m";
    string gradient[] = {
        "#a84020",  // Dark brown
        "#c24e2a",  // Light brown
        "#D15B32",  // Medium brown
        "#DC7042",  // Peach
        "#E58650"   // Light peach
        };

    string logo[] = {   

        " ███  ████  █████ █   █   █████ █████ █████ █   █ █████  ████  ████",
        "█   █ █   █ █      █ █    █       █     █   ██  █ █     █     █    ",
        "█████ ████  ████    █     ████    █     █   █ █ █ ████   ███   ███ ",
        "█   █ █     █      █ █    █       █     █   █  ██ █         █     █",
        "█   █ █     █████ █   █   █     █████   █   █   █ █████ ████  █████"

    };

    int adjustment[] = {0, 0, 0, 0, 0};

    for (int i = 0; i < 5; i++) {
        int position = spaces + adjustment[i];

        if (position < 0) {
            position = 0;
        }

        setHexColor(gradient[i]);

        cout << string(position, ' ') << logo[i] << endl;
    }

    cout << "\033[22m";
    setColor(WHITE);

    cout << endl << endl;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MENU(){
    cout <<endl;
    int spacer = 47;
        string gradientMenu[] = {

        "#F9B078",
        "#FF9A62",
        "#F47B45",
        "#E65F32",
        "#D94F2B"
        };
        string menu[] = {

        "█   █  █████  █   █  █   █",
        "██ ██  █      ██  █  █   █",
        "█ █ █  ████   █ █ █  █   █",
        "█   █  █      █  ██  █   █",
        "█   █  █████  █   █   ███ "

        };

    int adjustmentMenu[] = {0, 0, 0, 0, 0};

    for (int i = 0; i < 5; i++) {
        int position = spacer + adjustmentMenu[i];

        if (position < 0) {
            position = 0;
        }

        setHexColor(gradientMenu[i]);

        cout << string(position, ' ') << menu[i] << endl;
    }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Define a User struct to hold account information.////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct User {

        string fullName;
        string email;
        string password;
        string membershipPlan;
        string membershipStatus;
};

// Function to read all lines from a file and return them as a vector of strings.////////////////////////////////////////////////////////////////////////////////////////////////////////////////
vector<string> readAllLines(string fileName) {
    vector<string> lines;

    ifstream file(fileName);
    string line;

    while (getline(file, line)) {lines.push_back(line);}

    file.close();

    return lines;
    }

bool writeAllLines(string fileName, const vector<string>& lines) {
    ofstream file(fileName);

    if (!file) {
        return false;
    }

    for (size_t i = 0; i < lines.size(); i++) {
        file << lines[i] << '\n';
    }

    file.close();

    return !file.fail();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Update the full name of an existing account//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool updateFullName(string email, string newFullName) {

    vector<string> lines = readAllLines("users.txt");

    for (size_t i = 0; i + 2 < lines.size(); i += 3) {

        if (lines[i + 1] == email) {

            lines[i] = newFullName;

            return writeAllLines("users.txt", lines);
        }
    }

    return false;
}

bool updateEmail(string email, string newEmail) {

    vector<string> userLines = readAllLines("users.txt");
    vector<string> membershipLines = readAllLines("memberships.txt");

    bool userFound = false;
    bool membershipFound = false;

    // Check if the new email is already used by another account.
    for (size_t i = 0; i + 2 < userLines.size(); i += 3) {

        if (userLines[i + 1] == newEmail && newEmail != email) {
            return false;
        }

        if (userLines[i + 1] == email) {
            userLines[i + 1] = newEmail;
            userFound = true;
        }
    }

    if (!userFound) {
        return false;
    }

    // Find and update the email in memberships.txt.
    for (size_t i = 0; i + 2 < membershipLines.size(); i += 3) {

        if (membershipLines[i] == email) {
            membershipLines[i] = newEmail;
            membershipFound = true;
        }
    }

    // Save the updated user information.
    vector<string> originalUserLines = readAllLines("users.txt");

    if (!writeAllLines("users.txt", userLines)) {
        return false;
    }

    // Save the updated membership information if a record exists.
    if (membershipFound) {

        if (!writeAllLines("memberships.txt", membershipLines)) {

            // Restore the original users.txt if saving memberships fails.
            writeAllLines("users.txt", originalUserLines);

            return false;
        }
    }

    return true;
}

bool updatePassword(string email, string newPassword) {

    vector<string> lines = readAllLines("users.txt");

    for (size_t i = 0; i + 2 < lines.size(); i += 3) {

        if (lines[i + 1] == email) {

            lines[i + 2] = newPassword;

            return writeAllLines("users.txt", lines);
        }
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Check each saved account record for a matching email.////////////////////////////////////////////////////////////////////////////////

bool emailIsRegistered(string email) {
    vector<string> lines = readAllLines("users.txt");

    for (int i = 1; i < lines.size(); i += 3) {
        if (lines[i] == email) {
            return true;
        }
    }

    return false;
}
bool isValidEmail(string email) {
    size_t at = email.find('@');
    size_t dot = email.find('.', at);

    if (at == string::npos || dot == string::npos) {
        return false;
    }

    if (at == 0 || dot == at + 1 || dot == email.length() - 1) {
        return false;
    }

    return true;
}

// Load the latest saved membership information for an account.
void loadMembership(string email, User& currentUser) {

    vector<string> lines = readAllLines("memberships.txt");

    currentUser.membershipPlan = "None";
    currentUser.membershipStatus = "Inactive";

    for (int i = 0; i + 2 < lines.size(); i += 3) {

        if (lines[i] == email) {
            currentUser.membershipPlan = lines[i + 1];
            currentUser.membershipStatus = lines[i + 2];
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

    return !outputFile.fail();
}
// ==================== MEMBERSHIP PLANS ====================

class Membership {
public:

    void basicPlan() {
        setColor(GREEN);
        cout << "\n\n\n";
        centered ("===========  B A S I C  P L A N  -  $ 2 0  ===========");
        cout << "\n\n";
        setColor(WHITE);
        cout <<string(40, ' ') << "Includes:\n";
        cout <<string(45, ' ') << "- Access to gym equipment\n";
        cout <<string(45, ' ') << "- Locker rooms\n";
    }

    void standardPlan() {
        setColor(YELLOW);
        cout << "\n\n";
        centered ( "=========  S T A N D A R D  P L A N  -  $ 3 5  =========" );
        cout << "\n\n";
        setColor(WHITE);
        cout <<string(40, ' ') << "Includes:\n";
        cout <<string(45, ' ') << "- Access to gym equipment\n";
        cout <<string(45, ' ') << "- Locker rooms\n";
        cout <<string(45, ' ') << "- Group classes\n";
    }

    void premiumPlan() {
        setColor(PURPLE);
        cout << "\n\n";
        centered ("==========  P R E M I U M  P L A N  -  $ 5 0  ==========");
        cout << "\n\n";
        setColor(WHITE);
        cout <<string(40, ' ') << "Includes:\n";
        cout <<string(45, ' ') << "- Access to gym equipment\n";
        cout <<string(45, ' ') << "- Locker rooms\n";
        cout <<string(45, ' ') << "- Group classes\n";
        cout <<string(45, ' ') << "- Personal training sessions\n";
    }

    void vipPlan() {
        setColor(RED);
        cout << "\n\n";
        centered ( "============  V I P  P L A N  -  $ 1 0 0 ============" );
        cout << "\n\n";
        setColor(WHITE);
        cout <<string(40, ' ') << "Includes:\n";
        cout <<string(45, ' ') << "- Access to gym equipment\n";
        cout <<string(45, ' ') << "- Locker rooms\n";
        cout <<string(45, ' ') << "- Group classes\n";
        cout <<string(45, ' ') << "- Personal training sessions\n";
        cout <<string(45, ' ') << "- Exclusive member events\n";
    }
};

//PAYMENT AND BILLING SECTION////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void collectPayment(const string& planName, int price, bool& paid, string& method) {
    short choice;
    char confirm;
    paid = false;
    method = "";
    Membership plans;

    

    while (true) {
        if (planName == "Basic Plan") {bold();
        plans.basicPlan();             unbold();
    }
    else if (planName == "Standard Plan") {bold();
        plans.standardPlan();              unbold();
    }   
    else if (planName == "Premium Plan") {bold();
        plans.premiumPlan();              unbold();
    }
    else if (planName == "VIP Plan") {bold();
        plans.vipPlan();              unbold();
    }
        setHexColor("#ff7d51");
        
        cout << "\n\n";
        centered("===========  P A Y M E N T  ===========");
        cout << "\n\n";
        setColor(WHITE);

        cout << string(40, ' ') << "Plan: " << planName << endl;
        cout << string(45, ' ') << "Amount due: $" << price << endl << endl;
        cout <<string(45, ' ') << "Select payment method:\n";
        cout <<string(45, ' ') << "   [1] CASH\n";
        cout <<string(45, ' ') << "   [2] CREDIT / DEBIT\n";
        cout <<string(45, ' ') << "   [3] GCASH\n";
        cout <<string(45, ' ') << "   [4] CANCEL\n\n";
        cout <<string(45, ' ') << "ENTER YOUR CHOICES  "; bold();     setHexColor("#ff9572"); cout << " 〈 "; unbold();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            setHexColor("#3C3C3C");
            cout << "\n\n\n\nInvalid input. Please enter a number";
            loading (3);
            setColor(WHITE);
            system("cls");
            continue;
        }

        cin.ignore(10000, '\n');

        if (choice == 1) {
            method = "Cash";
        }
        else if (choice == 2) {
            method = "Credit/Debit Card";
        }
        else if (choice == 3) {
            method = "GCash";
        }
        else if (choice == 4) {
            setColor (RED);
            return;
        }
        else {
            setHexColor("#3C3C3C");
            cout << "\n\n\nInvalid payment choice. Please try again.\n";
            Sleep(700);
            system("cls");
            continue;
        }


        cout << "\n" <<string(45, ' ') << "Pay $" << price << " via " << method << "? (Y/N): ";
        cin >> confirm;
        cin.ignore(10000, '\n');

        
        if (confirm == 'Y' || confirm == 'y') {
            paid = true;
            break;
        }
        else if (confirm == 'N' || confirm == 'n') {
            method = "";
            return;
        }
        else {
            setHexColor("#3C3C3C");
            cout << "\nInvalid input. Please enter Y or N.\n";
            Sleep(600);
            system("cls");
        }

    }
}

//EDIT ACCOUNT INFORMATION SECTION////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void editAccountMenu(User& currentUser) {
    short Echoice;

    while (true) {

        system("cls");
        setHexColor("#36696c");
                        cout <<"You selected: Edit Account Information.\n\n\n";
        bold();     setHexColor("#ff9572");
        centered ( "============  E D I T  A C C O U N T  I N F O R M A T I O N  ============" );
        cout << "\n\n\n\n\n\n";
        unbold();
                setHexColor("#F2B27D");
        cout <<string(45, ' ') << "[1] Change Full Name\n\n";
                setHexColor("#D9C5AE");
        cout <<string(45, ' ') << "[2] Change Email\n\n";
                setHexColor("#E58B61");
        cout <<string(45, ' ') << "[3] Change Password\n\n";
                setHexColor("#E8DCCB");
        cout <<string(45, ' ') << "[4] Back to Dashboard\n\n\n\n\n\n";          setHexColor("#ff9572");bold(); 
        centered ( "=========================================================================" );unbold();
                setHexColor("#E5D5C8");
        cout << "\n\n" <<string(40, ' ') << "Enter your choice";   bold();     setHexColor("#ff9572"); cout << " 〈 "; unbold();

        if (!(cin >> Echoice)) {
            cin.clear();
            cin.ignore(10000, '\n');

            centered("Invalid choice. Please try again.");
            Sleep(1000);
            continue;
        }

        cin.ignore(10000, '\n');

        switch (Echoice) {

            case 1: {
                string newFullName;
                setColor (WHITE);
                cout << "\n Enter your new full name"; bold();     setHexColor("#ff9572"); cout << " 〈 "; unbold();
                getline(cin, newFullName);

                if (newFullName.empty()) {
                    cout << "\n Name cannot be empty.";
                    Sleep(1000);
                    break;
                }

                if (updateFullName(currentUser.email, newFullName)) {

                    currentUser.fullName = newFullName;

                    setColor(GREEN);
                    cout << "\nName updated successfully!";
                }
                else {
                    setColor(RED);
                    cout << "\nFailed to update name.";
                }

                setColor(WHITE);
                Sleep(1000);
                break;
            }

            case 2: {
                string newEmail;
                setColor(WHITE);
                cout << "\n Enter your Email"; bold();     setHexColor("#ff9572"); cout << " 〈 "; unbold();
                getline(cin, newEmail);

                if (newEmail.empty()) {
                    cout << "\n Email cannot be empty.";
                    Sleep(1000);
                    break;
                }
                if (!isValidEmail(newEmail)) {
                    setColor(RED);
                    cout << "\nInvalid email address.";
                    setColor(WHITE);
                    Sleep(1000);
                    break;
                }

                if (newEmail != currentUser.email && emailIsRegistered(newEmail)) {
                    cout << "\n Email is already registered.";
                    Sleep(1000);
                    break;
                }

                if (updateEmail(currentUser.email, newEmail)) {
                    currentUser.email = newEmail;
                    setColor(GREEN);
                    cout << "\n Email updated successfully!";
                }
                else {
                    setColor(RED);
                    cout << "\n Failed to update email.";
                }

                setColor(WHITE);
                Sleep(1000);
                break;
            }
            case 3: {
                string newPassword;
                setColor (WHITE);
                cout << "\n Enter your Password"; bold();     setHexColor("#ff9572"); cout << " 〈 "; unbold();
                getline(cin, newPassword);

                if (newPassword.empty()) {
                    cout << "\n Password cannot be empty.";
                    Sleep(1000);
                    break;
                }

                if (updatePassword(currentUser.email, newPassword)) {
                    currentUser.password = newPassword;
                    setColor(GREEN);
                    cout << "\nPassword updated successfully!";
                }
                else {
                    setColor(RED);
                    cout << "\nFailed to update password.";
                }

                setColor(WHITE);
                Sleep(1000);
                break;
            }
            case 4:
                return;

            default:

                centered("Invalid choice. Please try again.");
                Sleep(1000);
                break;
        }
    }
}

// RENEW MEMBERSHIP SECTION/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void renewMembership(User& currentUser) {

    setColor(CYAN);
    bold();
    centered("===============  R E N E W  M E M B E R S H I P  ===============");
    unbold();
    setColor(WHITE);

    if (currentUser.membershipPlan == "None") {
        cout << "\nPlease select a membership plan first.";
        Sleep(1000);
        return;
    }

    int price = 0;

    if (currentUser.membershipPlan == "Basic Plan")
        price = 20;
    else if (currentUser.membershipPlan == "Standard Plan")
        price = 35;
    else if (currentUser.membershipPlan == "Premium Plan")
        price = 50;
    else if (currentUser.membershipPlan == "VIP Plan")
        price = 100;

    if (price == 0) {
        cout << "\nInvalid membership plan.";
        return;
    }

    bool paid = false;
    string paidWith = "";
    string previousStatus = currentUser.membershipStatus;

    collectPayment(currentUser.membershipPlan, price, paid, paidWith);

    if (paid) {

        if (saveMembership(currentUser.email, currentUser.membershipPlan, "Active")) {

            currentUser.membershipStatus = "Active";

            setColor(GREEN);
            cout << "\n\nMembership renewed successfully!";
            cout << "\nPayment confirmed via " << paidWith;
            cout << ".";
        }
        else {
            currentUser.membershipStatus = previousStatus;

            setColor(RED);
            cout << "\nFailed to save membership information.";
        }

    }
    

    setColor(WHITE);
}
// FUNCTIONS TO MAKE THE CODE EASIER TO READ/////////////////////////////////////////////////////////////////
void membershipStatusColor (User& currentUser){
             if (currentUser.membershipStatus == "Active"){setColor(GREEN);}
        else if (currentUser.membershipStatus == "Inactive"){setColor(RED);}
}
void membershipPlanColor(string plan) {
    if (plan == "VIP Plan") {setColor(RED);}
    else if (plan == "Premium Plan") {setColor(PURPLE);}
    else if (plan == "Standard Plan") {setColor(YELLOW);}
    else if (plan == "Basic Plan") {setColor(GREEN);}
}
void membershipPlanColor(User& currentUser){
             if (currentUser.membershipPlan == "VIP Plan") {setColor(RED);}
        else if (currentUser.membershipPlan == "Premium Plan"){setColor(PURPLE);}
        else if (currentUser.membershipPlan == "Standard Plan"){setColor(YELLOW);}
        else if (currentUser.membershipPlan == "Basic Plan"){setColor(GREEN);}
}
// Main function to run the Gym Membership Management System////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {
    short choice;
    short choiceMenu;
    User currentUser; // Create a User object to store the current user's information
    Membership plans;

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // The main menu repeats after registration, login, or logout.
    while (true) {
        system("cls");

        LOGO();

        /*
          ███  ████  █████ █   █   █████ █████ █████ █   █ █████  ████  ████
         █   █ █   █ █      █ █    █       █     █   ██  █ █     █     █    
         █████ ████  ████    █     ████    █     █   █ █ █ ████   ███   ███ 
         █   █ █     █      █ █    █       █     █   █  ██ █         █     █
         █   █ █     █████ █   █   █     █████   █   █   █ █████ ████  █████
        */

        int spaces = 47; // Adjust horizontal position

        setHexColor("#D15B32");
        cout << "\n";
        bold();
        centered("W E L C O M E  T O  A P E X  F I T N E S S!");
        unbold();

        cout << "\n\n\n\n";

        setHexColor("#E58650");
        cout << endl << endl;
        cout << string(spaces, ' ') << "[1] REGISTER ACCOUNT" << endl << endl;

        setHexColor("#D15B32");
        cout << string(spaces, ' ') << "[2] LOG IN" << endl << endl;

        setHexColor("#99918A");
        cout << string(spaces, ' ') << "[3] EXIT PROGRAM" << endl << endl << endl;

        setHexColor("#E5D5C8");
        cout << string(spaces, ' ') << "ENTER YOUR CHOICE"; bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            setHexColor("#3C3C3C");
                cout << "\n\n\n\n" << string (40, ' ') <<"Invalid choice. Please try again";    
                loading(3);
                system("cls");
            continue;
        }

        cin.ignore(10000, '\n');

        bool loggedIn = false;

        // Handle registration and login choices.
        switch (choice) {
            case 1: {
            	int alreadyRegistered = 0;
                string confirmPassword;
                system("cls");
                cout <<endl;
                    setHexColor("#ff7d51");  bold();
                centered("WELCOME TO THE REGISTRATION!"); cout <<endl;
                    setHexColor("#3C3C3C");
                centered("Enter 0 to go back"); cout <<endl<<endl;
                    setColor(WHITE);           unbold();

                while (!loggedIn) {
					if (alreadyRegistered == 1) {
					cout <<endl;
                    setHexColor("#ff7d51");  bold();
                	centered("WELCOME TO THE REGISTRATION!"); cout <<endl;
                    setHexColor("#3C3C3C");
                centered("Enter 0 to go back"); cout <<endl<<endl;
                    setColor(WHITE);           unbold();
					}
                    cout << "\n";
                    cout << "   Full Name";                         bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();
                    getline(cin, currentUser.fullName);
                        if (currentUser.fullName == "0") {break;}
                        setColor(WHITE);

                        if (currentUser.fullName.empty()){
                        setColor(RED);
                        cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
                        << "All fields are required. Please try again";

                        loading(2);
                        setColor(WHITE);
                        alreadyRegistered = 1;
                        system("cls");
                        continue;
                        }
                    cout << "\n   Email";                                    bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();
                    getline(cin, currentUser.email);
                        if (currentUser.email == "0") {break;}
                        setColor(WHITE);
                        if (currentUser.email.empty()){ 
                        setColor (RED); 
                        cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
                        << "All fields are required. Please try again";
                        loading(2);                        
                        setColor(WHITE);

                        alreadyRegistered = 1;
                        system("cls");
                        continue;
                        }
                   
                    cout << "\n   Password";                        bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();
                    getline(cin, currentUser.password);
                    if (currentUser.password == "0") {break;}

                        if (currentUser.password.empty()){
                        setColor(RED);
                        cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
                        <<"All fields are required. Please try again";
                        loading(2);
                        setColor(WHITE);
                        alreadyRegistered = 1;
                        system("cls");
                        continue;
                        }
                   
                        setColor(WHITE);
                    cout << "\n   Confirm Password";                bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();
                    getline(cin, confirmPassword);

                    if (confirmPassword == "0") {break;}

                    if (currentUser.password != confirmPassword) {
                        setColor(RED);
                        cout << "\nPasswords do not match. Please try again.";
                        setColor(WHITE);
                        loading(2);
                        alreadyRegistered = 1;
                        system("cls");
                        continue;
                        }

                    cout << "\n";

                                        if (!isValidEmail(currentUser.email)) {
                        setColor(RED);
                        cout << "\nInvalid email address. Please try again.";
                        setColor(WHITE);
                        loading(2);
                        alreadyRegistered = 1;
                        system("cls");
                        continue;
                    }     

                    if (emailIsRegistered(currentUser.email)) {
                    	setColor (RED);
                        cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nThat email is already registered. Please try again";
                        alreadyRegistered = 1;
                        loading (3);
                        setColor (WHITE);
                        system ("cls");
                        continue;
                    }

                    ofstream usersFile("users.txt", ios::app);

                    if (!usersFile) {
                        cout << "\n" <<string(45, ' ') << "Could not save your information. Please try again later." << endl;
                        system ("cls");
                        break;
                    }

                    // Save account details as full name, email, and password on separate lines.
                    usersFile << currentUser.fullName << '\n'
                              << currentUser.email << '\n'
                              << currentUser.password << '\n';
                    usersFile.close();

                    if (!usersFile) {
                        cout << "\n" <<string(45, ' ') << "\n" <<string(45, ' ') << "Could not save your information. Please try again later." << endl;
                        system ("cls");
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
                // Log in
                system("cls");

                string email;
                string password;
                string savedFullName; // Variables to hold saved account information
                string savedEmail;
                string savedPassword;
                cout << "\n\n\n\n\n";
                setHexColor("#D15B32");  bold();
                centered("==================  L O G  I N  ==================");
                cout << endl;              unbold(); 
                setHexColor("#3C3C3C");   
                centered("Enter 0 to go back");     
                setColor(WHITE);
                cout <<"\n\n\n\n\n\n";
                     cout << string(30, ' ') << "Email";                 bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();  
    setHexColor("#ffa588");     getline(cin, email);       cout <<"\n\n";
                    if (currentUser.email == "0") {break;}
    setColor(WHITE); cout << string(30, ' ') << "Password";              bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();   
    setHexColor("#ffa588");     getline(cin, password);
                    if (currentUser.password == "0") {break;}

                if (email.empty() || password.empty()) {
                    setColor(RED);
                    cout << "All fields are required." << endl;
                    setColor(WHITE);
                    loading(2);
                    break;
                }
                
                ifstream usersFile("users.txt");
                if (!usersFile.is_open()) {
                    setColor(RED);
                    cout << "\nUnable to access account records.";
                    setColor(WHITE);
                    Sleep(1000);
                    break;
                }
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
                    setColor(GREEN);
                    cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n    Login successful.";
                    setColor(WHITE);
                    Sleep(700);
                } else {
                    setColor(RED);
                    cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n    Incorrect email or password." << endl;
                    setColor(WHITE);
                    Sleep(700);
                }

                break;
            }
        

            case 3:
                setHexColor("#545150");
                cout << "\n\n" << string(spaces - 5.5, ' ') << "You're exiting the program in ";
                countdown();
                system("cls");
                cout << "\n\n\n\n\n";   bold();
                LOGO();                 unbold();
                setColor(WHITE); cout << endl<<endl;
                centered("T H A N K  Y O U  F O R  V I S I T I N G  A P E X  F I T N E S S!"); cout <<endl<<endl;
                setHexColor("#ff7650"); bold();
                centered("R I S E  A B O V E  Y O U R  L I M I T S!!");
                unbold();

                return 0;
        
            default:
                setHexColor("#3C3C3C");
                cout << "\n\n\n\n" << string (40, ' ') <<"Invalid choice. Please try again";    
                loading(2);
                break;
        }

        // Keep showing the member dashboard until the user logs out.
        while (loggedIn) {

            system("cls"); // Clear the console screen for a fresh display of the member dashboard.

            MENU();

        /*
            █   █ █████ █   █ █   █
            ██ ██ █     ██  █ █   █
            █ █ █ ████  █ █ █ █   █
            █   █ █     █  ██ █   █
            █   █ █████ █   █  ███ 
        */
            setHexColor("#F2B27D");
            bold(); cout << endl;
            centered("W E L C O M E,  " + currentUser.fullName + " !");
            unbold();
            cout << "\n\n\n\n";

                setHexColor("#F2B27D");
                cout << string(spaces - 1, ' ') << "[1] MEMBERSHIP PLANS" << endl << endl;

                setHexColor("#D9C5AE");
                cout << string(spaces - 1, ' ') << "[2] MY ACCOUNT INFORMATION" << endl << endl;

                setHexColor("#E58B61");
                cout << string(spaces - 1, ' ') << "[3] EDIT ACCOUNT INFORMATION" << endl << endl;

                setHexColor("#E8DCCB");
                cout << string(spaces - 1, ' ') << "[4] RENEW MEMBERSHIP" << endl << endl;

                setHexColor("#A69B90");
                cout << string(spaces - 1, ' ') << "[5] LOGOUT" << endl << endl << endl << endl;

                setHexColor("#E5D5C8");
                cout << string(spaces - 1.5, ' ') << "ENTER YOUR CHOICE"; bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();

            if (!(cin >> choiceMenu)) {
                cin.clear();
                cin.ignore(10000, '\n');
                setColor (RED); 
                cout << "Invalid choice. Please try again." << endl;
                Sleep(600);
                continue;
            }

            cin.ignore(10000, '\n');

            switch (choiceMenu) {

                case 1: {
                    system("cls");

                    short plan;
                    bool paid = false;
                    string paidWith = "";
                    string newPlan = "";

                    string previousPlan = currentUser.membershipPlan;
                    string previousStatus = currentUser.membershipStatus;

                    while (true) {
                        system("cls");

                        setHexColor("#36696c");
                        cout <<"You selected: Membership Plans.";
                        cout << "\n\n\n\n";

                        bold();   setHexColor("#ff9572");
                        centered ( "===========  A V A I L A B L E  M E M B E R S H I P  P L A NS  ===========");
                        unbold();
                        setColor(GREEN);
                        cout << "\n\n\n\n\n" << string(spaces - 1, ' ') << "   [1] BASIC PLAN - $20";

                        setColor(YELLOW);
                        cout << "\n\n" << string(spaces - 1, ' ') << "   [2] STANDARD PLAN - $35";

                        setColor(PURPLE);
                        cout << "\n\n" << string(spaces - 1, ' ') << "   [3] PREMIUM PLAN - $50";

                        setColor(RED);
                        cout << "\n\n" << string(spaces - 1, ' ') << "   [4] VIP PLAN - $100";

                        setColor(WHITE);
                        cout << "\n\n" << string(spaces - 1, ' ') << "   [5] BACK TO DASHBOARD\n\n\n\n";
                        bold();   setHexColor("#ff9572");
                        centered ( "==========================================================================");
                        unbold();
                        setHexColor("#E5D5C8"); cout << "\n\n";
            cout <<string(45, ' ') << "CHOOSE A PLAN TO VIEW DETAILS";  bold(); setHexColor("#ff9572"); cout << " 〈 ";  unbold();

                        if (!(cin >> plan)) {
                            cin.clear();
                            cin.ignore(10000, '\n');

                            cout << "\nInvalid input. Please try again.";
                            Sleep(600);
                            system("cls");
                            continue;
                        }

                        cin.ignore(10000, '\n');

                        if (plan == 5) {
                            break;
                        }

                        paid = false;
                        paidWith = "";
                        newPlan = "";

                        if (plan == 1) {
                            system("cls");
                            newPlan = "Basic Plan";
                            collectPayment(newPlan, 20, paid, paidWith);

                        }
                        else if (plan == 2) {
                            system("cls");
                            newPlan = "Standard Plan";
                            collectPayment(newPlan, 35, paid, paidWith);

                        }
                        else if (plan == 3) {
                            system("cls");
                            newPlan = "Premium Plan";
                            collectPayment(newPlan, 50, paid, paidWith);

                        }
                        else if (plan == 4) {
                        system("cls");
                        newPlan = "VIP Plan";
                        collectPayment(newPlan, 100, paid, paidWith);
                        }

                        else {
                            system("cls");
                            setColor(RED);
                            cout << "\nInvalid plan selection.";
                            setColor(WHITE);
                            Sleep(600);
                            system("cls");
                            continue;
                        }

                        if (!paid) {
                            setColor(RED);
                            cout << "\n\n"<< "Payment cancelled. No plan was activated.";
                            setColor(WHITE);

                            cout << "\nReturning to Membership Plans";
                            for (int i = 0; i < 3; i++) {
                                Sleep(300);
                                cout << ".";
                            }
                            continue;
                        }

                        currentUser.membershipPlan = newPlan;
                        currentUser.membershipStatus = "Active";

                        if (saveMembership(currentUser.email,
                                           currentUser.membershipPlan,
                                           currentUser.membershipStatus)) {
                            setColor(GREEN);
                            cout << "\n Payment successful ";setColor(WHITE); 
                            cout<< " via " << paidWith << "!";
                            cout << "\n Your "; membershipPlanColor(newPlan); 
                            cout << newPlan;
                            setColor(WHITE);
                            cout << " is now active.";
                        }
                        else {
                            currentUser.membershipPlan = previousPlan;
                            currentUser.membershipStatus = previousStatus;

                            setColor(RED);
                            cout << "\nFailed to save membership information.";
                        }

                        setColor(WHITE);

                        cout <<string(45, ' ') << "Returning to the dashboard";
                        loading(2);
                        break;
                    }

                    break;
                }

                case 2:
                	
                    system("cls");
                    setHexColor("#36696c");
                        cout <<"You selected: My Account Information.";
                    bold(); setHexColor("#ff9572");
                    cout << "\n\n\n\n";
                    centered ("===========  A C C O U N T  I N F O R M A T I O N  =========== ");
                    unbold();

                    setColor(GRAY);
                    cout << "\n\n\n\n" <<string(34, ' ') <<   "Full Name:\t\t" << currentUser.fullName << endl;                     setColor(GRAY);
                    cout << "\n" <<string(34, ' ') <<           "Email:\t\t" << currentUser.email << endl;                          setColor(GRAY);
                    cout << "\n" <<string(34, ' ') <<   "Membership Plan:\t"; membershipPlanColor(currentUser);  cout << currentUser.membershipPlan << endl; setColor(GRAY);
                    cout << "\n" <<string(34, ' ') << "Membership Status:\t"; membershipStatusColor(currentUser); cout << currentUser.membershipStatus << "\n\n\n\n\n\n"; 

                    bold(); setHexColor("#ff9572");
                    centered ("============================================================== ");
                    unbold();
                    setColor(GRAY);
                    cout <<"\n\n\n";
                    centered("Press any key to return to the dashboard...");
                    cin.get();
                    break;

                case 3:

                    system("cls");
                    editAccountMenu(currentUser);
                    break;

                case 4:
                    system("cls");
                    renewMembership(currentUser);
                    Sleep(1000);
                    break;

                case 5:
                    system("cls");
                    
                    setHexColor("#4EFA30");
                    cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n" 
                    << string(54, ' ')
                    <<"Logging Out";

                    loading(3);

                    setColor(WHITE);
                    system("cls");

                    loggedIn = false;
                    break;

                default:
                    system("cls");
                    setColor(RED);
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