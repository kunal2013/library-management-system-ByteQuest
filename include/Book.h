#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book 
{
private:
    int id;
    std::string title;
    std::string author;
    int quantity;

public:
    // Parametrized Constructor
    Book(int id, const std::string& title, const std::string& author, int quantity)
        : id(id), title(title), author(author), quantity(quantity) {}

    // Getters
    int getID() const 
    { 
        return id; 
    }
    std::string getTitle() const 
    { 
        return title; 
    }
    std::string getAuthor() const 
    { 
        return author; 
    }
    int getQuantity() const 
    { 
        return quantity; 
    }

    // Setter
    void setQuantity(int q) 
    { 
        quantity = q; 
    }

    // Display
    void display() const 
    {
        std::cout << "ID: " << id 
                  << ", Title: " << title 
                  << ", Author: " << author 
                  << ", Quantity: " << quantity << std::endl;
    }
};

#endif // BOOK_H