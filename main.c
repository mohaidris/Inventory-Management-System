
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>
#include <limits.h>

#define MAX_PRODUCTS 100
#define FILE_NAME "inventory.dat"
#define NAME_LENGTH 50
#define INPUT_LENGTH 256

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int productCount = 0;

// Read a complete line of input
int readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Input is too long. Please try again.\n");
        return 0;
    }

    return 1;
}

// Read and validate an integer
int readInt(const char *prompt, int min, int max, int *value) {
    char input[INPUT_LENGTH];
    char *end;

    if (!readLine(prompt, input, sizeof(input))) {
        return 0;
    }

    errno = 0;
    long number = strtol(input, &end, 10);

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (input == end || *end != '\0' ||
        errno == ERANGE || number < min || number > max) {
        printf("Invalid input. Enter a whole number between %d and %d.\n",
               min, max);
        return 0;
    }

    *value = (int)number;
    return 1;
}

// Read and validate a price
int readPrice(const char *prompt, double *value) {
    char input[INPUT_LENGTH];
    char *end;

    if (!readLine(prompt, input, sizeof(input))) {
        return 0;
    }

    errno = 0;
    double number = strtod(input, &end);

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (input == end || *end != '\0' ||
        errno == ERANGE || !isfinite(number) || number < 0) {
        printf("Invalid price. Enter a valid non-negative amount.\n");
        return 0;
    }

    *value = number;
    return 1;
}

// Read and validate a product name
int readName(const char *prompt, char *name) {
    if (!readLine(prompt, name, NAME_LENGTH)) {
        return 0;
    }

    if (name[0] == '\0') {
        printf("Product name cannot be empty.\n");
        return 0;
    }

    return 1;
}

// Save inventory to file
int saveProducts() {
    FILE *file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        printf("Error: Could not open inventory file for saving.\n");
        return 0;
    }

    int success = 1;

    if (fwrite(&productCount, sizeof(int), 1, file) != 1) {
        success = 0;
    }

    if (success && productCount > 0) {
        if (fwrite(products, sizeof(Product), productCount, file)
            != (size_t)productCount) {
            success = 0;
        }
    }

    if (fclose(file) != 0) {
        success = 0;
    }

    if (!success) {
        printf("Error: Inventory could not be saved completely.\n");
        return 0;
    }

    return 1;
}

// Load inventory from file
void loadProducts() {
    FILE *file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        printf("\nNo previous inventory found. Starting fresh.\n");
        return;
    }

    int savedCount;

    if (fread(&savedCount, sizeof(int), 1, file) != 1 ||
        savedCount < 0 || savedCount > MAX_PRODUCTS) {
        printf("Error: Invalid inventory file.\n");
        fclose(file);
        return;
    }

    Product loadedProducts[MAX_PRODUCTS];

    if (savedCount > 0 &&
        fread(loadedProducts, sizeof(Product), savedCount, file)
        != (size_t)savedCount) {
        printf("Error: Inventory file is incomplete or corrupted.\n");
        fclose(file);
        return;
    }

    fclose(file);

    for (int i = 0; i < savedCount; i++) {
        if (loadedProducts[i].name[NAME_LENGTH - 1] != '\0' ||
            loadedProducts[i].id < 0 ||
            loadedProducts[i].quantity < 0 ||
            !isfinite(loadedProducts[i].price) ||
            loadedProducts[i].price < 0) {
            printf("Error: Invalid product data in inventory file.\n");
            return;
        }
    }

    memcpy(products, loadedProducts, savedCount * sizeof(Product));
    productCount = savedCount;

    printf("\nLoaded %d saved products successfully.\n", productCount);
}

// Display menu
void displayMenu() {
    printf("\n====================================\n");
    printf("       INVENTORY MANAGEMENT SYSTEM\n");
    printf("====================================\n");
    printf("1. Add Product\n");
    printf("2. View All Products\n");
    printf("3. Search Product\n");
    printf("4. Update Product\n");
    printf("5. Delete Product\n");
    printf("6. Record Stock Sale\n");
    printf("7. Calculate Inventory Value\n");
    printf("0. Exit\n");
    printf("====================================\n");
}

// Add product
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\nInventory is full!\n");
        return;
    }

    Product p;

    if (!readInt("Enter product ID: ", 0, INT_MAX, &p.id)) {
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == p.id) {
            printf("A product with this ID already exists.\n");
            return;
        }
    }

    if (!readName("Enter product name: ", p.name)) {
        return;
    }

    if (!readInt("Enter quantity: ", 0, INT_MAX, &p.quantity)) {
        return;
    }

    if (!readPrice("Enter price (KSh): ", &p.price)) {
        return;
    }

    products[productCount] = p;
    productCount++;

    if (!saveProducts()) {
        productCount--;
        printf("Product was not added because saving failed.\n");
        return;
    }

    printf("\nProduct added and saved successfully!\n");
}

