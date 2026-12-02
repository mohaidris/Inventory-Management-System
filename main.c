
#include <stdio.h>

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

int main() {
    int choice;

    printf("Welcome to the Inventory Management System!\n");

    do {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Clear invalid input */
            }

            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                printf("\nAdd Product selected.\n");
                break;

            case 2:
                printf("\nView All Products selected.\n");
                break;

            case 3:
                printf("\nSearch Product selected.\n");
                break;

            case 4:
                printf("\nUpdate Product selected.\n");
                break;

            case 5:
                printf("\nDelete Product selected.\n");
                break;

            case 6:
                printf("\nRecord Stock Sale selected.\n");
                break;

            case 7:
                printf("\nCalculate Inventory Value selected.\n");
                break;

            case 0:
                printf("\nThank you for using the Inventory Management System!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
