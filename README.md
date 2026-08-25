# 🏦 Bank and ATM Management System (C++)

A comprehensive, console-based banking and ATM management system developed in **C++**. Both the Bank management module and the ATM interface operate seamlessly on a shared data storage to simulate real-world banking operations, transactions, and account records.

---

## 📌 Features

### 🏢 Bank Management System
* **Client Management:** Add, update, delete, and search for client accounts.
* **Account Records:** Display all clients with formatted balance and identity details.
* **Transaction Operations:** Deposit, withdraw, and manage account balances securely.
* **Data Persistence:** Store and retrieve client data using file handling.

### 🏧 ATM System
* **Secure Login:** Account verification via account number and PIN code.
* **Balance Inquiry:** Check current account balance instantly.
* **Quick & Custom Withdrawals:** Support for predefined and custom withdrawal amounts.
* **Deposits:** Direct balance updates through cash deposits.

---

## 🛠️ Built With

* **Language:** C++ (C++11 or higher)
* **Paradigm:** Object-Oriented Programming (OOP) / Modular Programming
* **Storage:** File Handling (Text files / File streams)

---

## 🚀 How to Run

### Prerequisites
Make sure you have a C++ compiler installed (e.g., `g++` via MinGW or GCC).

### 1. Clone the repository
```bash
git clone https://github.com/saifeldin-eng/Bank_And_ATM_System_Cpp_Project.git
cd Bank_And_ATM_System_Cpp_Project

```

### 2. Compile the files

To compile the Bank System:

```bash
g++ -o BankSystem Bank_System/Bank_System.cpp

```

To compile the ATM System:

```bash
g++ -o ATMSystem Bank_System/ATM_System.cpp

```

### 3. Run the executable

* **On Windows:**

```cmd
BankSystem.exe
# or
ATMSystem.exe

```

* **On Linux / macOS:**

```bash
./BankSystem
# or
./ATMSystem

```

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](https://www.google.com/search?q=LICENSE) file for details.
