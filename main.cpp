
#include <iostream>
#include <string>

using namespace std;

#include "Library.h"

int main() 
{
    Library lib;
    lib.loadFromFile("data/library.txt");
    int choice;

    do 
    {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book by ID\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Display All Books\n";
        cout << "5. Update Book Quantity\n";
        cout << "6. Delete Book\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;        
      
        try  // as many funcion in case are returning exception
        {
            switch (choice) 
            {
                case 1: 
                {
                    int id, quantity;
                    string title, author;
                    cout << "Enter Book ID: "; 
                    cin >> id;
                    cin.ignore();
                    cout << "Enter Title: "; 
                    getline(cin, title);    // ⭐ REMOVES that leftover '\n'
                    cout << "Enter Author: "; 
                    getline(cin, author);
                    cout << "Enter Quantity: "; 
                    cin >> quantity;

                    Book book(id, title, author, quantity);
                    lib.addBook(book);
                    cout << "Book added successfully!\n";
                    break;
                }
                case 2: 
                {
                    int id;
                    cout << "Enter Book ID: "; cin >> id;
                    lib.searchByID(id);
                    break;
                }
                case 3: 
                {
                    string title;
                    cin.ignore();
                    cout << "Enter Title: "; getline(cin, title);
                    lib.searchByTitle(title);
                    break;
                }
                case 4:
                    lib.displayAll();
                    break;
                case 5: 
                {
                    int id, newQty;
                    cout << "Enter Book ID: "; cin >> id;
                    cout << "Enter new quantity: "; cin >> newQty;
                    lib.updateQuantity(id, newQty);
                    cout << "Quantity updated successfully!\n";
                    break;
                }
                case 6: 
                {
                    int id;
                    cout << "Enter Book ID to delete: "; cin >> id;
                    lib.deleteBook(id);
                    cout << "Book deleted successfully!\n";
                    break;
                }
                case 7:
                    lib.saveToFile("library.txt");
                    cout << "Data saved successfully. Goodbye!\n";                  
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        } 
        catch (const std::exception& e) 
        {
            cout << "Error: " << e.what() << endl;
            // Program continues — user can try again
        }
    } 
    while (choice != 7);

    return 0;
}