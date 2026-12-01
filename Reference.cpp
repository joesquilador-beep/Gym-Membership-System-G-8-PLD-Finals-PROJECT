#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

struct Account {
    int id;
    std::string password;
    std::string fullName;
    std::string birthdate;
    std::string sex;
    std::string job;
};

std::vector<Account> loadAccounts(const std::string& filename) {
    std::vector<Account> accounts;
    std::ifstream in(filename);
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        Account acc;
        std::string idStr;

        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, acc.password, '|') &&
            std::getline(ss, acc.fullName, '|') &&
            std::getline(ss, acc.birthdate, '|') &&
            std::getline(ss, acc.sex, '|') &&
            std::getline(ss, acc.job)) {
            acc.id = std::stoi(idStr);
            accounts.push_back(acc);
        }
    }
    return accounts;
}

void saveAccounts(const std::string& filename, const std::vector<Account>& accounts) {
    std::ofstream out(filename);
    for (const auto& acc : accounts) {
        out << acc.id << "|" << acc.password << "|" << acc.fullName << "|"
            << acc.birthdate << "|" << acc.sex << "|" << acc.job << "\n";
    }
}

int generateUniqueId(const std::vector<Account>& accounts) {
    while (true) {
        int id = 100000 + (std::rand() % 900000);
        bool exists = false;
        for (const auto& acc : accounts) {
            if (acc.id == id) {
                exists = true;
                break;
            }
        }
        if (!exists) return id;
    }
}

void printAccount(const Account& acc) {
    std::cout << "\nID: " << acc.id
              << "\nFull Name: " << acc.fullName
              << "\nBirthdate: " << acc.birthdate
              << "\nSex: " << acc.sex
              << "\nJob: " << acc.job << "\n";
}

void editFields(Account& acc) {
    std::string input;

    std::cout << "New Full Name (Enter to keep '" << acc.fullName << "'): ";
    std::getline(std::cin, input);
    if (!input.empty()) acc.fullName = input;

    std::cout << "New Birthdate (Enter to keep '" << acc.birthdate << "'): ";
    std::getline(std::cin, input);
    if (!input.empty()) acc.birthdate = input;

    std::cout << "New Sex (Enter to keep '" << acc.sex << "'): ";
    std::getline(std::cin, input);
    if (!input.empty()) acc.sex = input;

    std::cout << "New Job (Enter to keep '" << acc.job << "'): ";
    std::getline(std::cin, input);
    if (!input.empty()) acc.job = input;

    std::cout << "New Password (Enter to keep current): ";
    std::getline(std::cin, input);
    if (!input.empty()) acc.password = input;
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    const std::string filename = "accounts.txt";
    const std::string adminPass = "YOUR_ADMIN_PASSWORD_HERE";
    std::vector<Account> accounts = loadAccounts(filename);

    int choice;
    while (true) {
        std::cout << "\n1. New Account"
                  << "\n2. Check Account (by ID or Name)"
                  << "\n3. Edit My Account"
                  << "\n4. Admin: View All Accounts"
                  << "\n5. Admin: Edit Any Account"
                  << "\n6. Exit\nChoice: ";
        if (!(std::cin >> choice)) break;
        std::cin.ignore();

        if (choice == 1) {
            Account acc;
            acc.id = generateUniqueId(accounts);
            std::cout << "Full Name: ";
            std::getline(std::cin, acc.fullName);
            std::cout << "Birthdate: ";
            std::getline(std::cin, acc.birthdate);
            std::cout << "Sex: ";
            std::getline(std::cin, acc.sex);
            std::cout << "Job: ";
            std::getline(std::cin, acc.job);
            std::cout << "Create Account Password: ";
            std::getline(std::cin, acc.password);

            accounts.push_back(acc);
            saveAccounts(filename, accounts);
            std::cout << "Saved! Your ID is: " << acc.id << "\n";
        } else if (choice == 2) {
            std::string query;
            std::cout << "Enter ID or Full Name: ";
            std::getline(std::cin, query);

            bool found = false;
            for (const auto& acc : accounts) {
                if (std::to_string(acc.id) == query || acc.fullName == query) {
                    printAccount(acc);
                    found = true;
                }
            }
            if (!found) std::cout << "Account not found.\n";
        } else if (choice == 3) {
            int targetId;
            std::string pass;
            std::cout << "Enter Account ID: ";
            if (!(std::cin >> targetId)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid ID.\n";
                continue;
            }
            std::cin.ignore();
            std::cout << "Enter Account Password: ";
            std::getline(std::cin, pass);

            bool edited = false;
            for (auto& acc : accounts) {
                if (acc.id == targetId) {
                    if (acc.password != pass) {
                        std::cout << "Wrong account password.\n";
                        edited = true;
                        break;
                    }
                    editFields(acc);
                    saveAccounts(filename, accounts);
                    std::cout << "Account updated.\n";
                    edited = true;
                    break;
                }
            }
            if (!edited) std::cout << "Account not found.\n";
        } else if (choice == 4) {
            std::string pass;
            std::cout << "Enter Admin Password: ";
            std::getline(std::cin, pass);

            if (pass != adminPass) {
                std::cout << "Wrong password.\n";
                continue;
            }

            if (accounts.empty()) {
                std::cout << "No accounts saved yet.\n";
            } else {
                for (const auto& acc : accounts) {
                    printAccount(acc);
                }
            }
        } else if (choice == 5) {
            std::string pass;
            std::cout << "Enter Admin Password: ";
            std::getline(std::cin, pass);

            if (pass != adminPass) {
                std::cout << "Wrong password.\n";
                continue;
            }

            int targetId;
            std::cout << "Enter Account ID to edit: ";
            if (!(std::cin >> targetId)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid ID.\n";
                continue;
            }
            std::cin.ignore();

            bool found = false;
            for (auto& acc : accounts) {
                if (acc.id == targetId) {
                    editFields(acc);
                    saveAccounts(filename, accounts);
                    std::cout << "Account updated by admin.\n";
                    found = true;
                    break;
                }
            }
            if (!found) std::cout << "Account not found.\n";
        } else if (choice == 6) {
            break;
        }
    }

    return 0;
}