/*
    Library Management System
    ID:(C261013)
        (C261010)
        (C261011)
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100
#define TITLE_LEN 100
#define AUTHOR_LEN 100
#define CATEGORY_LEN 50
#define DATA_FILE "library_data.txt"

// struct to store one book's info
typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    char category[CATEGORY_LEN];
    int available; // 1 = available, 0 = issued
} Book;

Book books[MAX_BOOKS];
int totalBooks = 0;

// function prototypes
void addBook();
void showAllBooks();
void searchBook();
void issueBook();
void returnBook();
void showByAvailability();
int findBookById(int id);
void clearInput();
void saveToFile();
void loadFromFile();

int main() {
    int choice;

    printf("=====================================\n");
    printf("   LIBRARY MANAGEMENT SYSTEM\n");
    printf("=====================================\n");

    // load whatever was saved before, if anything
    loadFromFile();

    do {
        printf("\n------------- MENU -------------\n");
        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book (by ID or Title)\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Display Issued/Available Books\n");
        printf("7. Save Data to File\n");
        printf("8. Load Data from File\n");
        printf("0. Exit\n");
        printf("---------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: addBook(); saveToFile(); break;
            case 2: showAllBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); saveToFile(); break;
            case 5: returnBook(); saveToFile(); break;
            case 6: showByAvailability(); break;
            case 7: saveToFile(); break;
            case 8: loadFromFile(); break;
            case 0:
                saveToFile(); // save one last time before quitting
                printf("\nData saved. Exiting... Thank you!\n");
                break;
            default: printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

// gets rid of leftover characters in the input buffer (like the enter key)
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// looks through the array and returns the index of the book with this id
// returns -1 if it's not there
int findBookById(int id) {
    int i;
    for (i = 0; i < totalBooks; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

// writes all the books we currently have into the text file
void saveToFile() {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not open file for saving!\n");
        return;
    }

    int i;
    for (i = 0; i < totalBooks; i++) {
        fprintf(fp, "%d|%s|%s|%s|%d\n",
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].category,
                books[i].available);
    }

    fclose(fp);
}

// reads the text file line by line and fills up the books array
void loadFromFile() {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        // probably the first time running the program, that's ok
        printf("No existing data file found. Starting with an empty library.\n");
        return;
    }

    char line[400];
    totalBooks = 0;

    while (fgets(line, sizeof(line), fp) != NULL && totalBooks < MAX_BOOKS) {
        // get rid of the newline at the end
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue; // skip empty lines

        Book b;
        char *part;

        part = strtok(line, "|");
        if (part == NULL) continue;
        b.id = atoi(part);

        part = strtok(NULL, "|");
        strncpy(b.title, part ? part : "", TITLE_LEN - 1);
        b.title[TITLE_LEN - 1] = '\0';

        part = strtok(NULL, "|");
        strncpy(b.author, part ? part : "", AUTHOR_LEN - 1);
        b.author[AUTHOR_LEN - 1] = '\0';

        part = strtok(NULL, "|");
        strncpy(b.category, part ? part : "", CATEGORY_LEN - 1);
        b.category[CATEGORY_LEN - 1] = '\0';

        part = strtok(NULL, "|");
        b.available = part ? atoi(part) : 1;

        books[totalBooks++] = b;
    }

    fclose(fp);
    printf("Loaded %d book(s) from %s.\n", totalBooks, DATA_FILE);
}

// option 1 - add a new book to the library
void addBook() {
    if (totalBooks >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book newBook;

    printf("\n--- Add New Book ---\n");
    printf("Enter Book ID: ");
    scanf("%d", &newBook.id);
    clearInput();

    // make sure this id isn't already used
    if (findBookById(newBook.id) != -1) {
        printf("A book with this ID already exists.\n");
        return;
    }

    printf("Enter Title: ");
    fgets(newBook.title, TITLE_LEN, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = '\0';

    printf("Enter Author: ");
    fgets(newBook.author, AUTHOR_LEN, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';

    printf("Enter Category: ");
    fgets(newBook.category, CATEGORY_LEN, stdin);
    newBook.category[strcspn(newBook.category, "\n")] = '\0';

    newBook.available = 1; // new book, so it's available

    books[totalBooks++] = newBook;

    printf("Book added successfully.\n");
}

// option 2 - print out every book in the library
void showAllBooks() {
    if (totalBooks == 0) {
        printf("\nNo books in the library yet.\n");
        return;
    }

    printf("\n%-8s %-25s %-20s %-15s %-10s\n",
           "ID", "Title", "Author", "Category", "Status");
    printf("--------------------------------------------------------------------------\n");

    int i;
    for (i = 0; i < totalBooks; i++) {
        printf("%-8d %-25s %-20s %-15s %-10s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].category,
               books[i].available ? "Available" : "Issued");
    }
}

// option 3 - search either by id or by (partial) title
void searchBook() {
    int option;
    printf("\n--- Search Book ---\n");
    printf("1. Search by Book ID\n");
    printf("2. Search by Title\n");
    printf("Enter choice: ");
    scanf("%d", &option);
    clearInput();

    int found = 0;

    if (option == 1) {
        int id;
        printf("Enter Book ID: ");
        scanf("%d", &id);
        clearInput();

        int idx = findBookById(id);
        if (idx != -1) {
            found = 1;
            printf("\nBook Found:\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nCategory: %s\nStatus: %s\n",
                   books[idx].id, books[idx].title, books[idx].author,
                   books[idx].category,
                   books[idx].available ? "Available" : "Issued");
        }
    } else if (option == 2) {
        char searchTitle[TITLE_LEN];
        printf("Enter Title (or part of it): ");
        fgets(searchTitle, TITLE_LEN, stdin);
        searchTitle[strcspn(searchTitle, "\n")] = '\0';

        printf("\nMatching Books:\n");
        int i;
        for (i = 0; i < totalBooks; i++) {
            // strstr checks if searchTitle shows up anywhere in the title
            if (strstr(books[i].title, searchTitle) != NULL) {
                found = 1;
                printf("ID: %d | Title: %s | Author: %s | Category: %s | Status: %s\n",
                       books[i].id, books[i].title, books[i].author,
                       books[i].category,
                       books[i].available ? "Available" : "Issued");
            }
        }
    } else {
        printf("Invalid option!\n");
        return;
    }

    if (!found) {
        printf("No matching book found.\n");
    }
}

// option 4 - mark a book as issued
void issueBook() {
    int id;
    printf("\n--- Issue a Book ---\n");
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    clearInput();

    int idx = findBookById(id);
    if (idx == -1) {
        printf("Book not found!\n");
        return;
    }

    if (books[idx].available == 0) {
        printf("Sorry, this book is already issued.\n");
    } else {
        books[idx].available = 0;
        printf("Book \"%s\" issued successfully!\n", books[idx].title);
    }
}

// option 5 - mark a book as returned
void returnBook() {
    int id;
    printf("\n--- Return a Book ---\n");
    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    clearInput();

    int idx = findBookById(id);
    if (idx == -1) {
        printf("Book not found!\n");
        return;
    }

    if (books[idx].available == 1) {
        printf("This book was not issued.\n");
    } else {
        books[idx].available = 1;
        printf("Book \"%s\" returned successfully!\n", books[idx].title);
    }
}

// option 6 - show either the available books or the issued ones
void showByAvailability() {
    int option;
    printf("\n--- Display Books ---\n");
    printf("1. Show Available Books\n");
    printf("2. Show Issued Books\n");
    printf("Enter choice: ");
    scanf("%d", &option);
    clearInput();

    int target = (option == 1) ? 1 : (option == 2 ? 0 : -1);

    if (target == -1) {
        printf("Invalid option!\n");
        return;
    }

    int found = 0;
    printf("\n%-8s %-25s %-20s %-15s\n", "ID", "Title", "Author", "Category");
    printf("---------------------------------------------------------------\n");

    int i;
    for (i = 0; i < totalBooks; i++) {
        if (books[i].available == target) {
            found = 1;
            printf("%-8d %-25s %-20s %-15s\n",
                   books[i].id, books[i].title,
                   books[i].author, books[i].category);
        }
    }

    if (!found) {
        printf("No books found in this category.\n");
    }
}
