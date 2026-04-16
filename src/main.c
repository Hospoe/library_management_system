#include "../include/library.h"

// Declarations
void showMainMenu(void);
void manageBooks(Library* lib);
void manageUsers(Library* lib);
void manageLoans(Library* lib);
void showStatistics(Library* lib);

int main() {
    Library lib = {0};
    initQueue(&lib.loan_queue);
    
    loadLibrary(&lib, "data/library.dat");
    
    int choice;
    do {
        showMainMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                manageBooks(&lib);
                break;
            case 2:
                manageUsers(&lib);
                break;
            case 3:
                manageLoans(&lib);
                break;
            case 4:
                showStatistics(&lib);
                break;
            case 5:
                printf("\n   Saving...\n");
                saveLibrary(&lib, "data/library.dat");
                printf("   Library saved successfully!\n");
                waitForKey();
                break;
            case 6:
                printf("\n   Goodbye!\n");
                break;
            default:
                printf("\n   Invalid choice!\n");
                waitForKey();
        }
    } while (choice != 6);
    
    freeBooks(lib.books_head);
    freeUsers(lib.users_root);
    freeQueue(&lib.loan_queue);
    
    return 0;
}

void showMainMenu(void) {
    clearScreen();
    printf("\n");
    printf("+--------------------------------------------------------+\n");
    printf("|              LIBRARY MANAGEMENT SYSTEM v2.0           |\n");
    printf("+--------------------------------------------------------+\n");
    printf("|                                                        |\n");
    printf("|   [1]  Books Management                               |\n");
    printf("|   [2]  Users Management                               |\n");
    printf("|   [3]  Loans Management                               |\n");
    printf("|   [4]  Statistics                                     |\n");
    printf("|   [5]  Backup                                         |\n");
    printf("|   [6]  Exit                                           |\n");
    printf("|                                                        |\n");
    printf("+--------------------------------------------------------+\n");
    printf("\n   Your choice: ");
}

void manageBooks(Library* lib) {
    int choice;
    do {
        printHeader("BOOK MANAGEMENT");
        printf("   1. Add Book\n");
        printf("   2. Delete Book\n");
        printf("   3. List All Books\n");
        printf("   4. List Reverse Order\n");
        printf("   5. Search Book\n");
        printf("   6. Top 10 Books\n");
        printf("   7. Back\n");
        printf("\n   Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int id, year, quantity;
                float rating;
                char title[200], author[100], isbn[20], category[50];
                
                printf("\n   Book ID: "); scanf("%d", &id);
                printf("   Title: "); scanf(" %[^\n]", title);
                printf("   Author: "); scanf(" %[^\n]", author);
                printf("   ISBN: "); scanf(" %[^\n]", isbn);
                printf("   Year: "); scanf("%d", &year);
                printf("   Category: "); scanf(" %[^\n]", category);
                printf("   Quantity: "); scanf("%d", &quantity);
                printf("   Rating (0-5): "); scanf("%f", &rating);
                
                Book* newBook = createBook(id, title, author, isbn, year, category, quantity, rating);
                if (newBook) {
                    addBookTail(&lib->books_head, newBook);
                    lib->book_count++;
                    printf("\n   Book added successfully!\n");
                    logActivity("ADD BOOK", title);
                }
                waitForKey();
                break;
            }
            case 2: {
                int id;
                printf("\n   Book ID to delete: ");
                scanf("%d", &id);
                if (removeBookById(&lib->books_head, id)) {
                    printf("\n   Book deleted!\n");
                    lib->book_count--;
                } else {
                    printf("\n   Book not found!\n");
                }
                waitForKey();
                break;
            }
            case 3:
                printHeader("ALL BOOKS");
                displayAllBooks(lib->books_head);
                waitForKey();
                break;
            case 4:
                printHeader("BOOKS IN REVERSE ORDER");
                displayBooksReverse(lib->books_head);
                waitForKey();
                break;
            case 5: {
                int id;
                printf("\n   Book ID: ");
                scanf("%d", &id);
                Book* found = searchBookById(lib->books_head, id);
                if (found) {
                    printf("\n   Book found!\n");
                    printf("   Title: %s\n", found->title);
                    printf("   Author: %s\n", found->author);
                } else {
                    printf("\n   Book not found!\n");
                }
                waitForKey();
                break;
            }
            case 6:
                printHeader("TOP RATED BOOKS");
                topRatedBooks(lib->books_head, 10);
                waitForKey();
                break;
        }
    } while (choice != 7);
}

