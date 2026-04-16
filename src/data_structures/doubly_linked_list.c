#include "../../include/library.h"

Book* createBook(int id, const char* title, const char* author, const char* isbn,
                  int year, const char* category, int quantity, float rating) {
    Book* newBook = (Book*)malloc(sizeof(Book));
    if (!newBook) return NULL;
    
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    strcpy(newBook->isbn, isbn);
    newBook->year = year;
    strcpy(newBook->category, category);
    newBook->quantity = quantity;
    newBook->available = quantity;
    newBook->rating = rating;
    newBook->added_date = time(NULL);
    newBook->next = NULL;
    newBook->prev = NULL;
    
    return newBook;
}

void addBookTail(Book** head, Book* book) {
    if (!*head) {
        *head = book;
        return;
    }
    
    Book* current = *head;
    while (current->next) {
        current = current->next;
    }
    current->next = book;
    book->prev = current;
}

void addBookHead(Book** head, Book* book) {
    if (!*head) {
        *head = book;
        return;
    }
    
    book->next = *head;
    (*head)->prev = book;
    *head = book;
}

int removeBookById(Book** head, int id) {
    Book* current = *head;
    
    while (current) {
        if (current->id == id) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                *head = current->next;
            }
            
            if (current->next) {
                current->next->prev = current->prev;
            }
            
            free(current);
            return 1;
        }
        current = current->next;
    }
    return 0;
}

Book* searchBookById(Book* head, int id) {
    Book* current = head;
    while (current) {
        if (current->id == id) return current;
        current = current->next;
    }
    return NULL;
}

void displayAllBooks(Book* head) {
    if (!head) {
        printf("   No books in library.\n");
        return;
    }
    
    Book* current = head;
    int count = 0;
    
    while (current) {
        count++;
        printf("\n   +---------------------------------------------------+\n");
        printf("   | ID: %-5d | Rating: %.1f/5.0                       |\n", 
               current->id, current->rating);
        printf("   | Title: %-42s|\n", current->title);
        printf("   | Author: %-40s|\n", current->author);
        printf("   | ISBN: %-13s | Year: %-4d | Category: %-10s|\n", 
               current->isbn, current->year, current->category);
        printf("   | Available: %d/%d                                     |\n", 
               current->available, current->quantity);
        printf("   +---------------------------------------------------+\n");
        current = current->next;
    }
    
    printf("\n   Total: %d books\n", count);
}

void displayBooksReverse(Book* head) {
    if (!head) {
        printf("   Aucun livre.\n");
        return;
    }
    
    Book* current = head;
    while (current->next) {
        current = current->next;
    }
    
    while (current) {
        printf("   %d. %s - %s\n", current->id, current->title, current->author);
        current = current->prev;
    }
}

void freeBooks(Book* head) {
    Book* current = head;
    while (current) {
        Book* next = current->next;
        free(current);
        current = next;
    }
}