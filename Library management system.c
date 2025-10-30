#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOOK_FILE "library.dat"
#define ISSUE_FILE "issued.dat"
#define ADMIN_PASS "admin123"

struct Book 
{
    int id;
    char title[50];
    char author[50];
    int quantity;
    struct Book *next;
};

struct Issue 
{
    int bookId;
    char studentName[50];
    struct Issue *next;
};

struct Book *bookHead = NULL;
struct Issue *issueHead = NULL;

// Function declarations
void adminLogin();
void loadBooks();
void saveBooks();
void loadIssued();
void saveIssued();
void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void issueBook();
void returnBook();
void displayIssued();

int main() 
{
    int choice;
    adminLogin();
    loadBooks();
    loadIssued();

    while (1) 
	{
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Delete Book by ID\n");
        printf("5. Issue Book\n");
        printf("6. Return Book\n");
        printf("7. Display Issued Books\n");
        printf("8. Save & Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) 
		{
	        case 1: addBook(); break;
	        case 2: displayBooks(); break;
	        case 3: searchBook(); break;
	        case 4: deleteBook(); break;
	        case 5: issueBook(); break;
	        case 6: returnBook(); break;
	        case 7: displayIssued(); break;
	        case 8:
	            saveBooks();
	            saveIssued();
	            printf("Data saved. Exiting...\n");
	            exit(0);
	        default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

/* ---------- LOGIN ---------- */
void adminLogin() 
{
    char pass[20];
    printf("Enter admin password: ");
    scanf("%s", pass);
    if (strcmp(pass, ADMIN_PASS) != 0) 
	{
        printf("Incorrect password. Exiting...\n");
        exit(0);
    }
    printf("Login successful!\n");
}

/* ---------- LOAD & SAVE BOOKS ---------- */
void loadBooks() 
{
    FILE *fp = fopen(BOOK_FILE, "rb");
    if (fp == NULL) return;
    struct Book temp;
    while (fread(&temp, sizeof(struct Book) - sizeof(struct Book *), 1, fp)) 
	{
        struct Book *newB = malloc(sizeof(struct Book));
        *newB = temp;
        newB->next = bookHead;
        bookHead = newB;
    }
    fclose(fp);
}

void saveBooks() 
{
    FILE *fp = fopen(BOOK_FILE, "wb");
    if (fp == NULL) return;
    struct Book *t = bookHead;
    while (t) 
	{
        fwrite(t, sizeof(struct Book) - sizeof(struct Book *), 1, fp);
        t = t->next;
    }
    fclose(fp);
}

/* ---------- LOAD & SAVE ISSUED ---------- */
void loadIssued() 
{
    FILE *fp = fopen(ISSUE_FILE, "rb");
    if (fp == NULL) return;
    struct Issue temp;
    while (fread(&temp, sizeof(struct Issue) - sizeof(struct Issue *), 1, fp)) 
	{
        struct Issue *newI = malloc(sizeof(struct Issue));
        *newI = temp;
        newI->next = issueHead;
        issueHead = newI;
    }
    fclose(fp);
}

void saveIssued() 
{
    FILE *fp = fopen(ISSUE_FILE, "wb");
    if (fp == NULL) return;
    struct Issue *t = issueHead;
    while (t) 
	{
        fwrite(t, sizeof(struct Issue) - sizeof(struct Issue *), 1, fp);
        t = t->next;
    }
    fclose(fp);
}

/* ---------- BOOK OPERATIONS ---------- */
void addBook() 
{
    struct Book *newB = malloc(sizeof(struct Book));
    printf("\nEnter Book ID: ");
    scanf("%d", &newB->id);
    getchar();
    printf("Enter Book Title: ");
    fgets(newB->title, 50, stdin);
    newB->title[strcspn(newB->title, "\n")] = 0;
    printf("Enter Author: ");
    fgets(newB->author, 50, stdin);
    newB->author[strcspn(newB->author, "\n")] = 0;
    printf("Enter Quantity: ");
    scanf("%d", &newB->quantity);
    newB->next = bookHead;
    bookHead = newB;
    printf("Book added successfully!\n");
}

void displayBooks() 
{
    if (!bookHead) 
	{ 
		printf("No books!\n"); 
		return; 
	}
    struct Book *t = bookHead;
    printf("\n--- All Books ---\n");
    while (t) 
	{
        printf("ID: %d | Title: %s | Author: %s | Quantity: %d\n",
               t->id, t->title, t->author, t->quantity);
        t = t->next;
    }
}

void searchBook() 
{
    int id; 
	printf("Enter Book ID: "); 
	scanf("%d", &id);
    struct Book *t = bookHead;
    while (t) 
	{
        if (t->id == id) 
		{
            printf("\nBook Found:\nID: %d\nTitle: %s\nAuthor: %s\nQuantity: %d\n",
                   t->id, t->title, t->author, t->quantity);
            return;
        }
        t = t->next;
    }
    printf("Book not found!\n");
}

void deleteBook() 
{
    int id; 
	printf("Enter Book ID to delete: "); 
	scanf("%d", &id);
    struct Book *t = bookHead, *prev = NULL;
    while (t && t->id != id) 
	{ 
		prev = t; t = t->next; 
	}
    if (!t) 
	{ 
		printf("Book not found!\n"); 
		return; 
	}
    if (!prev) bookHead = t->next;
    else prev->next = t->next;
    free(t);
    printf("Book deleted successfully!\n");
}

/* ---------- ISSUE / RETURN ---------- */
void issueBook() 
{
    int id; char student[50];
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    getchar();
    struct Book *b = bookHead;
    while (b && b->id != id) b = b->next;
    if (!b) 
	{ 
		printf("Book not found!\n"); 
		return; 
	}
    if (b->quantity <= 0) 
	{ 
		printf("No copies available!\n"); 
		return; 
	}
    struct Issue *newI = malloc(sizeof(struct Issue));
    newI->bookId = id;
    printf("Enter Student Name: ");
    fgets(student, 50, stdin);
    student[strcspn(student, "\n")] = 0;
    strcpy(newI->studentName, student);
    newI->next = issueHead;
    issueHead = newI;

    b->quantity--;
    printf("Book issued successfully!\n");
}

void returnBook() 
{
    int id; char student[50];
    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    getchar();
    printf("Enter Student Name: ");
    fgets(student, 50, stdin);
    student[strcspn(student, "\n")] = 0;

    struct Issue *t = issueHead, *prev = NULL;
    while (t) 
	{
        if (t->bookId == id && strcmp(t->studentName, student) == 0) 
		{
            if (!prev) 
				issueHead = t->next;
            else 
				prev->next = t->next;
            free(t);

            struct Book *b = bookHead;
            while (b && b->id != id) b = b->next;
            if (b) b->quantity++;
            printf("Book returned successfully!\n");
            return;
        }
        prev = t;
        t = t->next;
    }
    printf("No record found for this student/book.\n");
}

void displayIssued() 
{
    if (!issueHead) 
	{ 
		printf("No books issued!\n"); 
		return; 
	}
    struct Issue *t = issueHead;
    printf("\n--- Issued Books ---\n");
    while (t) 
	{
        printf("Book ID: %d | Student: %s\n", t->bookId, t->studentName);
        t = t->next;
    }
}