#include "../../include/library.h"

User* createUser(int id, const char* name, const char* email, const char* phone) {
    User* newUser = (User*)malloc(sizeof(User));
    if (!newUser) return NULL;
    
    newUser->id = id;
    strcpy(newUser->name, name);
    strcpy(newUser->email, email);
    strcpy(newUser->phone, phone);
    newUser->borrow_count = 0;
    newUser->registration_date = time(NULL);
    newUser->left = NULL;
    newUser->right = NULL;
    
    for (int i = 0; i < 10; i++) {
        newUser->books_borrowed[i] = -1;
    }
    
    return newUser;
}

User* insertUser(User* root, User* user) {
    if (!root) return user;
    
    if (user->id < root->id) {
        root->left = insertUser(root->left, user);
    } else if (user->id > root->id) {
        root->right = insertUser(root->right, user);
    }
    
    return root;
}

User* searchUser(User* root, int id) {
    if (!root || root->id == id) return root;
    
    if (id < root->id) {
        return searchUser(root->left, id);
    }
    return searchUser(root->right, id);
}

void inorderUsers(User* root) {
    if (root) {
        inorderUsers(root->left);
        printf("   ID: %-5d | Nom: %-20s | Email: %-25s | Tel: %-12s\n",
               root->id, root->name, root->email, root->phone);
        inorderUsers(root->right);
    }
}

int treeHeight(User* root) {
    if (!root) return 0;
    int left = treeHeight(root->left);
    int right = treeHeight(root->right);
    return (left > right ? left : right) + 1;
}

int countUsers(User* root) {
    if (!root) return 0;
    return 1 + countUsers(root->left) + countUsers(root->right);
}

void freeUsers(User* root) {
    if (root) {
        freeUsers(root->left);
        freeUsers(root->right);
        free(root);
    }
}