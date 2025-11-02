#include <stdio.h>

// Function prototypes
void updateSectorStatus(int GRID[10][10], int ROW, int COL, int FLAG, int SET);
void querySectorStatus(int GRID[10][10], int ROW, int COL);
void runDiagnostic(int GRID[10][10], int ROWS, int COLS);

int main() {
    int ROWS, COLS;
    int GRID[10][10] = {0}; // All bits initialized to 0
    int CHOICE, ROW, COL, FLAG, SET;

    printf("\n=== GRID SIZE SETUP ===\n");
    printf("Enter number of rows: ");
    scanf("%d", &ROWS);
    printf("Enter number of columns: ");
    scanf("%d", &COLS);

    do {
        printf("\n=== POWER GRID MENU ===\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &CHOICE);

        if (CHOICE == 1) {
            printf("Enter sector coordinates (row, col): ");
            scanf("%d %d", &ROW, &COL);

            if (ROW >= 0 && ROW < ROWS && COL >= 0 && COL < COLS) {
                printf("Select status to modify:\n");
                printf("0 = Power  |  1 = Overload  |  2 = Maintenance\n");
                scanf("%d", &FLAG);
                printf("Enter 1 to SET or 0 to CLEAR: ");
                scanf("%d", &SET);

                updateSectorStatus(GRID, ROW, COL, FLAG, SET);
            } else {
                printf("Invalid coordinates!\n");
            }
        }

        else if (CHOICE == 2) {
            printf("Enter sector coordinates (row, col): ");
            scanf("%d %d", &ROW, &COL);

            if (ROW >= 0 && ROW < ROWS && COL >= 0 && COL < COLS)
                querySectorStatus(GRID, ROW, COL);
            else
                printf("Invalid coordinates!\n");
        }

        else if (CHOICE == 3) {
            runDiagnostic(GRID, ROWS, COLS);
        }

        else if (CHOICE == 4) {
            printf("Exiting program... Goodbye!\n");
        }

        else {
            printf("Invalid choice! Try again.\n");
        }

    } while (CHOICE != 4);

    return 0;
}

//----------------------------------//
// Function to set or clear specific bit
void updateSectorStatus(int GRID[10][10], int ROW, int COL, int FLAG, int SET) {
    if (SET == 1)
        GRID[ROW][COL] = GRID[ROW][COL] | (1 << FLAG);  // Set bit
    else
        GRID[ROW][COL] = GRID[ROW][COL] & ~(1 << FLAG); // Clear bit

    printf("Status updated for sector (%d, %d)\n", ROW, COL);
}

//----------------------------------//
// Function for readable sector status
void querySectorStatus(int GRID[10][10], int ROW, int COL) {
    int VALUE;
    VALUE = GRID[ROW][COL];

    printf("\nStatus for Sector (%d, %d):\n", ROW, COL);
    printf("Power: %s\n", (VALUE & 1) ? "ON" : "OFF");               // Bit 0
    printf("Overload: %s\n", (VALUE & 2) ? "YES" : "NO");            // Bit 1
    printf("Maintenance: %s\n", (VALUE & 4) ? "REQUIRED" : "NO");    // Bit 2
}

//----------------------------------//
// Function to count overloaded and maintenance sectors
void runDiagnostic(int GRID[10][10], int ROWS, int COLS) {
    int OVERLOAD_COUNT, MAINT_COUNT;
    int I, J;

    OVERLOAD_COUNT = 0;
    MAINT_COUNT = 0;

    for (I = 0; I < ROWS; I++) {
        for (J = 0; J < COLS; J++) {
            if (GRID[I][J] & 2)
                OVERLOAD_COUNT++;
            if (GRID[I][J] & 4)
                MAINT_COUNT++;
        }
    }

    printf("\n=== SYSTEM DIAGNOSTIC REPORT ===\n");
    printf("Overloaded Sectors: %d\n", OVERLOAD_COUNT);
    printf("Sectors Needing Maintenance: %d\n", MAINT_COUNT);
}

