#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    float total;
};

int main() {
    struct Product p;
    FILE *fp;
    int i, searchId, found = 0;
    float grandTotal = 0;

    // ---------------- Write Product Details ----------------
    fp = fopen("products.txt", "w");
    if (fp == NULL) {
        printf("File cannot be opened.\n");
        return 1;
    }

    printf("Enter details of 5 products:\n\n");

    for (i = 0; i < 5; i++) {
        printf("Product %d\n", i + 1);
        printf("Product ID: ");
        scanf("%d", &p.id);

        printf("Product Name: ");
        scanf("%s", p.name);

        printf("Quantity: ");
        scanf("%d", &p.quantity);

        printf("Price: ");
        scanf("%f", &p.price);

        p.total = p.quantity * p.price;

        fwrite(&p, sizeof(p), 1, fp);
        printf("\n");
    }

    fclose(fp);

    // ---------------- Read & Display Product Details ----------------
    fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("File cannot be opened.\n");
        return 1;
    }

    printf("\n--------------------------------------------------------------\n");
    printf("ID\tName\tQuantity\tPrice\tTotal\n");
    printf("--------------------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp)) {
        printf("%d\t%s\t%d\t\t%.2f\t%.2f\n",
               p.id, p.name, p.quantity, p.price, p.total);
        grandTotal += p.total;
    }

    printf("--------------------------------------------------------------\n");
    printf("Total Bill Amount = %.2f\n", grandTotal);
    printf("--------------------------------------------------------------\n");

    fclose(fp);

    // ---------------- Search Product by ID ----------------
    fp = fopen("products.txt", "r");
    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == searchId) {
            printf("\nProduct Found!\n");
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.quantity);
            printf("Price: %.2f\n", p.price);
            printf("Total: %.2f\n", p.total);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found.\n");
    }

    fclose(fp);
    return 0;
}