void manageUsers(Library* lib) {
    int choice;
    do {
        printHeader("USER MANAGEMENT");
        printf("   1. Add User\n");
        printf("   2. List All Users\n");
        printf("   3. Search User\n");
        printf("   4. Back\n");
        printf("\n   Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int id;
                char name[100], email[100], phone[20];
                
                printf("\n   ID: "); scanf("%d", &id);
                printf("   Name: "); scanf(" %[^\n]", name);
                printf("   Email: "); scanf(" %[^\n]", email);
                printf("   Phone: "); scanf(" %[^\n]", phone);
                
                User* newUser = createUser(id, name, email, phone);
                lib->users_root = insertUser(lib->users_root, newUser);
                lib->user_count++;
                
                printf("\n   User added!\n");
                waitForKey();
                break;
            }
            case 2:
                printHeader("ALL USERS");
                printf("\n   %-5s | %-20s | %-25s | %-12s\n", 
                       "ID", "NAME", "EMAIL", "PHONE");
                printf("   --------------------------------------------------------------\n");
                inorderUsers(lib->users_root);
                waitForKey();
                break;
            case 3: {
                int id;
                printf("\n   User ID: ");
                scanf("%d", &id);
                User* found = searchUser(lib->users_root, id);
                if (found) {
                    printf("\n   User found!\n");
                    printf("   Name: %s\n", found->name);
                    printf("   Email: %s\n", found->email);
                } else {
                    printf("\n   User not found!\n");
                }
                waitForKey();
                break;
            }
        }
    } while (choice != 4);
}

void manageLoans(Library* lib) {
    int choice;
    do {
        printHeader("LOAN MANAGEMENT");
        printf("   1. New Loan\n");
        printf("   2. Process Loan\n");
        printf("   3. View Queue\n");
        printf("   4. Back\n");
        printf("\n   Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int book_id, user_id;
                printf("\n   Book ID: ");
                scanf("%d", &book_id);
                printf("   User ID: ");
                scanf("%d", &user_id);
                
                Book* book = searchBookById(lib->books_head, book_id);
                User* user = searchUser(lib->users_root, user_id);
                
                if (!book) {
                    printf("\n   Book not found!\n");
                } else if (book->available <= 0) {
                    printf("\n   Book unavailable, added to queue.\n");
                    enqueue(&lib->loan_queue, book_id, user_id);
                } else if (!user) {
                    printf("\n   User not found!\n");
                } else {
                    book->available--;
                    printf("\n   Loan completed! Due date: +14 days\n");
                }
                waitForKey();
                break;
            }
            case 2: {
                Loan* loan = dequeue(&lib->loan_queue);
                if (loan) {
                    Book* book = searchBookById(lib->books_head, loan->book_id);
                    if (book && book->available > 0) {
                        book->available--;
                        printf("\n   Loan processed for book ID: %d\n", loan->book_id);
                    }
                    free(loan);
                } else {
                    printf("\n   No pending loans.\n");
                }
                waitForKey();
                break;
            }
            case 3:
                printHeader("WAITING QUEUE");
                displayQueue(&lib->loan_queue);
                waitForKey();
                break;
        }
    } while (choice != 4);
}

void showStatistics(Library* lib) {
    printHeader("STATISTICS");
    
    printf("   LIBRARY SUMMARY:\n\n");
    printf("   Total Books: %d\n", lib->book_count);
    printf("   Total Users: %d\n", lib->user_count);
    printf("   Pending Loans: %d\n", lib->loan_queue.size);
    printf("   User Tree Height: %d\n", treeHeight(lib->users_root));
    printf("   Average Book Rating: %.2f/5.0\n", calculateAverageRating(lib->books_head));
    
    statisticsByCategory(lib->books_head);
    
    printf("\n   Export to CSV? (y/n): ");
    char answer;
    scanf(" %c", &answer);
    if (answer == 'y' || answer == 'Y') {
        if (exportToCSV(lib->books_head, "data/report.csv")) {
            printf("\n   Report exported to data/report.csv\n");
        }
    }
    
    waitForKey();
}