// View products
void viewProducts() {
    if (productCount == 0) {
        printf("\nNo products available.\n");
        return;
    }

    printf("\n================ PRODUCT INVENTORY ================\n");
    printf("%-10s %-20s %-12s %-15s\n",
           "ID", "NAME", "QUANTITY", "PRICE");

    for (int i = 0; i < productCount; i++) {
        printf("%-10d %-20s %-12d KSh %-10.2f\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price);
    }

    printf("====================================================\n");
}

// Search product
void searchProduct() {
    int searchID;

    if (!readInt("Enter product ID to search: ", 0, INT_MAX, &searchID)) {
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == searchID) {
            printf("\n========== PRODUCT FOUND ==========\n");
            printf("Product ID : %d\n", products[i].id);
            printf("Name       : %s\n", products[i].name);
            printf("Quantity   : %d\n", products[i].quantity);
            printf("Price      : KSh %.2f\n", products[i].price);
            printf("===================================\n");
            return;
        }
    }

    printf("\nProduct with ID %d was not found.\n", searchID);
}

// Update product
void updateProduct() {
    int updateID;

    if (!readInt("Enter product ID to update: ", 0, INT_MAX, &updateID)) {
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == updateID) {
            Product updated = products[i];

            printf("\nCurrent product details:\n");
            printf("Name: %s\n", updated.name);
            printf("Quantity: %d\n", updated.quantity);
            printf("Price: KSh %.2f\n", updated.price);

            if (!readName("Enter new product name: ", updated.name)) {
                return;
            }

            if (!readInt("Enter new quantity: ", 0, INT_MAX,
                         &updated.quantity)) {
                return;
            }

            if (!readPrice("Enter new price: ", &updated.price)) {
                return;
            }

            Product previous = products[i];
            products[i] = updated;

            if (!saveProducts()) {
                products[i] = previous;
                printf("Update cancelled because saving failed.\n");
                return;
            }

            printf("\nProduct updated successfully!\n");
            return;
        }
    }

    printf("\nProduct with ID %d was not found.\n", updateID);
}

// Delete product
void deleteProduct() {
    int deleteID;

    if (!readInt("Enter product ID to delete: ", 0, INT_MAX, &deleteID)) {
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == deleteID) {
            char confirmation[INPUT_LENGTH];

            printf("\nProduct found: %s\n", products[i].name);

            if (!readLine("Confirm deletion? (y/n): ",
                          confirmation, sizeof(confirmation))) {
                return;
            }

            if (strcmp(confirmation, "y") != 0 &&
                strcmp(confirmation, "Y") != 0) {
                printf("Product deletion cancelled.\n");
                return;
            }

            Product previous[MAX_PRODUCTS];
            memcpy(previous, products, sizeof(products));
            int oldCount = productCount;

            for (int j = i; j < productCount - 1; j++) {
                products[j] = products[j + 1];
            }

            productCount--;

            if (!saveProducts()) {
                memcpy(products, previous, sizeof(products));
                productCount = oldCount;
                printf("Deletion cancelled because saving failed.\n");
                return;
            }

            printf("\nProduct deleted successfully!\n");
            return;
        }
    }

    printf("\nProduct with ID %d was not found.\n", deleteID);
}

// Record stock sale
void recordStockSale() {
    int saleID;
    int quantitySold;

    if (!readInt("Enter product ID: ", 0, INT_MAX, &saleID)) {
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == saleID) {
            printf("\nProduct: %s\n", products[i].name);
            printf("Available stock: %d\n", products[i].quantity);

            if (!readInt("Enter quantity sold: ", 1, INT_MAX,
                         &quantitySold)) {
                return;
            }

            if (quantitySold > products[i].quantity) {
                printf("\nInsufficient stock available!\n");
                return;
            }

            int previousQuantity = products[i].quantity;
            products[i].quantity -= quantitySold;

            double saleAmount = quantitySold * products[i].price;

            if (!saveProducts()) {
                products[i].quantity = previousQuantity;
                printf("Sale cancelled because saving failed.\n");
                return;
            }

            printf("\n========== SALE SUCCESSFUL ==========\n");
            printf("Product        : %s\n", products[i].name);
            printf("Quantity sold  : %d\n", quantitySold);
            printf("Unit price     : KSh %.2f\n", products[i].price);
            printf("Sale amount    : KSh %.2f\n", saleAmount);
            printf("Remaining stock: %d\n", products[i].quantity);
            printf("=====================================\n");

            return;
        }
    }

    printf("\nProduct with ID %d was not found.\n", saleID);
}

// Calculate inventory value
void calculateInventoryValue() {
    double totalValue = 0;

    if (productCount == 0) {
        printf("\nNo products available to calculate.\n");
        return;
    }

    printf("\n================ INVENTORY VALUATION ================\n");
    printf("%-20s %-12s %-15s %-15s\n",
           "PRODUCT", "QUANTITY", "UNIT PRICE", "TOTAL VALUE");

    for (int i = 0; i < productCount; i++) {
        double productValue =
            products[i].quantity * products[i].price;

        totalValue += productValue;

        printf("%-20s %-12d KSh %-10.2f KSh %.2f\n",
               products[i].name,
               products[i].quantity,
               products[i].price,
               productValue);
    }

    printf("=====================================================\n");
    printf("TOTAL INVENTORY VALUE: KSh %.2f\n", totalValue);
    printf("=====================================================\n");
}

// Main program
int main() {
    int choice;

    printf("Welcome to the Inventory Management System!\n");

    loadProducts();

    do {
        displayMenu();

        if (!readInt("Enter your choice: ", 0, 7, &choice)) {
            continue;
        }

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                viewProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                recordStockSale();
                break;

            case 7:
                calculateInventoryValue();
                break;

            case 0:
                printf("\nInventory saved. Thank you for using the system!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
