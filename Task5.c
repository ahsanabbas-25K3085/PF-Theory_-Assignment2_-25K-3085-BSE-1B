#include <stdio.h>

// Function prototypes
void ENCODE(char MESSAGE[]);
void DECODE(char MESSAGE[]);
void REVERSE(char MESSAGE[], int LENGTH);
int LENGTH_OF(char MESSAGE[]);

int main() {
    char MESSAGE[100];
    int CHOICE;
    int I; // declare outside loops for consistency

    do {
        printf("\n=== TCS MESSAGE SECURITY ===\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &CHOICE);
        getchar(); // clear newline from buffer

        switch (CHOICE) {
            case 1: {
                printf("Enter message to encode:\n");
                I = 0;
                while (1) {
                    MESSAGE[I] = getchar();
                    if (MESSAGE[I] == '\n') {
                        MESSAGE[I] = '\0';
                        break;
                    }
                    I++;
                }
                ENCODE(MESSAGE);
                break;
            }

            case 2: {
                printf("Enter message to decode:\n");
                I = 0;
                while (1) {
                    MESSAGE[I] = getchar();
                    if (MESSAGE[I] == '\n') {
                        MESSAGE[I] = '\0';
                        break;
                    }
                    I++;
                }
                DECODE(MESSAGE);
                break;
            }

            case 3:
                printf("Program exited.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
                break;
        }
    } while (CHOICE != 3);

    return 0;
}

//--------------------------------------//
// Function to manually get length
int LENGTH_OF(char MESSAGE[]) {
    int LEN = 0;
    while (MESSAGE[LEN] != '\0') {
        LEN++;
    }
    return LEN;
}

//--------------------------------------//
// Function to reverse array manually
void REVERSE(char MESSAGE[], int LENGTH) {
    int START = 0, END = LENGTH - 1;
    char TEMP;

    while (START < END) {
        TEMP = MESSAGE[START];
        MESSAGE[START] = MESSAGE[END];
        MESSAGE[END] = TEMP;
        START++;
        END--;
    }
}

//--------------------------------------//
// Function to encode message
void ENCODE(char MESSAGE[]) {
    int I;
    int LEN = LENGTH_OF(MESSAGE);
    REVERSE(MESSAGE, LEN);  // Step 1: reverse message

    // Step 2: toggle bits 2 and 5 using XOR
    for (I = 0; I < LEN; I++) {
        MESSAGE[I] = MESSAGE[I] ^ ((1 << 1) | (1 << 4));
    }

    printf("Encoded message: ");
    for (I = 0; I < LEN; I++) {
        putchar(MESSAGE[I]);
    }
    printf("\n");
}

//--------------------------------------//
// Function to decode message
void DECODE(char MESSAGE[]) {
    int I;
    int LEN = LENGTH_OF(MESSAGE);

    // Step 1: untoggle bits (same XOR again)
    for (I = 0; I < LEN; I++) {
        MESSAGE[I] = MESSAGE[I] ^ ((1 << 1) | (1 << 4));
    }

    // Step 2: reverse again
    REVERSE(MESSAGE, LEN);

    printf("Decoded message: ");
    for (I = 0; I < LEN; I++) {
        putchar(MESSAGE[I]);
    }
    printf("\n");
}

