#include "../../include/library.h"

float calculateAverageRating(Book* head) {
    if (!head) return 0;
    
    float sum = 0;
    int count = 0;
    Book* current = head;
    
    while (current) {
        sum += current->rating;
        count++;
        current = current->next;
    }
    
    return sum / count;
}

static void swapBooks(Book** a, Book** b) {
    Book* temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(Book** arr, int low, int high) {
    float pivot = arr[high]->rating;
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j]->rating > pivot) {
            i++;
            swapBooks(&arr[i], &arr[j]);
        }
    }
    swapBooks(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quickSort(Book** arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void topRatedBooks(Book* head, int n) {
    if (!head) return;
    
    int count = 0;
    Book* current = head;
    while (current) {
        count++;
        current = current->next;
    }
    
    Book** books = (Book**)malloc(sizeof(Book*) * count);
    current = head;
    for (int i = 0; i < count; i++) {
        books[i] = current;
        current = current->next;
    }
    
    quickSort(books, 0, count - 1);
    
    printf("\n   ⭐ TOP %d LIVRES LES MIEUX NOTES:\n", n);
    for (int i = 0; i < n && i < count; i++) {
        printf("   %d. %s - %.1f/5.0 %s\n", 
               i + 1, books[i]->title, books[i]->rating,
               books[i]->rating >= 4.5 ? "🏆" : "");
    }
    
    free(books);
}

void statisticsByCategory(Book* head) {
    if (!head) return;
    
    int fiction = 0, science = 0, history = 0, other = 0;
    Book* current = head;
    
    while (current) {
        if (strcmp(current->category, "Fiction") == 0) fiction++;
        else if (strcmp(current->category, "Science") == 0) science++;
        else if (strcmp(current->category, "History") == 0) history++;
        else other++;
        current = current->next;
    }
    
    printf("\n   📊 STATISTIQUES PAR CATEGORIE:\n");
    printf("   Fiction: %d livres\n", fiction);
    printf("   Science: %d livres\n", science);
    printf("   History: %d livres\n", history);
    printf("   Autres: %d livres\n", other);
}