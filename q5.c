#include <stdio.h>
#include <string.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void toggleBits(char *c);

int main() {
    char message[256];
    int choice;
    do {
        printf("\n1. Encode Message\n2. Decode Message\n3. Exit\nChoose: ");
        scanf("%d", &choice);
        getchar(); // consume newline
        if(choice == 1) {
            printf("Enter message to encode: ");
            fgets(message, 256, stdin);
            message[strcspn(message, "\n")] = 0;
            encodeMessage(message);
            printf("Encoded message: %s\n", message);
        } else if(choice == 2) {
            printf("Enter message to decode: ");
            fgets(message, 256, stdin);
            message[strcspn(message, "\n")] = 0;
            decodeMessage(message);
            printf("Decoded message: %s\n", message);
        } else if(choice != 3) {
            printf("Invalid choice\n");
        }
    } while(choice != 3);
    return 0;
}

void encodeMessage(char message[]) {
    int len = strlen(message);
    // Reverse string
    for(int i=0; i<len/2; i++) {
        char temp = message[i];
        message[i] = message[len-1-i];
        message[len-1-i] = temp;
    }
    // Toggle bits 2 and 5 (bit 1 and bit 4 zero-based)
    for(int i=0; i<len; i++) {
        toggleBits(&message[i]);
    }
}

void decodeMessage(char message[]) {
    // Toggling bits again reverses encoding
    encodeMessage(message);
}

void toggleBits(char *c) {
    *c ^= (1 << 1);  // Toggle 2nd bit
    *c ^= (1 << 4);  // Toggle 5th bit
}
