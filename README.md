# Sale System

A console-based sales management system developed in **C++** as part of a programming project. The application provides basic inventory, customer, and sales management functionalities while demonstrating fundamental programming concepts, object-oriented programming, and file handling.

## Screenshots

<img width="242" height="202" alt="Login" src="https://github.com/user-attachments/assets/de5bf44c-63aa-4f34-9882-82657a8d99ce" />

<img width="283" height="218" alt="Main Menu" src="https://github.com/user-attachments/assets/271aa404-5857-4e10-99af-72204015f9d0" />

<img width="286" height="215" alt="Sales Menu" src="https://github.com/user-attachments/assets/3d8e32a3-4fb2-405f-97b5-a9bec11baa53" />

<img width="321" height="451" alt="Report" src="https://github.com/user-attachments/assets/0bdef27e-5d26-4ddd-ba07-cc4826f0dddb" />

## Features

* User authentication
* Product inventory management
* Customer management
* Sales transaction processing
* Sales reporting
* Persistent data storage using binary files
* Automatic database initialization on first launch
* Console-based user interface

## Tech Stack

* C++
* Standard Template Library (STL)
* File I/O (Binary Files)

## Project Structure

```text
SaleSystem_cppProj/
├── src/
├── include/
├── build/            # Generated after compilation
├── build.bat         # Build and run script
├── README.md
└── .gitignore
```

> The `Database` directory and all required data files are automatically created when the application is launched for the first time.

## Getting Started

Clone the repository:

```bash
git clone https://github.com/NattiiZ/SaleSystem_cppProj.git
```

Build and run using the provided script:

```bash
build.bat
```

Or compile manually:

```bash
g++ src/*.cpp -Iinclude -o build/SaleSystem.exe
```

Run:

```bash
./build/SaleSystem.exe
```

## Purpose

This project was developed for the **Computer Programming** course to practice object-oriented programming, file handling, data management, and implementing a simple sales management system using C++.

## Author

**Nattawut Prasong**

*C++ Project • Academic Year 2023, Semester 1*
