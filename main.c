#include <stdio.h>
#include <string.h>

#define MAX 50
#define ALLOWED_DAYS 7
#define FINE_PER_DAYS 5

struct Book
{
    int id;
    char title[50];
    char author[50];
    int isIssued;
    int issuedDays;
};
 
void addBook( struct Book b[], int *n);
void displayBooks(struct Book b[], int n);
void searchBook(struct Book b[], int n);
void issueBook(struct Book b[], int n);
void returnBook(struct Book b[], int n); 
void  sortBooks(struct Book b[], int n);
int calculateFine(int days);

int main () {
    struct Book books[MAX];
    int n = 0;
    int choice;

    do {
         printf("\n===== Library Book Management  =====\n");
         printf("1. Add Book\n");
         printf("2. Display Books\n");
         printf("3. Search Book\n");
         printf("4. Issue Book\n");
         printf("5. Return Book\n");
         printf("6. Sort Books by Title\n");
         printf("0. Exit\n");
         printf("Enter choice: ");
         scanf("%d",&choice);

         switch(choice) {
            case 1: addBook(books, &n); break;
            case 2: displayBooks(books, n); break;
            case 3: searchBook(books, n); break;
            case 4: issueBook(books, n); break;
            case 5: returnBook(books, n); break;
            case 6: sortBooks(books, n); break;
            case 0: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n"); 
         }
        } while (choice !=0);

        return 0;

    }

/* Add Book*/
void addBook(struct Book b[], int *n) {
     printf("Enter Book ID: ");
     scanf("%d", &b[*n].id);
     printf("Enter Title: ");
     scanf(" %[^\n]", b[*n].title);
     printf("Enter Author: ");
     scanf(" %[^\n]", b[*n].author);
     b[*n].isIssued = 0;
     b[*n].issuedDays = 0;
     (*n)++;
     printf("Book added successfully!\n");
}

/* Display Books */
void displayBooks(struct Book b[], int n) {
    int i;
    if(n == 0) {
        printf("No books available\n");
        return;
    }
    printf("\nID\tTitle\t\tAuthor\t\tStatus\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%s\t\t%s\t\t%s\n",
               b[i].id,
               b[i].title,
               b[i].author,
               b[i].isIssued ? "Issued" : "Available");
    }
}

/*Search Book */
void searchBook(struct Book b[], int n) {
     int id, i;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    for(i=0; i<n; i++) {
        if(b[i].id == id) {
             printf("Book Found\n");
             printf("Title: %s\n", b[i].title);
             printf("Author: %s\n", b[i].author);
             printf("Status: %s\n", b[i].isIssued ? "Issued" : "Available");
            return;
        }
    }
    printf("Book not found!\n");
}

/* Issue Book */
void issueBook(struct Book b[], int n) {
    int id, i, days;
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    for(i=0; i<n; i++) {
        if(b[i].id ==  id) {
           if(b[i].isIssued) {
             printf("Book already issued!\n");
             return;

           }
           printf("Enter number of days:");
           scanf("%d", &days);
           b[i].isIssued = 1;
           b[i].issuedDays = days;
           printf("Book issued successfully!\n");
           return;

        }
    }
    printf("Book not found\n");
}
/* Return Book */
void returnBook(struct Book b[], int n) {
    int id, i, fine;
    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++) {
        if(b[i].id == id && b[i].isIssued) {
            fine = calculateFine(b[i].issuedDays);
            b[i].isIssued = 0;
            b[i].issuedDays = 0;
            printf("Book returned successfully!\n");
            printf("Fine to be paid: Rs %d\n", fine);
            return;
        }
    }
    printf("Invalid Book ID or book not issued!\n");
}

/* Fine Calculation */
int calculateFine(int days) {
    if (days <= ALLOWED_DAYS)
        return 0;
    return (days - ALLOWED_DAYS) * FINE_PER_DAYS;
}

/* Sort Books */
void sortBooks(struct Book b[], int n) {
    int i, j;
    struct Book temp;
    for(i = 0; i < n - 1; i++) {
        for(j = i + 1; j < n; j++) {
            if(strcmp(b[i].title, b[j].title) > 0) {
                temp = b[i];
                b[i] = b[j];
                b[j] = temp;
            }
        }
    }
    printf("Books sorted by title successfully!\n");
}