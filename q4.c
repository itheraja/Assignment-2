#include <stdio.h>
#define MAX 100

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAX], top = -1, choice;
    do {
        printf("\n1.Push\n2.Pop\n3.Peek\n4.Display\n5.Exit\nChoose: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: push(stack, &top, MAX); break;
            case 2: pop(stack, &top); break;
            case 3: peek(stack, top); break;
            case 4: display(stack, top); break;
            case 5: break;
            default: printf("Invalid option\n");
        }
    } while(choice != 5);
    return 0;
}

void push(int stack[], int *top, int maxSize) {
    if (*top == maxSize - 1) {
        printf("Stack Overflow\n");
        return;
    }
    int value;
    printf("Enter value to push: ");
    scanf("%d", &value);
    stack[++(*top)] = value;
    printf("Pushed %d\n", value);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow\n");
        return;
    }
    printf("Popped %d\n", stack[(*top)--]);
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Top element: %d\n", stack[top]);
    }
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements: ");
    for(int i = 0; i <= top; i++) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}
