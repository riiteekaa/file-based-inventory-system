#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME 50
#define MAX_CATEGORY 30
#define FILENAME "inventory.dat"

typedef struct {
    int id;
    char name[MAX_NAME];
    char category[MAX_CATEGORY];
    int quantity;
    float price;
} Product;

// Function prototypes
void displayMenu();
void addProduct();
void viewAllProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void clearInputBuffer();
int getNextId();
void printProductHeader();
void printProduct(Product p);

int main() {
    int choice;
    
    printf("\n===========================================\n");
    printf("   INVENTORY MANAGEMENT SYSTEM\n");
    printf("===========================================\n");
    
    while(1) {
        displayMenu();
        printf("\nEnter your choice: ");
        
        if(scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\n[ERROR] Invalid input! Please enter a number.\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewAllProducts();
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
                printf("\n[INFO] Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("\n[ERROR] Invalid choice! Please select 1-6.\n");
        }
    }
    
    return 0;
}

void displayMenu() {
    printf("\n-------------------------------------------\n");
    printf("              MAIN MENU\n");
    printf("-------------------------------------------\n");
    printf("1. Add New Product\n");
    printf("2. View All Products\n");
    printf("3. Search Product\n");
    printf("4. Update Product\n");
    printf("5. Delete Product\n");
    printf("6. Exit\n");
    printf("-------------------------------------------\n");
}

void addProduct() {
    FILE *file;
    Product p;
    
    file = fopen(FILENAME, "ab");
    if(file == NULL) {
        printf("\n[ERROR] Cannot open file!\n");
        return;
    }
    
    printf("\n=== ADD NEW PRODUCT ===\n");
    
    p.id = getNextId();
    printf("Product ID (auto-generated): %d\n", p.id);
    
    printf("Enter product name: ");
    fgets(p.name, MAX_NAME, stdin);
    p.name[strcspn(p.name, "\n")] = 0; // Remove newline
    
    printf("Enter category: ");
    fgets(p.category, MAX_CATEGORY, stdin);
    p.category[strcspn(p.category, "\n")] = 0;
    
    printf("Enter quantity: ");
    while(scanf("%d", &p.quantity) != 1 || p.quantity < 0) {
        clearInputBuffer();
        printf("Invalid input! Enter a non-negative number: ");
    }
    clearInputBuffer();
    
    printf("Enter price: ");
    while(scanf("%f", &p.price) != 1 || p.price < 0) {
        clearInputBuffer();
        printf("Invalid input! Enter a non-negative price: ");
    }
    clearInputBuffer();
    
    fwrite(&p, sizeof(Product), 1, file);
    fclose(file);
    
    printf("\n[SUCCESS] Product added successfully!\n");
}

void viewAllProducts() {
    FILE *file;
    Product p;
    int count = 0;
    
    file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("\n[INFO] No products in inventory.\n");
        return;
    }
    
    printf("\n=== ALL PRODUCTS ===\n");
    printProductHeader();
    
    while(fread(&p, sizeof(Product), 1, file)) {
        printProduct(p);
        count++;
    }
    
    fclose(file);
    
    if(count == 0) {
        printf("No products found.\n");
    } else {
        printf("\nTotal products: %d\n", count);
    }
}

void searchProduct() {
    FILE *file;
    Product p;
    int choice, searchId, found = 0;
    char searchName[MAX_NAME];
    
    file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("\n[INFO] No products in inventory.\n");
        return;
    }
    
    printf("\n=== SEARCH PRODUCT ===\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    
    if(scanf("%d", &choice) != 1) {
        clearInputBuffer();
        fclose(file);
        printf("\n[ERROR] Invalid input!\n");
        return;
    }
    clearInputBuffer();
    
    if(choice == 1) {
        printf("Enter product ID: ");
        scanf("%d", &searchId);
        clearInputBuffer();
        
        printProductHeader();
        while(fread(&p, sizeof(Product), 1, file)) {
            if(p.id == searchId) {
                printProduct(p);
                found = 1;
                break;
            }
        }
    } else if(choice == 2) {
        printf("Enter product name: ");
        fgets(searchName, MAX_NAME, stdin);
        searchName[strcspn(searchName, "\n")] = 0;
        
        printProductHeader();
        while(fread(&p, sizeof(Product), 1, file)) {
            if(strstr(p.name, searchName) != NULL) {
                printProduct(p);
                found = 1;
            }
        }
    } else {
        printf("\n[ERROR] Invalid choice!\n");
    }
    
    fclose(file);
    
    if(!found) {
        printf("\n[INFO] No matching product found.\n");
    }
}

