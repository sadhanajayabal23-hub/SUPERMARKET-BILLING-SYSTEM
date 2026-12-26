#include <stdio.h>
#include <stdlib.h>

#define PRODUCT_FILE "products.dat"
#define BILL_FILE "bills.txt"

typedef struct {
    int id;
    char name[30];
    float price;
    int quantity;
} Product;

int idExists(int id) {
    Product p;
    FILE *fp = fopen(PRODUCT_FILE, "rb");
    if (fp == NULL) return 0;
    while (fread(&p, sizeof(Product), 1, fp) == 1) {
        if (p.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addProduct(void) {
    Product p;
    FILE *fp;
    printf("Enter product ID: ");
    scanf("%d", &p.id);
    if (idExists(p.id)) {
        printf("Product ID already exists.\n");
        return;
    }
    printf("Enter product name (one word): ");
    scanf("%29s", p.name);
    printf("Enter unit price: ");
    scanf("%f", &p.price);
    printf("Enter stock quantity: ");
    scanf("%d", &p.quantity);
    if (p.price <= 0 || p.quantity < 0) {
        printf("Invalid price or quantity.\n");
        return;
    }
    fp = fopen(PRODUCT_FILE, "ab");
    if (fp == NULL) {
        printf("Unable to open product file.\n");
        return;
    }
    fwrite(&p, sizeof(Product), 1, fp);
    fclose(fp);
    printf("Product added successfully.\n");
}

void displayProducts(void) {
    Product p;
    FILE *fp = fopen(PRODUCT_FILE, "rb");
    if (fp == NULL) {
        printf("No product records found.\n");
        return;
    }
    printf("\nID   Name                 Price       Stock\n");
    while (fread(&p, sizeof(Product), 1, fp) == 1)
        printf("%-4d %-20s %-10.2f %d\n", p.id, p.name, p.price, p.quantity);
    fclose(fp);
}

void searchProduct(void) {
    Product p;
    int id, found = 0;
    FILE *fp = fopen(PRODUCT_FILE, "rb");
    if (fp == NULL) {
        printf("No product records found.\n");
        return;
    }
    printf("Enter product ID: ");
    scanf("%d", &id);
    while (fread(&p, sizeof(Product), 1, fp) == 1) {
        if (p.id == id) {
            printf("ID: %d  Name: %s  Price: %.2f  Stock: %d\n",
                   p.id, p.name, p.price, p.quantity);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Product not found.\n");
}

void generateBill(void) {
    int id, qty, count = 0;
    float total = 0.0f;
    Product p;
    FILE *fp, *bill = fopen(BILL_FILE, "a");
    if (bill == NULL) {
        printf("Unable to open bill file.\n");
        return;
    }
    fprintf(bill, "\n----------- SUPERMARKET BILL -----------\n");
    printf("\nEnter 0 as product ID to finish billing.\n");

    while (1) {
        int found = 0;
        printf("Enter product ID: ");
        scanf("%d", &id);
        if (id == 0) break;

        fp = fopen(PRODUCT_FILE, "r+b");
        if (fp == NULL) {
            printf("Product file not found.\n");
            break;
        }
        while (fread(&p, sizeof(Product), 1, fp) == 1) {
            if (p.id == id) {
                found = 1;
                printf("Product: %s | Available: %d\n", p.name, p.quantity);
                printf("Enter purchase quantity: ");
                scanf("%d", &qty);
                if (qty <= 0 || qty > p.quantity) {
                    printf("Invalid quantity or insufficient stock.\n");
                } else {
                    float amount = qty * p.price;
                    total += amount;
                    p.quantity -= qty;
                    fseek(fp, -(long)sizeof(Product), SEEK_CUR);
                    fwrite(&p, sizeof(Product), 1, fp);
                    printf("%s  %d x %.2f = %.2f\n", p.name, qty, p.price, amount);
                    fprintf(bill, "%s  %d x %.2f = %.2f\n", p.name, qty, p.price, amount);
                    count++;
                }
                break;
            }
        }
        if (!found) printf("Product ID not found.\n");
        fclose(fp);
    }

    printf("----------------------------------------\n");
    printf("Number of billed entries: %d\n", count);
    printf("Grand Total: Rs. %.2f\n", total);
    fprintf(bill, "Grand Total: Rs. %.2f\n", total);
    fprintf(bill, "----------------------------------------\n");
    fclose(bill);
}

int main(void) {
    int choice;
    do {
        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Add Product\n2. Display Products\n3. Search Product\n4. Generate Bill\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }
        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: generateBill(); break;
            case 5: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
    return 0;
}
