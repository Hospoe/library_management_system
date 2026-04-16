#include "../../include/library.h"

void initQueue(Queue* q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

void enqueue(Queue* q, int book_id, int user_id) {
    Loan* newLoan = (Loan*)malloc(sizeof(Loan));
    if (!newLoan) return;
    
    newLoan->book_id = book_id;
    newLoan->user_id = user_id;
    newLoan->borrow_date = time(NULL);
    newLoan->due_date = time(NULL) + (14 * 24 * 3600);
    newLoan->next = NULL;
    
    if (!q->rear) {
        q->front = q->rear = newLoan;
    } else {
        q->rear->next = newLoan;
        q->rear = newLoan;
    }
    q->size++;
}

Loan* dequeue(Queue* q) {
    if (!q->front) return NULL;
    
    Loan* loan = q->front;
    q->front = loan->next;
    
    if (!q->front) {
        q->rear = NULL;
    }
    
    q->size--;
    return loan;
}

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void displayQueue(Queue* q) {
    if (isQueueEmpty(q)) {
        printf("   Aucun emprunt en attente.\n");
        return;
    }
    
    Loan* current = q->front;
    int count = 1;
    
    while (current) {
        printf("   %d. Livre ID: %d → Utilisateur ID: %d\n", 
               count++, current->book_id, current->user_id);
        current = current->next;
    }
    printf("   Total en attente: %d\n", q->size);
}

void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) {
        Loan* loan = dequeue(q);
        free(loan);
    }
}