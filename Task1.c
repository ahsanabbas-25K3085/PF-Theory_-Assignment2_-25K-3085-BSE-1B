#include <stdio.h>

void addBook(int ISBNs[], char TITLES[][50], float PRICES[], int STOCKS[], int *BOOK_COUNT);
void processSale(int ISBNs[], int STOCKS[], int BOOK_COUNT);
void generateLowStockReport(int ISBNs[], char TITLES[][50], float PRICES[], int STOCKS[], int BOOK_COUNT);

int main() {
    int ISBNs[100];
    char TITLES[100][50];
    float PRICES[100];
    int STOCKS[100];
    int BOOK_COUNT = 0;
    int CHOICE;

    do {
        printf("\n----LIBERTY BOOK SYSTEM-----\n");
        printf("1. Add a new book\n");
        printf("2. Process a sale\n");
        printf("3. Generate low stock report\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &CHOICE);

        switch (CHOICE) {
            case 1:
                addBook(ISBNs, TITLES, PRICES, STOCKS, &BOOK_COUNT);
                break;
            case 2:
                processSale(ISBNs, STOCKS, BOOK_COUNT);
                break;
            case 3:
                generateLowStockReport(ISBNs, TITLES, PRICES, STOCKS, BOOK_COUNT);
                break;
            case 4:
                printf("Exiting... Thank you!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (CHOICE != 4);

    return 0;
}

//------------------//
void addBook(int ISBNs[], char TITLES[][50], float PRICES[], int STOCKS[], int *BOOK_COUNT) {
    int isbn;
    int i;

    printf("Enter Book ISBN: ");
    scanf("%d", &isbn);

    for (i = 0; i < *BOOK_COUNT; i++) {
        if (ISBNs[i] == isbn) {
            printf("ISBN already exists.\n");
            return;
        }
    }

    ISBNs[*BOOK_COUNT] = isbn;
    printf("Enter Book Title: ");
    scanf(" %[^\n]", TITLES[*BOOK_COUNT]);
    printf("Enter Price: ");
    scanf("%f", &PRICES[*BOOK_COUNT]);
    printf("Enter Quantity: ");
    scanf("%d", &STOCKS[*BOOK_COUNT]);

    (*BOOK_COUNT)++;
    printf("Book added successfully!\n");
}

//------------------//
void processSale(int ISBNs[], int STOCKS[], int BOOK_COUNT) {
    int isbn;
    int sold;
    int i;

    printf("Enter sold book ISBN: ");
    scanf("%d", &isbn);

    for (i = 0; i < BOOK_COUNT; i++) {
        if (ISBNs[i] == isbn) {
            printf("Enter number of copies sold: ");
            scanf("%d", &sold);

            if (STOCKS[i] == 0) {
                printf("Book is out of stock.\n");
            } else if (sold > STOCKS[i]) {
                printf("Not enough stock. Only %d remaining.\n", STOCKS[i]);
            } else {
                STOCKS[i] -= sold;
                printf("Sale processed successfully. Remaining stock: %d\n", STOCKS[i]);
            }
            return;
        }
    }
    printf("Error: ISBN not found!\n");
}

//------------------//
void generateLowStockReport(int ISBNs[], char TITLES[][50], float PRICES[], int STOCKS[], int BOOK_COUNT) {
    int FOUND;
    int i;

    FOUND = 0;
    printf("Low Stock Report (Quantities less than 5):\n");

    for (i = 0; i < BOOK_COUNT; i++) {
        if (STOCKS[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
                   ISBNs[i], TITLES[i], PRICES[i], STOCKS[i]);
            FOUND = 1;
        }
    }

    if (!FOUND)
        printf("No books with low stock!\n");
}

