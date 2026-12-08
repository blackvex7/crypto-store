#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// Cryptocurrency conversion rates (1 USD to crypto)
constexpr double BITCOIN_RATE = 0.000027;
constexpr double ETHEREUM_RATE = 0.00042;
constexpr double LITECOIN_RATE = 0.010;
constexpr double CARDANO_RATE = 0.32;
constexpr double BINANCE_COIN_RATE = 0.0035;

// Wallet address validation constants
constexpr int WALLET_ADDRESS_LENGTH = 34;
constexpr char BITCOIN_ADDRESS_PREFIX_1 = '1';
constexpr char BITCOIN_ADDRESS_PREFIX_3 = '3';

// Function to display the main menu
void displayMenu() {
    cout << "\n========================================\n";
    cout << "       Welcome to Crypto Store!        \n";
    cout << "========================================\n";
    cout << "Choose a cryptocurrency to purchase:\n";
    cout << "  1. Bitcoin (BTC)\n";
    cout << "  2. Ethereum (ETH)\n";
    cout << "  3. Litecoin (LTC)\n";
    cout << "  4. Cardano (ADA)\n";
    cout << "  5. Binance Coin (BNB)\n";
    cout << "----------------------------------------\n";
}

// Function to get and validate the cryptocurrency choice
int getCryptoChoice() {
    int choice;
    while (true) {
        cout << "Enter your choice (1-5): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1 and 5.\n";
            continue;
        }
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice! Please select a valid cryptocurrency (1-5).\n";
            continue;
        }
        return choice;
    }
}

// Function to get and validate the USD amount
double getUsdAmount() {
    double amount;
    while (true) {
        cout << "Enter the amount of USD you want to spend: $";
        if (!(cin >> amount)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid number.\n";
            continue;
        }
        if (amount <= 0) {
            cout << "Invalid amount! Please enter a USD amount greater than 0.\n";
            continue;
        }
        return amount;
    }
}

// Function to calculate the cryptocurrency amount based on choice and USD amount
double calculateCryptoAmount(int cryptoChoice, double usdAmount) {
    switch (cryptoChoice) {
    case 1: return usdAmount * BITCOIN_RATE;
    case 2: return usdAmount * ETHEREUM_RATE;
    case 3: return usdAmount * LITECOIN_RATE;
    case 4: return usdAmount * CARDANO_RATE;
    case 5: return usdAmount * BINANCE_COIN_RATE;
    default: return 0.0;
    }
}

// Function to get the name of the cryptocurrency
string getCryptoName(int cryptoChoice) {
    switch (cryptoChoice) {
    case 1: return "Bitcoin (BTC)";
    case 2: return "Ethereum (ETH)";
    case 3: return "Litecoin (LTC)";
    case 4: return "Cardano (ADA)";
    case 5: return "Binance Coin (BNB)";
    default: return "Unknown";
    }
}

// Function to validate the wallet address
bool isValidWalletAddress(const string& address) {
    if (address.length() != WALLET_ADDRESS_LENGTH) {
        return false;
    }
    char firstChar = address[0];
    return firstChar == BITCOIN_ADDRESS_PREFIX_1 || firstChar == BITCOIN_ADDRESS_PREFIX_3;
}

// Function to get and validate the wallet address
string getWalletAddress() {
    string address;
    while (true) {
        cout << "Enter your wallet address (Example: 1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNa): ";
        cin >> address;

        if (!isValidWalletAddress(address)) {
            cout << "Invalid wallet address! Address must be 34 characters long "
                << "and start with '1' or '3'.\n";
            continue;
        }
        return address;
    }
}

// Function to ask if the user wants another transaction
bool askForAnotherTransaction() {
    char response;
    while (true) {
        cout << "\nWould you like to make another transaction? (Y/N): ";
        cin >> response;
        response = toupper(response);

        if (response == 'Y') return true;
        if (response == 'N') return false;

        cout << "Invalid input! Please enter 'Y' for yes or 'N' for no.\n";
    }
}

// Main function
int main() {
    cout << fixed << setprecision(6);

    do {
        displayMenu();

        int cryptoChoice = getCryptoChoice();
        double usdAmount = getUsdAmount();
        double cryptoAmount = calculateCryptoAmount(cryptoChoice, usdAmount);
        string cryptoName = getCryptoName(cryptoChoice);

        cout << "\n----------------------------------------\n";
        cout << "Transaction Summary:\n";
        cout << "  Cryptocurrency: " << cryptoName << "\n";
        cout << "  USD Spent: $" << fixed << setprecision(2) << usdAmount << "\n";
        cout << "  Crypto Amount: " << fixed << setprecision(6) << cryptoAmount << "\n";
        cout << "----------------------------------------\n";

        string walletAddress = getWalletAddress();

        cout << "\n✓ Transaction successful!\n";
        cout << "  " << cryptoAmount << " " << cryptoName
            << " has been sent to:\n";
        cout << "  " << walletAddress << "\n";

    } while (askForAnotherTransaction());

    cout << "\n========================================\n";
    cout << "  Thank you for using Crypto Store!    \n";
    cout << "========================================\n";

    return 0;
}