void updateProduct() {
    FILE *file, *temp;
    Product p;
    int id, found = 0, choice;
    
    file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("\n[INFO] No products in inventory.\n");
        return;
    }
    
    printf("\n=== UPDATE PRODUCT ===\n");
    printf("Enter product ID to update: ");
    scanf("%d", &id);
    clearInputBuffer();
    
    temp = fopen("temp.dat", "wb");
    if(temp == NULL) {
        printf("\n[ERROR] Cannot create temporary file!\n");
        fclose(file);
        return;
    }
    
    while(fread(&p, sizeof(Product), 1, file)) {
        if(p.id == id) {
            found = 1;
            printf("\n--- Current Product Information ---\n");
            printProductHeader();
            printProduct(p);
            
            printf("\nWhat do you want to update?\n");
            printf("1. Name\n");
            printf("2. Category\n");
            printf("3. Quantity\n");
            printf("4. Price\n");
            printf("5. Update All\n");
            printf("Enter choice: ");
            scanf("%d", &choice);
            clearInputBuffer();
            
            switch(choice) {
                case 1:
                    printf("Enter new name: ");
                    fgets(p.name, MAX_NAME, stdin);
                    p.name[strcspn(p.name, "\n")] = 0;
                    break;
                case 2:
                    printf("Enter new category: ");
                    fgets(p.category, MAX_CATEGORY, stdin);
                    p.category[strcspn(p.category, "\n")] = 0;
                    break;
                case 3:
                    printf("Enter new quantity: ");
                    scanf("%d", &p.quantity);
                    clearInputBuffer();
                    break;
                case 4:
                    printf("Enter new price: ");
                    scanf("%f", &p.price);
                    clearInputBuffer();
                    break;
                case 5:
                    printf("Enter new name: ");
                    fgets(p.name, MAX_NAME, stdin);
                    p.name[strcspn(p.name, "\n")] = 0;
                    
                    printf("Enter new category: ");
                    fgets(p.category, MAX_CATEGORY, stdin);
                    p.category[strcspn(p.category, "\n")] = 0;
                    
                    printf("Enter new quantity: ");
                    scanf("%d", &p.quantity);
                    clearInputBuffer();
                    
                    printf("Enter new price: ");
                    scanf("%f", &p.price);
                    clearInputBuffer();
                    break;
                default:
                    printf("\n[ERROR] Invalid choice! No changes made.\n");
            }
            
            printf("\n[SUCCESS] Product updated successfully!\n");
        }
        fwrite(&p, sizeof(Product), 1, temp);
    }
    
    fclose(file);
    fclose(temp);
    
    remove(FILENAME);
    rename("temp.dat", FILENAME);
    
    if(!found) {
        printf("\n[INFO] Product with ID %d not found.\n", id);
    }
}

void deleteProduct() {
    FILE *file, *temp;
    Product p;
    int id, found = 0;
    char confirm;
    
    file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("\n[INFO] No products in inventory.\n");
        return;
    }
    
    printf("\n=== DELETE PRODUCT ===\n");
    printf("Enter product ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();
    
    temp = fopen("temp.dat", "wb");
    if(temp == NULL) {
        printf("\n[ERROR] Cannot create temporary file!\n");
        fclose(file);
        return;
    }
    
    while(fread(&p, sizeof(Product), 1, file)) {
        if(p.id == id) {
            found = 1;
            printf("\n--- Product to Delete ---\n");
            printProductHeader();
            printProduct(p);
            
            printf("\nAre you sure you want to delete this product? (y/n): ");
            scanf(" %c", &confirm);
            clearInputBuffer();
            
            if(confirm == 'y' || confirm == 'Y') {
                printf("\n[SUCCESS] Product deleted successfully!\n");
                continue; // Skip writing this record
            } else {
                printf("\n[INFO] Deletion cancelled.\n");
            }
        }
        fwrite(&p, sizeof(Product), 1, temp);
    }
    
    fclose(file);
    fclose(temp);
    
    remove(FILENAME);
    rename("temp.dat", FILENAME);
    
    if(!found) {
        printf("\n[INFO] Product with ID %d not found.\n", id);
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int getNextId() {
    FILE *file;
    Product p;
    int maxId = 0;
    
    file = fopen(FILENAME, "rb");
    if(file == NULL) {
        return 1; // First product
    }
    
    while(fread(&p, sizeof(Product), 1, file)) {
        if(p.id > maxId) {
            maxId = p.id;
        }
    }
    
    fclose(file);
    return maxId + 1;
}

void printProductHeader() {
    printf("\n%-5s %-20s %-15s %-10s %-10s\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("-------------------------------------------------------------------\n");
}

void printProduct(Product p) {
    printf("%-5d %-20s %-15s %-10d $%-9.2f\n", 
           p.id, p.name, p.category, p.quantity, p.price);
}