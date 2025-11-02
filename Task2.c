#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 4   // constant for total products
#define MAX_CART 50      // constant for cart size

// Function Prototypes
void getCustomerInfo(char CUST_NAME[], char CNIC[]);
void displayInventory(int PROD_CODES[], int STOCKS[], float PRICES[], int N);
void addToCart(int PROD_CODES[], int STOCKS[], float PRICES[], int *CART_COUNT, int CART_CODES[], int CART_QTY[], int N);
float calculateBill(int CART_CODES[], int CART_QTY[], int PROD_CODES[], float PRICES[], int CART_COUNT);
void showInvoice(char CUST_NAME[], char CNIC[], float TOTAL_BILL, int DISCOUNT_APPLIED);

int main() {
    int PROD_CODES[MAX_PRODUCTS] = {1, 2, 3, 4};
    int STOCKS[MAX_PRODUCTS] = {50, 10, 20, 8};
    float PRICES[MAX_PRODUCTS] = {100, 200, 300, 150};

    int CART_CODES[MAX_CART];
    int CART_QTY[MAX_CART];
    int CART_COUNT = 0;

    char CUST_NAME[50], CNIC[20];
    int CHOICE;
    float TOTAL_BILL = 0;
    int DISCOUNT_APPLIED = 0;
    int PROMO;  // declared outside

    // Menu Loop
    do {
        printf("\n---- SUPERMARKET SYSTEM ----\n");
        printf("1. Enter customer information\n");
        printf("2. Display inventory\n");
        printf("3. Add item to cart\n");
        printf("4. Display total bill\n");
        printf("5. Show invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &CHOICE);

        switch (CHOICE) {
            case 1:
                getCustomerInfo(CUST_NAME, CNIC);
                break;

            case 2:
                displayInventory(PROD_CODES, STOCKS, PRICES, MAX_PRODUCTS);
                break;

            case 3:
                addToCart(PROD_CODES, STOCKS, PRICES, &CART_COUNT, CART_CODES, CART_QTY, MAX_PRODUCTS);
                break;

            case 4:
                TOTAL_BILL = calculateBill(CART_CODES, CART_QTY, PROD_CODES, PRICES, CART_COUNT);
                printf("Total bill before discount: Rs %.2f\n", TOTAL_BILL);
                printf("Do you have a promocode? (1 for Yes, 0 for No): ");
                scanf("%d", &PROMO);

                if (PROMO == 1) {
                    char CODE[20];
                    printf("Enter promocode: ");
                    scanf("%s", CODE);
                    if (strcmp(CODE, "Eid2025") == 0) {
                        TOTAL_BILL *= 0.75;
                        DISCOUNT_APPLIED = 1;
                        printf("Promo applied! 25%% discount.\n");
                    } else {
                        printf("Invalid promocode.\n");
                    }
                }
                break;

            case 5:
                showInvoice(CUST_NAME, CNIC, TOTAL_BILL, DISCOUNT_APPLIED);
                break;

            case 6:
                printf("Exiting system. Thank you!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (CHOICE != 6);

    return 0;
}

//----------------------------------//
void getCustomerInfo(char CUST_NAME[], char CNIC[]) {
    printf("Enter your name: ");
    scanf(" %[^\n]", CUST_NAME);
    printf("Enter your CNIC number: ");
    scanf("%s", CNIC);
    printf("INFO RECORDED.\n");
}

//----------------------------------//
void displayInventory(int PROD_CODES[], int STOCKS[], float PRICES[], int N) {
    int I;
    printf("\nProduct Code\tStock\tPrice\n");
    for (I = 0; I < N; I++) {
        printf("%d\t\t%d\t%.2f\n", PROD_CODES[I], STOCKS[I], PRICES[I]);
    }
}

//----------------------------------//
void addToCart(int PROD_CODES[], int STOCKS[], float PRICES[], int *CART_COUNT, int CART_CODES[], int CART_QTY[], int N) {
    int CODE;
    int QTY;
    int FOUND;
    int I;

    FOUND = 0;
    printf("Enter product code to add: ");
    scanf("%d", &CODE);

    for (I = 0; I < N; I++) {
        if (PROD_CODES[I] == CODE) {
            FOUND = 1;
            printf("Enter quantity: ");
            scanf("%d", &QTY);

            if (QTY > STOCKS[I]) {
                printf("Out of stock. Only %d available.\n", STOCKS[I]);
                return;
            }

            CART_CODES[*CART_COUNT] = CODE;
            CART_QTY[*CART_COUNT] = QTY;
            (*CART_COUNT)++;
            STOCKS[I] -= QTY;
            printf("Item added to cart successfully!\n");
            return;
        }
    }

    if (!FOUND)
        printf("Invalid product code.\n");
}

//----------------------------------//
float calculateBill(int CART_CODES[], int CART_QTY[], int PROD_CODES[], float PRICES[], int CART_COUNT) {
    float TOTAL;
    int I, J;

    TOTAL = 0;
    for (I = 0; I < CART_COUNT; I++) {
        for (J = 0; J < MAX_PRODUCTS; J++) {
            if (CART_CODES[I] == PROD_CODES[J]) {
                TOTAL += PRICES[J] * CART_QTY[I];
            }
        }
    }
    return TOTAL;
}

//----------------------------------//
void showInvoice(char CUST_NAME[], char CNIC[], float TOTAL_BILL, int DISCOUNT_APPLIED) {
    printf("\n--- INVOICE ---\n");
    printf("Customer Name: %s\n", CUST_NAME);
    printf("Customer CNIC: %s\n", CNIC);

    if (DISCOUNT_APPLIED)
        printf("Discount Applied: 25%% (Promo: Eid2025)\n");
    else
        printf("No Discount Applied\n");

    printf("Final Amount Payable: Rs %.2f\n", TOTAL_BILL);
}

