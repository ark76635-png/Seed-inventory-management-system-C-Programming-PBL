
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "seeds.txt"

// Structure to store seed details
struct Seed {
    char name[30];
    char variety[30];
    float quantity;
    float price;
    char supplier[30];
};

// Global variables
struct Seed *seeds = NULL;
int count = 0;

// Function declarations
void addSeed(void);
void displaySeeds(void);
void searchSeed(void);
void updateStock(void);
void saveToFile(void);
void loadFromFile(void);

int main(void) {
    int choice;

    loadFromFile();

    do {
        printf("\n===== Seed Inventory Management =====\n");
        printf("1. Add Seed\n");
        printf("2. Display Inventory\n");
        printf("3. Search Seed\n");
        printf("4. Update Quantity\n");
        printf("5. Save Inventory\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Enter a number.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                addSeed();
                break;

            case 2:
                displaySeeds();
                break;

            case 3:
                searchSeed();
                break;

            case 4:
                updateStock();
                break;

            case 5:
                saveToFile();
                break;

            case 6:
                saveToFile();
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 6);

    free(seeds);
    seeds = NULL;

    return 0;
}

// Function to add a new seed record
void addSeed(void) {
    struct Seed *temp;

    temp = realloc(seeds, (count + 1) * sizeof(struct Seed));

    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    seeds = temp;

    printf("Seed name (one word): ");
    scanf("%29s", seeds[count].name);

    printf("Variety: ");
    scanf("%29s", seeds[count].variety);

    printf("Quantity in kg: ");
    scanf("%f", &seeds[count].quantity);

    printf("Price per kg: ");
    scanf("%f", &seeds[count].price);

    printf("Supplier (one word): ");
    scanf("%29s", seeds[count].supplier);

    if (seeds[count].quantity < 0 || seeds[count].price < 0) {
        printf("Quantity and price cannot be negative.\n");
        return;
    }

    count++;

    printf("Seed record added successfully!\n");
}

// Function to display all seed records
void displaySeeds(void) {
    int i;

    if (count == 0) {
        printf("No inventory records available.\n");
        return;
    }

    printf("\n%-4s %-15s %-15s %-10s %-10s %-15s\n",
           "No.", "Seed", "Variety", "Qty(kg)",
           "Price", "Supplier");

    for (i = 0; i < count; i++) {
        printf("%-4d %-15s %-15s %-10.2f %-10.2f %-15s\n",
               i + 1,
               seeds[i].name,
               seeds[i].variety,
               seeds[i].quantity,
               seeds[i].price,
               seeds[i].supplier);
    }
}

// Function to search for a seed
void searchSeed(void) {
    char key[30];
    int i, found = 0;

    printf("Enter seed name to search: ");
    scanf("%29s", key);

    for (i = 0; i < count; i++) {
        if (strcmp(seeds[i].name, key) == 0) {
            printf("Record found: %s, %s, %.2f kg\n",
                   seeds[i].name,
                   seeds[i].variety,
                   seeds[i].quantity);

            found = 1;
        }
    }

    if (!found) {
        printf("Seed record not found.\n");
    }
}

// Function to update seed quantity
void updateStock(void) {
    char key[30];
    float newQuantity;
    int i, found = 0;

    printf("Enter seed name: ");
    scanf("%29s", key);

    for (i = 0; i < count; i++) {
        if (strcmp(seeds[i].name, key) == 0) {
            printf("Current quantity: %.2f kg\n",
                   seeds[i].quantity);

            printf("Enter new quantity: ");
            scanf("%f", &newQuantity);

            if (newQuantity < 0) {
                printf("Quantity cannot be negative.\n");
                return;
            }

            seeds[i].quantity = newQuantity;

            printf("Stock updated successfully.\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Seed record not found.\n");
    }
}

// Function to save records to a file
void saveToFile(void) {
    int i;
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %.2f %.2f %s\n",
                seeds[i].name,
                seeds[i].variety,
                seeds[i].quantity,
                seeds[i].price,
                seeds[i].supplier);
    }

    fclose(fp);

    printf("%d record(s) saved to %s\n",
           count, FILE_NAME);
}

// Function to load records from a file
void loadFromFile(void) {
    struct Seed item;
    struct Seed *temp;

    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        return;
    }

    while (fscanf(fp, "%29s %29s %f %f %29s",
                  item.name,
                  item.variety,
                  &item.quantity,
                  &item.price,
                  item.supplier) == 5) {

        temp = realloc(seeds, (count + 1) * sizeof(struct Seed));

        if (temp == NULL) {
            printf("Memory allocation failed while loading.\n");
            break;
        }

        seeds = temp;
        seeds[count] = item;
        count++;
    }

    fclose(fp);

    if (count > 0) {
        printf("Loaded %d seed record(s).\n", count);
    }
}
