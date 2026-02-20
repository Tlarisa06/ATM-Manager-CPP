# ATM-Management-System

This C++ project simulates the internal operations of an **ATM (Automated Teller Machine)**, focusing on managing cash reserves and recording detailed transaction histories. The project utilizes custom data structures like linked lists and sets to efficiently organize financial data.

---

## Key Features

* **Balance Management**: Allows operators to add banknotes with specific values and frequencies to the ATM's inventory.
* **Transaction Processing**:
    * Verifies fund availability before approving a withdrawal.
    * **Cash Dispensing Algorithm**: Implements a greedy strategy to fulfill the requested amount using available banknote denominations.
    * Automatically updates the banknote stock after every successful transaction.
* **History and Sorting**:
    * Maintains a comprehensive history of all transactions, including ID, amount, date, and the specific banknotes dispensed.
    * Provides functionality to sort transactions by **date**, **total sum**, or the **number of banknotes** used.
* **Validation and Security**: Prevents duplicate transactions and reports errors when funds are insufficient for a request.

---

## Project Architecture

The system is built using a hierarchy of generic containers and classes:



| Component | Responsibility |
| :--- | :--- |
| **ATM** | The core class coordinating the cash collection and the transaction history. |
| **Transaction** | Models a withdrawal, including the amount released, the date, and the banknotes used. |
| **Collection<E>** | A template container based on a singly linked list for managing (value, frequency) pairs. |
| **Multime<E>** | A data structure that stores unique elements, ordered based on a custom comparator. |
| **Node<E>** | The fundamental building block for the linked-list-based data structures. |

---

## Usage

The application runs in the console and offers the following menu options:

1. **Display Balance**: View current banknote values and their available quantities.
2. **Add Transaction**: Withdraw a specific sum of money on a chosen date.
3. **Display All Transactions**: View the complete history of all operations performed.
4. **Add Banknotes**: Replenish the ATM with fresh cash reserves.
5. **Sorting Options**: Three different ways to organize the transaction history (by date, amount, or banknote count).
0. **Exit**: Securely close the program.

---

## Technical Specifications

### Memory Management
The project implements manual memory management for its dynamic structures:
* The `Transaction` class manages a dynamically allocated array for utilized banknotes and ensures proper cleanup in the destructor.
* The `Collection` and `Multime` classes include `destroy()` methods to free all nodes in the linked lists upon program termination or reassignment.

### Sorting Logic
Sorting does not destructively modify the original order. Instead, it utilizes the `Multime` structure which, upon adding elements, automatically places them in the correct position based on a provided comparator (`cmpData`, `cmpSuma`, or `cmpLen`).
