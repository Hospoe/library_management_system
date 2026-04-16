#include "../../include/library.h"

void clearScreen(void) {
    system("cls");
}

void waitForKey(void) {
    printf("\n   Appuyez sur une touche pour continuer...");
    getch();
}

void printHeader(const char* title) {
    clearScreen();
    printf("\n");
    printf("+--------------------------------------------------------+\n");
    printf("|                    %-40s |\n", title);
    printf("+--------------------------------------------------------+\n");
    printf("\n");
}

void logActivity(const char* action, const char* details) {
    FILE* log = fopen("data/history.log", "a");
    if (log) {
        time_t now = time(NULL);
        fprintf(log, "[%s] %s: %s\n", ctime(&now), action, details);
        fclose(log);
    }
}