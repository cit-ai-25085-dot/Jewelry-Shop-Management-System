
# Jewelry Shop Management System

## Project Description
This is a simple C++ console application for managing a jewelry shop. It allows users to display jewelry items, search for products, sell items, and sort products by price.

## Project Objectives
- Practice Object-Oriented Programming using C++.
- Manage jewelry items using classes and objects.
- Apply important OOP concepts.
- Practice searching and sorting operations.

## Classes Used
1. Jewelry
2. GoldJewelry
3. SilverJewelry
4. Customer
5. JewelryShop

## OOP Concepts Used
- **Encapsulation:** Using private data members.
- **Constructors:** Initializing objects.
- **Destructors:** Managing object lifetime.
- **Inheritance:** GoldJewelry and SilverJewelry inherit from Jewelry.
- **Polymorphism:** Using virtual functions and overriding.
- **Function Overloading:** Searching by ID or name.
- **Composition:** The shop manages collections of jewelry items.
- **Exception Handling:** Handling invalid operations.
- **STL:** Using vector and sort algorithm.

## Main Features
- Display all jewelry items.
- Search for jewelry by ID.
- Search for jewelry by name.
- Sell jewelry and update quantity.
- Sort jewelry by price.
- Handle errors and invalid operations.

## Libraries Used
- iostream
- string
- vector
- algorithm
- stdexcept

## How to Compile and Run

Compile the program:

```bash
g++ -std=c++17 main.cpp -o jewelry_shop
```

Run the program:

```bash
./jewelry_shop
```

## Conclusion
This project demonstrates basic Object-Oriented Programming concepts through a simple jewelry shop management system developed using C++.
