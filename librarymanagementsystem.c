#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Data Structures ---
typedef struct {
    int id;
    char title[50];
    char author[50];
    int isAvailable;
} Book;

typedef struct {
    int memberId;
    char memberName[50];
    Book borrowedBooks[5];
} Member;

// --- Global Data ---
Book books[100];
int bookCount = 0;

Member members[100];
int memberCount = 0;

// --- Function Prototypes ---
void addBook();
void viewBooks();
void updateBook();
void deleteBook();

void registerMember();
void viewMembers();
void updateMember();
void deleteMember();

void borrowBook();
void returnBook();

// --- Book Management Functions ---
void addBook() {
    Book newBook;
    printf("Enter Book ID: ");
    scanf("%d", &newBook.id);
    getchar();
    printf("Enter Book Title: ");
    fgets(newBook.title, 50, stdin);
    strtok(newBook.title, "\n");
    printf("Enter Book Author: ");
    fgets(newBook.author, 50, stdin);
    strtok(newBook.author, "\n");
    newBook.isAvailable = 1;
    books[bookCount++] = newBook;
    printf("Book added successfully!\n");
}

void viewBooks() {
    printf("\n--- Book List ---\n");
    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }
    for (int i = 0; i < bookCount; i++) {
        printf("ID: %d | Title: %s | Author: %s | %s\n",
            books[i].id, books[i].title, books[i].author,
            books[i].isAvailable ? "Available" : "Borrowed");
    }
}

void updateBook() {
    int id, found = 0;
    printf("Enter Book ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            printf("Enter new title: ");
            fgets(books[i].title, 50, stdin);
            strtok(books[i].title, "\n");
            printf("Enter new author: ");
            fgets(books[i].author, 50, stdin);
            strtok(books[i].author, "\n");
            printf("Book updated!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Book not found!\n");
}

void deleteBook() {
    int id, found = 0;
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            for (int j = i; j < bookCount - 1; j++)
                books[j] = books[j + 1];
            bookCount--;
            printf("Book deleted!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Book not found!\n");
}

// --- Member Management Functions ---
void registerMember() {
    Member newMember;
    printf("Enter Member ID: ");
    scanf("%d", &newMember.memberId);
    getchar();
    printf("Enter Member Name: ");
    fgets(newMember.memberName, 50, stdin);
    strtok(newMember.memberName, "\n");
    for (int i = 0; i < 5; i++)
        newMember.borrowedBooks[i].id = -1;
    members[memberCount++] = newMember;
    printf("Member registered!\n");
}

void viewMembers() {
    printf("\n--- Member List ---\n");
    if (memberCount == 0) {
        printf("No members registered.\n");
        return;
    }
    for (int i = 0; i < memberCount; i++) {
        printf("ID: %d | Name: %s\n", members[i].memberId, members[i].memberName);
    }
}

void updateMember() {
    int id, found = 0;
    printf("Enter Member ID to update: ");
    scanf("%d", &id);
    getchar();
    for (int i = 0; i < memberCount; i++) {
        if (members[i].memberId == id) {
            printf("Enter new name: ");
            fgets(members[i].memberName, 50, stdin);
            strtok(members[i].memberName, "\n");
            printf("Member updated!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Member not found!\n");
}

void deleteMember() {
    int id, found = 0;
    printf("Enter Member ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < memberCount; i++) {
        if (members[i].memberId == id) {
            for (int j = i; j < memberCount - 1; j++)
                members[j] = members[j + 1];
            memberCount--;
            printf("Member deleted!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Member not found!\n");
}

// --- Borrow & Return Functions ---
void borrowBook() {
    int memberId, bookId;
    printf("Enter Member ID: ");
    scanf("%d", &memberId);
    printf("Enter Book ID: ");
    scanf("%d", &bookId);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == bookId && books[i].isAvailable) {
            for (int j = 0; j < memberCount; j++) {
                if (members[j].memberId == memberId) {
                    for (int k = 0; k < 5; k++) {
                        if (members[j].borrowedBooks[k].id == -1) {
                            members[j].borrowedBooks[k] = books[i];
                            books[i].isAvailable = 0;
                            printf("Book borrowed successfully!\n");
                            return;
                        }
                    }
                    printf("Member has already borrowed 5 books!\n");
                    return;
                }
            }
        }
    }
    printf("Cannot borrow the book.\n");
}

void returnBook() {
    int memberId, bookId;
    printf("Enter Member ID: ");
    scanf("%d", &memberId);
    printf("Enter Book ID: ");
    scanf("%d", &bookId);

    for (int i = 0; i < memberCount; i++) {
        if (members[i].memberId == memberId) {
            for (int j = 0; j < 5; j++) {
                if (members[i].borrowedBooks[j].id == bookId) {
                    members[i].borrowedBooks[j].id = -1;
                    for (int k = 0; k < bookCount; k++) {
                        if (books[k].id == bookId) {
                            books[k].isAvailable = 1;
                            printf("Book returned successfully!\n");
                            return;
                        }
                    }
                }
            }
        }
    }
    printf("Cannot return the book.\n");
}

// --- Main Function ---
int main() {
    int choice;
    do {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n2. View Books\n3. Update Book\n4. Delete Book\n");
        printf("5. Register Member\n6. View Members\n7. Update Member\n8. Delete Member\n");
        printf("9. Borrow Book\n10. Return Book\n11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: updateBook(); break;
            case 4: deleteBook(); break;
            case 5: registerMember(); break;
            case 6: viewMembers(); break;
            case 7: updateMember(); break;
            case 8: deleteMember(); break;
            case 9: borrowBook(); break;
            case 10: returnBook(); break;
            case 11: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n"); break;
        }
    } while (choice != 11);
    return 0;
}