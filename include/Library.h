
#ifndef LIBRARY_H
#define LIBRARY_H

#include <unordered_map>
#include <string>
#include <iostream>
#include <stdexcept>
#include <memory>
#include <fstream>
#include <sstream>

#include "Book.h"

class BookNotFoundException : public std::runtime_error 
{
public:
    BookNotFoundException(const std::string& msg) : std::runtime_error(msg) {}
};

class DuplicateBookException : public std::runtime_error 
{
public:
    DuplicateBookException(const std::string& msg) : std::runtime_error(msg) {}
};

class Library 
{
private:
    std::unordered_map<int, std::unique_ptr<Book>> books;     // changed to smart pointers, will create a default Pointer to Book

    Book* getBook(int id) 
    {
        auto it = books.find(id);
        return (it != books.end()) ? it->second.get() : nullptr;  // get is to make second pointer to match return type
    }

public:
    void addBook(const Book& book) 
    {
        if (books.find(book.getID()) != books.end()) 
        {
            throw DuplicateBookException("Book with this ID already exists.");
        }
        unique_ptr<Book> ptr = std::make_unique<Book>(book);
        books[book.getID()] = std::move(ptr);
    }

    void searchByID(int id) const 
    {
        auto it = books.find(id);
        if (it != books.end()) 
            it->second->display();
        else 
            std::cout << "Book with ID " << id << " not found." << std::endl;        
    }

    void searchByTitle(const std::string& title) const 
    {
        bool found = false;
        for (const auto& pair : books) 
        {
            if (pair.second->getTitle().find(title) != std::string::npos)   // Displays ALL books whose title contains the given substring (partial match)
            {
                pair.second->display();
                found = true;
            }
        }
        if (!found) 
            std::cout << "No books found with title containing: " << title << std::endl;
    }

    void displayAll() const 
    {
        if (books.empty()) 
        {
            std::cout << "Library is empty." << std::endl;
            return;
        }
        for (const auto& pair : books) 
            pair.second->display();
    }

    void updateQuantity(int id, int newQuantity) 
    {
        if (newQuantity < 0) 
            throw std::invalid_argument("Quantity cannot be negative.");

        Book* book = getBook(id);
        if (!book) 
            throw BookNotFoundException("Book not found for update.");
        
        book->setQuantity(newQuantity);
    }

    void deleteBook(int id) 
    {
        if (books.erase(id) == 0) 
            throw BookNotFoundException("Book not found for deletion.");
    }

    // New: File handling to persist data
    void saveToFile(const std::string& filename) const 
    {
        ofstream file(filename);
        if (!file) 
            throw std::runtime_error("Cannot open file for saving.");
        
        for (const auto& pair : books) 
        {
            const Book& b = *pair.second;
            file << b.getID() << "," << b.getTitle() << "," << b.getAuthor() << "," << b.getQuantity() << std::endl;
        }
        file.close();
    }

    void loadFromFile(const std::string& filename) 
    {
        std::ifstream file(filename);
        if (!file) 
        {
            return;  // No file, start empty
        }
        books.clear();
        std::string line;
        while (std::getline(file, line)) 
        {
            std::istringstream iss(line);
            std::string token;
            std::getline(iss, token, ',');
            int id = std::stoi(token);
            std::string title, author;
            std::getline(iss, title, ',');
            std::getline(iss, author, ',');
            std::getline(iss, token, ',');
            int qty = std::stoi(token);
            unique_ptr<Book> ptr = std::make_unique<Book>(id, title, author, qty);
            books[id] = std::move(ptr);
        }
        file.close();
    }
};

#endif // LIBRARY_H