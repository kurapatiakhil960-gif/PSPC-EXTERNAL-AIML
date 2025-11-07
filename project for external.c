//PSPC EXTERNAL PROJECT
#include <stdio.h>
#include <string.h>
//don t click run button 2times 
#define MAX 100

struct Product {
    int id;
     char name[50];
     int quantity;
    float price;
    char category[30];
};

struct Product products[MAX];
int count = 0;

FILE *fp;

// Function Prototypes
void loadData();
void saveData();
void addProduct();
void displayProducts();
  void searchProduct();
void modifyProduct();
void deleteProduct();
 void deleteQuantity();
void totalAndAverage();

// Load products from file
void loadData() {
    fp = fopen("inventory.txt", "r");
    if (fp == NULL) return;
    count = 0;
    while (fscanf(fp, "%d %s %s %d %f",
                  &products[count].id,
                  products[count].name,
                 products[count].category,
                  &products[count].quantity,
                  &products[count].price) != EOF) {
        count++;
    }
    fclose(fp);
}

// Save products to file
void saveData() {
    fp = fopen("inventory.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %d %.2f\n",
             products[i].id,
                products[i].name,
                 products[i].category,
                products[i].quantity,
                products[i].price);
    }
    fclose(fp);
}

// Add a new product
void addProduct() {
    printf("\nEnter Product ID: ");
    scanf("%d", &products[count].id);
    printf("Enter Product Name: ");
     scanf("%s", products[count].name);
    printf("Enter Category: ");
    scanf("%s", products[count].category);
   printf("Enter Quantity: ");
    scanf("%d", &products[count].quantity);
    printf("Enter Price per Unit: ");
    scanf("%f", &products[count].price);
    count++;
    saveData();
    printf(" Product added successfully!\n");
}

// Display all products
void displayProducts() {
    if (count == 0) {
        printf("\n No products found.\n");
        return;
    }

    printf("\nID\tName\tCategory\tQty\tPrice\tValue\n");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%s\t\t%d\t%.2f\t%.2f\n",
               products[i].id,
              products[i].name,
               products[i].category,
           products[i].quantity,
               products[i].price,
             products[i].quantity * products[i].price);
    }
}

// Search product by ID
void searchProduct() {
    int id, found = 0;
    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("\nProduct Found:\n");
            printf("ID: %d\nName: %s\nCategory: %s\nQuantity: %d\nPrice: %.2f\n",
                   products[i].id, products[i].name, products[i].category,
                   products[i].quantity, products[i].price);
            found = 1;
            break;
        }
    }
    if (!found)
        printf(" Product not found!\n");
}

// Modify product details
void modifyProduct() {
    int id, found = 0;
    printf("\nEnter Product ID to modify: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("Enter new Name: ");
            scanf("%s", products[i].name);
           printf("Enter new Category: ");
            scanf("%s", products[i].category);
            printf("Enter new Quantity: ");
         scanf("%d", &products[i].quantity);
            printf("Enter new Price: ");
           scanf("%f", &products[i].price);
            saveData();
          printf(" Product updated successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found)
        printf(" Product not found!\n");
}

// Delete entire product
void deleteProduct() {
    int id, found = 0;
    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (products[i].id == id) {
            for (int j = i; j < count - 1; j++)
                products[j] = products[j + 1];
            count--;
            saveData();
            printf(" Product deleted successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found)
        printf(" Product not found!\n");
}

// Delete some quantity (reduce stock)
void deleteQuantity() {
    int id, qty, found = 0;
    printf("\nEnter Product ID to reduce quantity: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("Current Quantity: %d\n", products[i].quantity);
            printf("Enter Quantity to Delete/Sell: ");
            scanf("%d", &qty);
            if (qty <= products[i].quantity) {
                products[i].quantity -= qty;
                saveData();
                printf(" Quantity updated! New Quantity: %d\n", products[i].quantity);
            } else {
                printf(" Not enough stock!\n");
            }
            found = 1;
            break;
        }
    }
    if (!found)
        printf(" Product not found!\n");
}

// Calculate total and average
void totalAndAverage() {
    if (count == 0) {
        printf("\n No products available for calculation.\n");
        return;
    }

    float totalValue = 0, avgPrice = 0;
    for (int i = 0; i < count; i++) {
        totalValue += products[i].quantity * products[i].price;
        avgPrice += products[i].price;
    }

    avgPrice /= count;
    printf("\n Total Inventory Value: %.2f", totalValue);
    printf("\n Average Product Price: %.2f\n", avgPrice);
}

int main() {
    int choice;
    loadData();

    do {
        printf("\n==  Advanced Inventory Product Management ===\n");
        printf("1. Add Product\n");
       printf("2. Display All Products\n");
        printf("3. Search Product by ID\n");
        printf("4. Modify Product\n");
     printf("5. Delete Product\n");
        printf("6. Delete/Reduce Quantity\n");
        printf("7. Total and Average Value\n");
         printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
             case 3: searchProduct(); break;
         case 4: modifyProduct(); break;
            case 5: deleteProduct(); break;
            case 6: deleteQuantity(); break;
          case 7: totalAndAverage(); break;
            case 8: printf("\nExiting... Data saved successfully. \n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 8);

    return 0;
}