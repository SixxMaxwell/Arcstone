
# ARCSTONE
### C++ Trading Exchange & Order Matching Engine

Arcstone is a command-line trading exchange prototype developed in C++ to explore financial market infrastructure, order management, and algorithmic trade matching.

The project combines a basic stock-trading simulator with a separate order-matching engine demonstration.

## Project Overview

Arcstone demonstrates several core concepts used in electronic trading systems:

- Buy and sell order creation
- Account balance and share tracking
- Order book visualization
- Price-time priority sorting
- Automatic matching of compatible orders
- Partial order fills
- Input validation and error handling

The matching engine prioritizes higher-priced buy orders and lower-priced sell orders. When orders share the same price, their sequential order IDs determine priority.

The current implementation is an educational prototype. The matching-engine demonstration is separate from the account-based trading simulator, and features such as execution-price calculation, multi-symbol order management, and integrated trade settlement remain future improvements.

## Technical Architecture

Arcstone is developed in C++ using the Standard Template Library (STL).

### Core Components

**Order Structure**
- Stores order ID, stock symbol, quantity, price, and order side.
- Tracks remaining quantities to support partial fills.

**Order Management**
- `createOrder()` creates and initializes orders.
- `displayOrder()` displays individual order information.
- `displayOrderBook()` displays buy and sell order records.

**Matching Engine**
- `canMatch()` validates order compatibility.
- `executeMatch()` calculates matched quantities and updates orders.
- `compareBuyOrders()` prioritizes the highest bids.
- `compareSellOrders()` prioritizes the lowest asks.
- `sortOrderBook()` applies price-time priority.
- `matchOrders()` processes compatible orders and removes completed orders.

### Technologies Used

- C++
- C++ Standard Template Library (STL)
- `std::vector` for order storage
- `std::sort` for order prioritization
- Git and GitHub for version control

## Getting Started

### Prerequisites

- A C++ compiler supporting C++11 or newer
- A terminal or command-line interface

### Installation

Clone the repository:

```bash
git clone https://github.com/SixxMAxwell/Mini-Trading-Exchange.git
```

Navigate to the project directory:

```bash
cd Mini-Trading-Exchange
```

Compile the source code:

```bash
g++ -std=c++11 main.cpp -o arcstone
```

Run the application on Linux or WSL:

```bash
./arcstone
```

### Main Menu

1. Buy Shares
2. Sell Shares
3. View Account Balance
4. View Order Book
5. Run Matching Engine Demo
6. Exit

Select option 5 to view a demonstration of automatic order matching and partial fills.

## Matching Engine Demonstration

Arcstone includes an interactive demonstration of automatic order matching using price-time priority.

### Example Scenario

The demonstration begins with three AAPL orders:

| Order ID | Side | Quantity | Limit Price |
|----------|------|----------|-------------|
| 000001 | Buy | 10 shares | $190.00 |
| 000002 | Sell | 4 shares | $185.00 |
| 000003 | Sell | 3 shares | $187.00 |

### Matching Results

The matching engine processes the lowest-priced sell order first.

**First Match**
- Shares matched: 4
- Buy order remaining: 6
- Sell order remaining: 0

**Second Match**
- Shares matched: 3
- Buy order remaining: 3
- Sell order remaining: 0

### Final Order Book

```text
===== ARCSTONE ORDER BOOK =====

BUY ORDERS:
000001|AAPL|Buy|3shares | $190.00

SELL ORDERS:
```

The example demonstrates consecutive matches, partial fills, and removal of fully filled orders.

The remaining buy order retains three unmatched shares.

## Testing

The following functionality has been manually tested:

- Buy and sell transaction calculations
- Account balance and share tracking
- Order creation and display
- Compatible and incompatible order prices
- Buy-order price priority
- Buy-order time priority
- Sell-order price priority
- Sell-order time priority
- Partial-fill quantity calculations
- Multiple consecutive matches
- Remaining open-order display
- Menu navigation and program exit

## Future Improvements

Planned enhancements include:

- Execution-price determination and trade records
- Integration of matching results with account balances
- Support for multiple stock symbols in the matching engine
- Persistent order storage
- Automated unit tests
- A graphical trading dashboard

## Project Status

Arcstone is an educational C++ prototype with a functional command-line trading simulator and a separately demonstrated order-matching engine.

It is not connected to a live financial exchange and does not execute real securities transactions.
