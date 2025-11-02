#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 4
#define MAX_CART_ITEMS 100

// Global inventory data
int product_codes[MAX_PRODUCTS] = {1, 2, 3, 4};
char product_names[MAX_PRODUCTS][20] = {"Product001", "Product002", "Product003", "Product004"};
int product_prices[MAX_PRODUCTS] = {100, 200, 300, 150};
int product_quantity[MAX_PRODUCTS] = {50, 10, 20, 8};

// Customer info
char customer_name[50];
char customer_cnic[20];

// Cart data
int cart_product_codes[MAX_CART_ITEMS];
int cart_quantities[MAX_CART_ITEMS];
int cart_size = 0;

// Function prototypes
void getCustomerInfo();
void displayInventory();
void addItemToCart();
void updateInventory();
void displayTotalBill();
void showInvoice();

int main() {
    int choice;
    do {
        printf("\n--- Supermarket Inventory and Billing System ---\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // consume newline

        switch(choice) {
            case 1: getCustomerInfo(); break;
            case 2: displayInventory(); break;
            case 3: addItemToCart(); break;
            case 4: displayTotalBill(); break;
            case 5: showInvoice(); break;
            case 6: printf("Exiting the system.\n"); break;
            default: printf("Invalid option. Try again.\n");
        }
    } while(choice != 6);
    return 0;
}

void getCustomerInfo() {
    printf("Enter Customer Name: ");
    fgets(customer_name, sizeof(customer_name), stdin);
    customer_name[strcspn(customer_name, "\n")] = '\0';  // remove newline

    printf("Enter Customer CNIC: ");
    fgets(customer_cnic, sizeof(customer_cnic), stdin);
    customer_cnic[strcspn(customer_cnic, "\n")] = '\0';

    printf("Customer information recorded.\n");
}

void displayInventory() {
    printf("\n%-10s %-20s %-10s\n", "Code", "Product Name", "Quantity");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        printf("%-10d %-20s %-10d\n", product_codes[i], product_names[i], product_quantity[i]);
    }
}

void addItemToCart() {
    int code, qty, found = 0;
    if (cart_size >= MAX_CART_ITEMS) {
        printf("Cart is full. Cannot add more items.\n");
        return;
    }
    printf("Enter product code to add to cart: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    // Check if product exists and sufficient quantity is available
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (product_codes[i] == code) {
            found = 1;
            if (product_quantity[i] < qty) {
                printf("Not enough stock available. Current stock: %d\n", product_quantity[i]);
                return;
            }
            break;
        }
    }
    if (!found) {
        printf("Product code not found.\n");
        return;
    }
    // Add to cart
    cart_product_codes[cart_size] = code;
    cart_quantities[cart_size] = qty;
    cart_size++;
    printf("Item added to cart.\n");
    updateInventory();
}

void updateInventory() {
    // Decrease inventory quantity based on cart contents
    for (int i = 0; i < cart_size; i++) {
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            if (cart_product_codes[i] == product_codes[j]) {
                product_quantity[j] -= cart_quantities[i];
            }
        }
    }
}

void displayTotalBill() {
    float total = 0.0;
    if (cart_size == 0) {
        printf("Cart is empty.\n");
        return;
    }
    printf("\n--- Total Bill ---\n");
    for (int i = 0; i < cart_size; i++) {
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            if (cart_product_codes[i] == product_codes[j]) {
                float amt = product_prices[j] * cart_quantities[i];
                printf("%s x %d = %.2f\n", product_names[j], cart_quantities[i], amt);
                total += amt;
            }
        }
    }
    char promocode[20];
    printf("Enter promocode (or 'none'): ");
    scanf("%s", promocode);
    if (strcmp(promocode, "Eid2025") == 0) {
        float discount = total * 0.25;
        printf("Promocode applied. Discount: %.2f\n", discount);
        total -= discount;
    }
    printf("Total amount payable: %.2f\n", total);
}

void showInvoice() {
    if (cart_size == 0) {
        printf("No items in cart to show invoice.\n");
        return;
    }
    printf("\n--- Invoice ---\n");
    printf("Customer Name: %s\n", customer_name);
    printf("Customer CNIC: %s\n", customer_cnic);
    displayTotalBill();
}
