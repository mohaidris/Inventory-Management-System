
#include <stdio.h>

#define MAX_PRODUCTS 100
#define FILE_NAME "inventory.dat"

typedef struct {
    int id;
    char name[50];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int productCount = 0;

// Save products to file
void saveProducts() {
    FILE *file = fopen(FILE_NAME, "wb");

    if (file == NULL) {
        printf("Error: Could not save inventory.\n");
        return;
    }

    fwrite(&productCount, sizeof(int), 1, file);
    fwrite(products, sizeof(Product), productCount, file);

    fclose(file);
}

// Load products from file
void loadProducts() {
    FILE *file = fopen(FILE_NAME, "rb");

    if (file == NULL) {
        printf("\nNo previous inventory found. Starting fresh.\n");
        return;
    }

    int savedCount;

    if (fread(&savedCount, sizeof(int), 1, file) != 1 ||
        savedCount < 0 || savedCount > MAX_PRODUCTS) {
        printf("Inventory file is invalid. Starting fresh.\n");
        fclose(file);
        return;
    }

    size_t loaded = fread(products, sizeof(Product), savedCount, file);
    fclose(file);

    productCount = (int)loaded;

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
    printf("Enter your choice: ");
}

// Add product
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("\nInventory is full!\n");
        return;
    }

    Product p;

    printf("\nEnter product ID: ");

    if (scanf("%d", &p.id) != 1) {
        printf("Invalid ID.\n");
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == p.id) {
            printf("A product with this ID already exists.\n");
            return;
        }
    }

    printf("Enter product name: ");

    if (scanf(" %49[^\n]", p.name) != 1) {
        printf("Invalid product name.\n");
        return;
    }

    printf("Enter quantity: ");

    if (scanf("%d", &p.quantity) != 1 || p.quantity < 0) {
        printf("Invalid quantity.\n");
        return;
    }

    printf("Enter price: ");

    if (scanf("%lf", &p.price) != 1 || p.price < 0) {
        printf("Invalid price.\n");
        return;
    }

    products[productCount] = p;
    productCount++;

    saveProducts();

    printf("\nProduct added and saved successfully!\n");
}

// View all products
void viewProducts() {
    if (productCount == 0) {
        printf("\nNo products available.\n");
        return;
    }

    printf("\n============== PRODUCT INVENTORY ==============\n");
    printf("%-10s %-20s %-12s %-12s\n",
           "ID", "NAME", "QUANTITY", "PRICE");

    for (int i = 0; i < productCount; i++) {
        printf("%-10d %-20s %-12d KSh %-8.2f\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price);
    }

    printf("================================================\n");
}

// Search product by ID
void searchProduct() {
    int searchID;
    int found = 0;

    printf("\nEnter product ID to search: ");

    if (scanf("%d", &searchID) != 1) {
        printf("Invalid product ID.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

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

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct with ID %d was not found.\n", searchID);
    }
}

// Update product details
void updateProduct() {
    int updateID;
    int found = 0;

    printf("\nEnter product ID to update: ");

    if (scanf("%d", &updateID) != 1) {
        printf("Invalid product ID.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == updateID) {
            found = 1;

            printf("\nProduct found!\n");
            printf("Current name: %s\n", products[i].name);
            printf("Current quantity: %d\n", products[i].quantity);
            printf("Current price: KSh %.2f\n", products[i].price);

            printf("\nEnter new product name: ");

            if (scanf(" %49[^\n]", products[i].name) != 1) {
                printf("Invalid product name.\n");
                return;
            }

            printf("Enter new quantity: ");

            if (scanf("%d", &products[i].quantity) != 1 ||
                products[i].quantity < 0) {
                printf("Invalid quantity.\n");
                return;
            }

            printf("Enter new price: ");

            if (scanf("%lf", &products[i].price) != 1 ||
                products[i].price < 0) {
                printf("Invalid price.\n");
                return;
            }

            saveProducts();

            printf("\nProduct updated successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("\nProduct with ID %d was not found.\n", updateID);
    }
}

// Delete product
void deleteProduct() {
    int deleteID;
    int found = -1;
    char confirmation;

    printf("\nEnter product ID to delete: ");

    if (scanf("%d", &deleteID) != 1) {
        printf("Invalid product ID.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == deleteID) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nProduct with ID %d was not found.\n", deleteID);
        return;
    }

    printf("\nProduct found: %s\n", products[found].name);
    printf("Are you sure you want to delete this product? (y/n): ");

    scanf(" %c", &confirmation);

    if (confirmation == 'y' || confirmation == 'Y') {
        for (int i = found; i < productCount - 1; i++) {
            products[i] = products[i + 1];
        }

        productCount--;
        saveProducts();

        printf("\nProduct deleted successfully!\n");
    } else {
        printf("\nProduct deletion cancelled.\n");
    }
}

// Record stock sale
void recordStockSale() {
    int saleID;
    int quantitySold;
    int found = 0;

    printf("\nEnter product ID: ");

    if (scanf("%d", &saleID) != 1) {
        printf("Invalid product ID.\n");
        return;
    }

    for (int i = 0; i < productCount; i++) {
        if (products[i].id == saleID) {
            found = 1;

            printf("\nProduct: %s\n", products[i].name);
            printf("Available stock: %d\n", products[i].quantity);

            printf("Enter quantity sold: ");

            if (scanf("%d", &quantitySold) != 1 ||
                quantitySold <= 0) {
                printf("Invalid sale quantity.\n");
                return;
            }

            if (quantitySold > products[i].quantity) {
                printf("\nInsufficient stock available!\n");
                return;
            }

            products[i].quantity -= quantitySold;

            double saleAmount = quantitySold * products[i].price;

            saveProducts();

            printf("\n========== SALE SUCCESSFUL ==========\n");
            printf("Product       : %s\n", products[i].name);
            printf("Quantity sold : %d\n", quantitySold);
            printf("Unit price    : KSh %.2f\n", products[i].price);
            printf("Sale amount   : KSh %.2f\n", saleAmount);
            printf("Remaining stock: %d\n", products[i].quantity);
            printf("=====================================\n");

            break;
        }
    }

    if (!found) {
        printf("\nProduct with ID %d was not found.\n", saleID);
    }
}

// Calculate inventory value
void calculateInventoryValue() {
    double totalValue = 0;

    if (productCount == 0) {
        printf("\nNo products available to calculate.\n");
        return;
    }

    printf("\n============= INVENTORY VALUATION =============\n");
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

    printf("================================================\n");
    printf("TOTAL INVENTORY VALUE: KSh %.2f\n", totalValue);
    printf("================================================\n");
}

// Main program
int main() {
    int choice;

    printf("Welcome to the Inventory Management System!\n");

    loadProducts();

    do {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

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
                saveProducts();
                printf("\nInventory saved. Thank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
