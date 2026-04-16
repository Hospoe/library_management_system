#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// ============= STRUCTURES =============

// Structure Livre (pour liste doublement chaînée)
typedef struct Book {
    int id;
    char title[200];
    char author[100];
    char isbn[20];
    int year;
    char category[50];
    int quantity;
    int available;
    float rating;
    time_t added_date;
    struct Book* next;
    struct Book* prev;
} Book;

// Structure Utilisateur (pour arbre binaire)
typedef struct User {
    int id;
    char name[100];
    char email[100];
    char phone[20];
    int books_borrowed[10];
    int borrow_count;
    time_t registration_date;
    struct User* left;
    struct User* right;
} User;

// Structure Emprunt
typedef struct Loan {
    int book_id;
    int user_id;
    time_t borrow_date;
    time_t due_date;
    struct Loan* next;
} Loan;

// Structure File
typedef struct Queue {
    Loan* front;
    Loan* rear;
    int size;
} Queue;

// Structure principale
typedef struct Library {
    Book* books_head;
    User* users_root;
    Queue loan_queue;
    int book_count;
    int user_count;
    int loan_count;
} Library;

// ============= FONCTIONS LIVRES =============
Book* createBook(int id, const char* title, const char* author, const char* isbn, 
                  int year, const char* category, int quantity, float rating);
void addBookTail(Book** head, Book* book);
void addBookHead(Book** head, Book* book);
int removeBookById(Book** head, int id);
Book* searchBookById(Book* head, int id);
void displayAllBooks(Book* head);
void displayBooksReverse(Book* head);
void freeBooks(Book* head);

// ============= FONCTIONS UTILISATEURS =============
User* createUser(int id, const char* name, const char* email, const char* phone);
User* insertUser(User* root, User* user);
User* searchUser(User* root, int id);
void inorderUsers(User* root);
int treeHeight(User* root);
int countUsers(User* root);
void freeUsers(User* root);

// ============= FONCTIONS FILE =============
void initQueue(Queue* q);
void enqueue(Queue* q, int book_id, int user_id);
Loan* dequeue(Queue* q);
int isQueueEmpty(Queue* q);
void displayQueue(Queue* q);
void freeQueue(Queue* q);

// ============= FONCTIONS SAUVEGARDE =============
int saveLibrary(Library* lib, const char* filename);
int loadLibrary(Library* lib, const char* filename);
int exportToCSV(Book* head, const char* filename);

// ============= FONCTIONS STATISTIQUES =============
float calculateAverageRating(Book* head);
void topRatedBooks(Book* head, int n);
void statisticsByCategory(Book* head);

// ============= FONCTIONS UTILITAIRES =============
void clearScreen(void);
void waitForKey(void);
void printHeader(const char* title);
void logActivity(const char* action, const char* details);

#endif
