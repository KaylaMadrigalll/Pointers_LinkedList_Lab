#include "Inventory.h"
#include <iostream>

// Constructor
Inventory::Inventory() : head(nullptr) {
    // Vector is automatically initialized as empty
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    // Delete all Book objects to prevent memory leaks
   Node* current = head;
    while (current != nullptr)
    {
        Node* nextNode = current->next;
        delete current->data;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)

    // Find the correct position to insert (alphabetical order by title)
    void Inventory::addBook(Book* bookPtr)
    {
        if (bookPtr == nullptr)
        {
            std::cout << "Error: Cannot add null boook pointer." << std::endl;
            return;
        }
        Node* newNode = new Node(bookPtr);

        if (head == nullptr || bookPtr->getTitle() < head->data->getTitle())
        {
            newNode->next = head;
            head = newNode;
            std::cout << "Book ' " << bookPtr->getTitle() << " ' added to inventory." << std::endl;
            return;
        }
        Node* current = head;
        while (current->next != nullptr && current->next->data->getTitle() < bookPtr->getTitle())
        {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory." << std::endl;
    }


// Display all books in the inventory

    
    void Inventory::displayAll() const {
        if (head == nullptr)
        {
            std::cout << "No books in inventory" << std::endl;
            return;
        }
        std::cout << "     Inventory Content     " << std::endl;
        std::cout << "Total books: " << getBookCount() << std::endl;

        Node* current = head;
        size_t index = 1;
        while (current != nullptr)
        {
            std::cout << "Book #" << index++ << std::endl;
            current->data->displayInfo();
            current = current->next;
        }
    std::cout << "\n";
}


// Remove a book by title
void Inventory::removeBook(const std::string& title) {
   if (head == nullptr)
   {
       std::cout << "Book '" << title << "' not found in inventory" << std::endl;
       return;
   }
        if (head->data->getTitle() == title)
        {
            std::cout << "Removing book... \" " << head->data->getTitle() << " \" " << std::endl;
            Node* target = head;
            head = head->next;
            delete target->data;
            delete target;
            return;
        }

        Node* current = head;
        while (current->next != nullptr && current->next->data->getTitle() != title)
        {
            current = current->next;
        }
        if (current->next == nullptr) {
            std::cout << "Book '" << title << "' not found in inventory." << std::endl;
            return;
        {
            std::cout << "Removing book: " << current->next->data->getTitle() << std::endl;
            Node* target = current->next;
            current->next = target->next;
            delete target->data;
            delete target;
        }

    } else {
        std::cout << "Book '" << title << "' not found in inventory.\n";
    }
}

// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    Node* current = head;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

bool Inventory::isEmpty() const {
    return head == nullptr;
}


// Search for a book by title
Book* Inventory::findBook(const std::string& title) const
  {
      Node* current = head;
      while (current != nullptr)
      {
          if (current->data->getTitle() == title)
          {
              return current->data;
          }
          current = current->next;
      }
      return nullptr;
  }


// Check if inventory is empty
