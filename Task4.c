#include <stdio.h>

// Function prototypes
void PUSH(int STACK[], int *TOP, int MAXSIZE);
void POP(int STACK[], int *TOP);
void PEEK(int STACK[], int TOP);
void DISPLAY(int STACK[], int TOP);

int main() {
    int MAXSIZE;
    int STACK[100];  // Maximum possible size placeholder (to avoid VLA issues)
    int TOP = -1;    // Stack initially empty
    int CHOICE;

    printf("Enter maximum size of stack: ");
    scanf("%d", &MAXSIZE);

    do {
        printf("\n=== STACK MENU ===\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &CHOICE);

        switch (CHOICE) {
            case 1:
                PUSH(STACK, &TOP, MAXSIZE);
                break;

            case 2:
                POP(STACK, &TOP);
                break;

            case 3:
                PEEK(STACK, TOP);
                break;

            case 4:
                DISPLAY(STACK, TOP);
                break;

            case 5:
                printf("Program exited!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (CHOICE != 5);

    return 0;
}

//----------------------------------//
// Function to push element onto stack
void PUSH(int STACK[], int *TOP, int MAXSIZE) {
    int VALUE;

    if (*TOP == MAXSIZE - 1) {
        printf("Stack Overflow! Cannot push more elements.\n");
    } else {
        printf("Enter element to push: ");
        scanf("%d", &VALUE);
        (*TOP)++;
        STACK[*TOP] = VALUE;
        printf("%d pushed onto the stack.\n", VALUE);
    }
}

//----------------------------------//
// Function to pop element from stack
void POP(int STACK[], int *TOP) {
    if (*TOP == -1) {
        printf("Underflow! No element to pop.\n");
    } else {
        printf("Popped element: %d\n", STACK[*TOP]);
        (*TOP)--;
    }
}

//----------------------------------//
// Function to show top element
void PEEK(int STACK[], int TOP) {
    if (TOP == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Top element: %d\n", STACK[TOP]);
    }
}

//----------------------------------//
// Function to display stack elements
void DISPLAY(int STACK[], int TOP) {
    int I;

    if (TOP == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Stack elements (top to bottom):\n");
        for (I = TOP; I >= 0; I--) {
            printf("%d\n", STACK[I]);
        }
    }
}

