#include "../../include/library.h"

int saveLibrary(Library* lib, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) return 0;
    
    fwrite(&lib->book_count, sizeof(int), 1, file);
    
    Book* current = lib->books_head;
    while (current) {
        fwrite(current, sizeof(Book), 1, file);
        current = current->next;
    }
    
    int marker = -1;
    fwrite(&marker, sizeof(int), 1, file);
    
    fclose(file);
    logActivity("SAUVEGARDE", "Bibliotheque sauvegardee");
    return 1;
}

int loadLibrary(Library* lib, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) return 0;
    
    int count;
    fread(&count, sizeof(int), 1, file);
    
    for (int i = 0; i < count; i++) {
        Book* temp = (Book*)malloc(sizeof(Book));
        if (fread(temp, sizeof(Book), 1, file) == 1) {
            temp->next = temp->prev = NULL;
            addBookTail(&lib->books_head, temp);
            lib->book_count++;
        } else {
            free(temp);
            break;
        }
    }
    
    fclose(file);
    logActivity("CHARGEMENT", "Bibliotheque chargee");
    return 1;
}

int exportToCSV(Book* head, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) return 0;
    
    fprintf(file, "ID,Titre,Auteur,ISBN,Annee,Categorie,Quantite,Disponible,Note\n");
    
    Book* current = head;
    while (current) {
        fprintf(file, "%d,%s,%s,%s,%d,%s,%d,%d,%.1f\n",
                current->id, current->title, current->author,
                current->isbn, current->year, current->category,
                current->quantity, current->available, current->rating);
        current = current->next;
    }
    
    fclose(file);
    return 1;
}