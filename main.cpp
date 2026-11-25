#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

struct Order {
    int orderId;
    string stockSymbol;
    int quantity;
    double price;
    bool isBuyOrder;
};

int main()
{
    Order firstOrder;
    firstOrder.orderId = 1;
    firstOrder.stockSymbol = "AAPL";

    cout << "Welcome to Mini Trading Exchange!" << endl;
    bool running = true;

    double accountBalance = 5000.00;
    int sharesOwned = 0;

    while (running) {


    cout << "1. Buy Shares" << endl;
    cout << "2. Sell Shares" << endl;
    cout << "3. View Account Balance" << endl;
    cout << "4. Exit" << endl;
    int menuChoice;
    cout << "Select an option (1-4):" << endl;
   string  menuInput;
   if(!getline(cin, menuInput)) {
    break;
   }

   istringstream menuStream(menuInput);
   menuStream >> menuChoice;

   if (menuStream.fail() || !(menuStream >> ws).eof()) {
    cout << "Invalid input! Please enter a whole number." << endl;
    continue;
   }

   if (menuChoice < 1 || menuChoice > 4) {
    cout << "Invalid option! Please select 1-4." << endl;
    continue;
   }

    int quantity = 10;
    double price = 185.50;
    string stockSymbol = "AAPL";
    double stockPrice = 185.50;

    if (menuChoice == 1) {
    cout<< "How many shares would you like to purchase?" << endl;
    string userInput;
    getline(cin, userInput); 

    istringstream inputStream(userInput);
    inputStream >> quantity;
    if (inputStream.fail() || !(inputStream >> ws).eof())
    {
        cout << "Invalid input! Please enter a whole number." << endl;
        continue;
    }
    if (quantity <= 0)
    {
        cout << "Invalid quantity! Please enter a positive number." << endl;
        continue;
    }

    double totalCost = quantity * price;
    if (totalCost <= accountBalance)
    { 
        cout << "you have enough funds!" << endl;
        accountBalance = accountBalance - totalCost;
        sharesOwned += quantity;
        cout << "Remaining Balance: $" << fixed << setprecision(2) << accountBalance << endl;
        cout << "Shares Owned: " << sharesOwned << endl;
    }
    else
    {
        cout << "Insufficient funds!" << endl;
    }
    cout<< "Total Cost: $" << fixed << setprecision(2) << totalCost << endl;
}
else if (menuChoice == 2) {
    cout << "How many shares would you like to sell?" << endl;
    int sellQuantity;
    string userInput;
    getline(cin, userInput);

    istringstream inputStream(userInput);
    inputStream >> sellQuantity;
    
    if (inputStream.fail() || !(inputStream >> ws).eof())
    {
        cout << "Invalid input! Please enter a whole number." << endl;
        continue;
    }
    if (sellQuantity <= 0) {
        cout << "Invalid quantity! Please enter a positive number." << endl;
    }
    else if (sellQuantity > sharesOwned) {
        cout << "Insufficient shares to complete sale." << endl;
    }
    else {
        double saleProceeds = sellQuantity * stockPrice;
        accountBalance += saleProceeds;
        sharesOwned -= sellQuantity;
        cout << "Sale completed. Remaining shares: " << sharesOwned << endl;
    }
}
else if (menuChoice == 3) 
{
    cout << "Current Account Balance: $ " << fixed << setprecision(2) << accountBalance << endl;
    cout << "Shares Owned: " << sharesOwned << endl;
}
else if (menuChoice == 4) {
    cout << "Thank you for using The Trading Exchange!" << endl;
    running = false;
}
}
    return 0;
}