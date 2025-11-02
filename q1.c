#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], int quantities[], int count);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);

int main() {
    int isbns[MAX_BOOKS], quantities[MAX_BOOKS], count = 0;
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int choice;

    do {
        printf("\n1. Add New Book\n2. Process a Sale\n3. Low-Stock Report\n4. Exit\nChoose: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addNewBook(isbns, titles, prices, quantities, &count); break;
            case 2: processSale(isbns, quantities, count); break;
            case 3: lowStockReport(isbns, titles, prices, quantities, count); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while(choice != 4);
    return 0;
}

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count == MAX_BOOKS) {
        printf("Inventory full.\n");
        return;
    }
    int isbn, i;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);
    for (i = 0; i < *count; i++) {
        if (isbns[i] == isbn) {
            printf("Duplicate ISBN not allowed.\n");
            return;
        }
    }
    isbns[*count] = isbn;
    printf("Enter title: ");
    getchar(); 
    fgets(titles[*count], 50, stdin);
    titles[*count][strcspn(titles[*count], "\n")] = 0; 
    printf("Enter price: ");
    scanf("%f", &prices[*count]);
    printf("Enter quantity: ");
    scanf("%d", &quantities[*count]);
    (*count)++;
    printf("Book added.\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, qty, i, found = 0;
    printf("Enter ISBN to sell: ");
    scanf("%d", &isbn);
    printf("Enter quantity sold: ");
    scanf("%d", &qty);
    for (i = 0; i < count; i++) {
        if (isbns[i] == isbn) {
            found = 1;
            if (quantities[i] >= qty) {
                quantities[i] -= qty;
                printf("Sale processed.\n");
            } else {
                printf("Not enough stock.\n");
            }
            break;
        }
    }
    if (!found) printf("Book not found.\n");
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    printf("Low stock books (quantity < 5):\n");
    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d, Title: %s, Price: %.2f, Quantity: %d\n", isbns[i], titles[i], prices[i], quantities[i]);
        }
    }
}
