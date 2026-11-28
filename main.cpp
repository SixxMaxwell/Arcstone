#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <vector>
#include<algorithm>
#include<limits>


using namespace std;

struct Order {
    int orderId;
    string stockSymbol;
    int quantity;
    int remainingQuantity;
    double price;
    bool isBuyOrder;
};

Order createOrder(int orderId, string stockSymbol, int quantity, double price, bool isBuyOrder) {
    Order newOrder;

    newOrder.orderId = orderId;
    newOrder.stockSymbol = stockSymbol;
    newOrder.quantity = quantity;
    newOrder.remainingQuantity = quantity;
    newOrder.price = price;
    newOrder.isBuyOrder = isBuyOrder;

    return newOrder;
}

void displayOrder(const Order& order) {
    cout << setfill('0') << setw(6) << order.orderId 
        << setfill(' ') << "|"
        << order.stockSymbol << "|"
        <<(order.isBuyOrder ? "Buy" : "Sell") << "|"
        <<order.remainingQuantity << "shares | $"
        << fixed << setprecision(2) << order.price
        << endl;

}

 void displayOrderBook( const vector<Order>& buyOrders, const vector<Order>& sellOrders) {
        
    cout << "\n==== ARCSTONE ORDER BOOK ====\n" << endl;

    cout << "\nBUY ORDERS:\n" << endl;

    for (const Order& order : buyOrders) {
        displayOrder(order);
    }

    cout << "\nSELL ORDERS: \n" << endl;

    for (const Order& order : sellOrders) {
        displayOrder(order);
    }
    }

    bool canMatch(const Order& buyOrder, const Order& sellOrder) {
        return buyOrder.isBuyOrder &&
        !sellOrder.isBuyOrder &&
        buyOrder.stockSymbol == sellOrder.stockSymbol &&
        buyOrder.price >= sellOrder.price &&
        buyOrder.remainingQuantity > 0 &&
        sellOrder.remainingQuantity >0;
    }
    void executeMatch(Order& buyOrder, Order& sellOrder) {
        if (!canMatch(buyOrder, sellOrder)) {
            cout << "Orders cannot be matched." << endl;
            return;
        }
        int matchedQuantity = min(buyOrder.remainingQuantity, sellOrder.remainingQuantity);

        buyOrder.remainingQuantity -= matchedQuantity;
        sellOrder.remainingQuantity -= matchedQuantity;

        cout<< "\n==== TRADE EXECUTED ====" << endl;
        cout << "Stock: " << buyOrder.stockSymbol << endl;
        cout << "Shares Matched: " << matchedQuantity << endl;
        cout << "Buy order remaining: " << buyOrder.remainingQuantity << endl;
        cout << "Sell order remaining: " << sellOrder.remainingQuantity << endl;
    }
    bool compareBuyOrders(const Order& a, const Order& b) {
        if (a.price != b.price) {
            return a.price > b.price;
        }
        return a.orderId < b.orderId;
    }
    bool compareSellOrders(const Order& a, const Order& b) {
        if (a.price != b.price) {
            return a.price < b.price;
        }
        return a.orderId < b.orderId;
    }
    void sortOrderBook(vector<Order>& buyOrders, vector<Order>& sellOrders) {
        sort(buyOrders.begin(), buyOrders.end(), compareBuyOrders);
        sort(sellOrders.begin(), sellOrders.end(), compareSellOrders);
    }

    void matchOrders(vector<Order>& buyOrders, vector<Order>& sellOrders) {
        sortOrderBook(buyOrders, sellOrders);

        while (!buyOrders.empty() && !sellOrders.empty()) {
            Order& buyOrder = buyOrders.front();
            Order& sellOrder = sellOrders.front();

            if (!canMatch(buyOrder, sellOrder)) {
                break;
            }
            executeMatch(buyOrder, sellOrder);
            bool buyFilled = (buyOrder.remainingQuantity == 0);
            bool sellFilled = (sellOrder.remainingQuantity == 0);

            if (buyFilled) {
                buyOrders.erase(buyOrders.begin());
            }
            if (sellFilled) {
                sellOrders.erase(sellOrders.begin());
            }
        }
    }

int main()
{
    cout << "Welcome to ARCSTONE!" << endl;
    bool running = true;

    double accountBalance = 5000.00;
    int sharesOwned = 0;

    vector<Order> buyOrders;
    vector<Order> sellOrders;

    int nextOrderId = 1;

    while (running) {


    cout << "1. Buy Shares" << endl;
    cout << "2. Sell Shares" << endl;
    cout << "3. View Account Balance" << endl;
    cout << "4. View Order Book" << endl;
    cout << "5. Run Matching Engine Demo" << endl;
    cout << "6. Exit" << endl;
    int menuChoice;
    cout << "Select an option (1-6):" << endl;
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

   if (menuChoice < 1 || menuChoice > 6) {
    cout << "Invalid option! Please select 1-6." << endl;
    continue;
   }

    int quantity = 10;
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

    double totalCost = quantity * stockPrice;
    if (totalCost <= accountBalance)
    { 
        cout << "you have enough funds!" << endl;
        accountBalance = accountBalance - totalCost;
        sharesOwned += quantity;
        
        Order buyOrder = createOrder(nextOrderId++, stockSymbol, quantity, stockPrice, true);
        buyOrders.push_back(buyOrder);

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

        Order sellOrder = createOrder(nextOrderId++, stockSymbol, sellQuantity, stockPrice, false);

        sellOrders.push_back(sellOrder);

        cout << "Sale completed. Remaining shares: " << sharesOwned << endl;
        cout << "Account Balance: $" << fixed << setprecision(2) << accountBalance << endl;
    }
}
else if (menuChoice == 3) 
{
    cout << "Current Account Balance: $ " << fixed << setprecision(2) << accountBalance << endl;
    cout << "Shares Owned: " << sharesOwned << endl;
}
else if (menuChoice == 4) {
    displayOrderBook(buyOrders, sellOrders);
}
else if(menuChoice == 5) {
    cout << "\n==== ARCSTONE MATCHING ENGINE DEMO ====\n" << endl;

    vector<Order> demoBuys;
    vector<Order> demoSells;

    demoBuys.push_back(createOrder(1, "AAPL", 10, 190.00, true));

    demoSells.push_back(createOrder(2, "AAPL", 4, 185.00, false));
    demoSells.push_back(createOrder(3, "AAPL", 3, 187.00, false));

    sortOrderBook(demoBuys, demoSells);

    cout << "\n==== INITIAL ORDER BOOK ====\n";
    displayOrderBook(demoBuys, demoSells);

    cout << "\n==== EXECUTING MATCHES ====\n" << endl;
    matchOrders(demoBuys, demoSells);

    cout << "\n==== REMAINING OPEN ORDERS ====\n" << endl;
    displayOrderBook(demoBuys, demoSells);
}
else if (menuChoice == 6) {
    cout << "Thank you for using ARCSTONE!" << endl;
    running = false;
}
}
    return 0;
}