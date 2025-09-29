# Bank System (C++14 Console Application)

## Overview
A fully featured bank management system built as a **Console Application** in C++.  
It enables managing clients and users, performing essential banking operations (deposit, withdraw, transfer), with transaction logs, login history, and a flexible permissions system.

---

## Key Features

- **User Management:**  
  - Add, update, delete, and search for users.  
  - Flexible permissions system (clients management, transactions, user management, etc.).  
  - User login with login attempts tracking.

- **Client Management:**  
  - Add, update, delete, and search for clients.  
  - Manage bank accounts (account number, balance, PIN).  
  - Deposit, withdraw, and transfer operations between accounts.

- **Transaction Logs:**  
  - Record of money transfers between accounts.  
  - Record of user login activities.

- **Date & Time Utilities:**  
  - Calculate date differences, age calculation, print monthly and yearly calendars.

- **Text-based User Interface:**  
  - Multiple screens (main menu, user management, client management, banking operations, etc.).  
  - Easy navigation between menus.

---

## Important Files

- `clsUser.h` — User management, permissions, file save/load.  
- `clsBankClient.h` — Client management, banking operations, transfer logs.  
- Data files:  
  - `Users.text` — Users data  
  - `ClientsFile.text` — Clients data  
  - `TransferLog.text` — Transfer records  
  - `LoginRegister.text` — Login records  

---

## How to Run (Visual Studio 2022)

1. Open the project in Visual Studio 2022.  
2. Make sure the language standard is set to C++14:  
   **Project Properties** → **Configuration Properties > C/C++ > Language** → **C++ Language Standard** → **ISO C++14 Standard (/std:c++14)**  
3. Build the project via **Build > Build Solution** or by pressing **Ctrl+Shift+B**.  
4. Run the program through Visual Studio or from the output folder.  
   The program runs inside an interactive Console window.  

---

## Notes

- All data is stored in text files inside the project folder.  
- Passwords are encrypted using a simple method (stronger encryption is recommended for production).  
- This system is educational and suitable for training or study projects.  
- It can later be extended to support databases or graphical interfaces.  

---

## Quick Usage Example

1. When launched, the login screen appears.  
2. After logging in, you can manage users, clients, and perform banking operations through menus.  
3. All operations are automatically recorded in text logs.  

---

## License

This project is educational and open-source for use and further development.
