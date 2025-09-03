#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCT 100

typedef struct {
    char productId[10];
    char categoryName[10];
    char productName[10];
    int quantity;
    int price;
} Product;

Product products[MAX_PRODUCT];
int productCount = 0;
int exitOrBack() {
    char choice;
    printf("\nGo back(b)? or Exit(0)?: ");
    getchar();
    scanf("%c", &choice);

    if (choice == '0') {
        printf("\nExiting program...\n");
        exit(0);
    }
    return 1;
}

void showAllProducts() {
    if (productCount == 0) {
        printf("\nDanh sach san pham trong!\n");
    } else {
        printf("\n**** All Products ****\n");
        printf("|----|--------------|------------------|------------------------|------------|------------|\n");
        printf("| ID |   Ma SP      | Loai hang        | Ten San Pham           |So Luong    | Gia        |\n");
        printf("|====|==============|==================|========================|============|============|\n");

        for (int i = 0; i < productCount; i++) {
            printf("| %-2d | %-12s | %-16s | %-22s | %-10d | %-10d |\n",
                   i + 1,
                   products[i].productId,
                   products[i].categoryName,
                   products[i].productName,
                   products[i].quantity,
                   products[i].price);
            printf("|----|--------------|------------------|------------------------|------------|------------|\n");
        }
    }
    exitOrBack();
}

void addNewProduct() {
    if (productCount >= MAX_PRODUCT) {
        printf("Danh sach san pham da day!\n");
        return;
    }

    Product p;
    getchar();
    printf("\nNhap ma san pham: ");
    fgets(p.productId, sizeof(p.productId), stdin);
    p.productId[strcspn(p.productId, "\n")] = '\0';

    printf("Nhap ten danh muc: ");
    fgets(p.categoryName, sizeof(p.categoryName), stdin);
    p.categoryName[strcspn(p.categoryName, "\n")] = '\0';

    printf("Nhap ten san pham: ");
    fgets(p.productName, sizeof(p.productName), stdin);
    p.productName[strcspn(p.productName, "\n")] = '\0';

    printf("Nhap so luong: ");
    scanf("%d", &p.quantity);

    printf("Nhap gia: ");
    scanf("%d", &p.price);

    products[productCount++] = p;

    printf("\nSan pham da duoc them thanh cong!\n");
    exitOrBack();
}

void editProduct() {
    if (productCount == 0) {
        printf("\nDanh sach san pham trong!\n");
        return;
    }

    char id[10];
    getchar();
    printf("\nNhap ma san pham muon sua: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int found = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nKhong tim thay san pham voi ma: %s\n", id);
        return;
    }

    printf("\nThong tin hien tai cua san pham:\n");
    printf("Ma SP      : %s\n", products[found].productId);
    printf("Loai hang  : %s\n", products[found].categoryName);
    printf("Ten SP     : %s\n", products[found].productName);
    printf("So luong   : %d\n", products[found].quantity);
    printf("Gia        : %d\n", products[found].price);

    printf("\nNhap thong tin moi (nhan Enter de giu nguyen):\n");

    char newProduct[50];

    printf("Loai hang moi: ");
    fgets(newProduct, sizeof(newProduct), stdin);
    newProduct[strcspn(newProduct, "\n")] = '\0';
    if (strlen(newProduct) > 0) strcpy(products[found].categoryName, newProduct);

    printf("Ten san pham moi: ");
    fgets(newProduct, sizeof(newProduct), stdin);
    newProduct[strcspn(newProduct, "\n")] = '\0';
    if (strlen(newProduct) > 0) strcpy(products[found].productName, newProduct);

    printf("So luong moi: ");
    fgets(newProduct, sizeof(newProduct), stdin);
    newProduct[strcspn(newProduct, "\n")] = '\0';
    if (strlen(newProduct) > 0) products[found].quantity = atoi(newProduct);

    printf("Gia moi: ");
    fgets(newProduct, sizeof(newProduct), stdin);
    newProduct[strcspn(newProduct, "\n")] = '\0';
    if (strlen(newProduct) > 0) products[found].price = atoi(newProduct);

    printf("\nSua thong tin san pham thanh cong!\n");
}


// Menu sản phẩm
void productMenu() {
    int choice;
    do {
        printf("\n*** PRODUCT MENU ***\n");
        printf("============================\n");
        printf("[1] Add A New Product\n");
        printf("[2] Show All Products\n");
        printf("[3] Edit Product \n");
        printf("[4] Search Product \n");
        printf("[5] Delete Product \n");
        printf("[0] Back to Admin Menu\n");
        printf("============================\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addNewProduct(); break;
            case 2: showAllProducts(); break;
            case 3: editProduct(); break;
            case 4: printf("Edit feature coming soon...\n"); break;
            case 5: printf("Delete feature coming soon...\n"); break;
            case 0: printf("\nReturning to Admin Menu...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);
}

// Menu Admin
void adminMenu() {
    int choice;
    do {
        printf("\n*** ADMIN MENU ***\n");
        printf("============================\n");
        printf("[1] Product Management\n");
        printf("[2] Classroom Management\n");
        printf("[3] Teacher Management\n");
        printf("[4] User Guideline\n");
        printf("[5] About Us\n");
        printf("[0] Back to Main Menu\n");
        printf("============================\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: productMenu(); break;
            case 2: printf("Classroom management coming soon...\n"); break;
            case 3: printf("Teacher management coming soon...\n"); break;
            case 4: printf("User guideline coming soon...\n"); break;
            case 5: printf("About us coming soon...\n"); break;
            case 0: printf("\nReturning to Main Menu...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);
}

// Menu chính
void menu() {
    int choice;
    do {
        printf("\n*** MAIN MENU ***\n");
        printf("============================\n");
        printf("[1] Admin\n");
        printf("[2] User\n");
        printf("[0] Exit Program\n");
        printf("============================\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: adminMenu(); break;
            case 2: printf("User role coming soon...\n"); break;
            case 0: printf("\nExiting program...\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);
}

int main() {
    menu();
    return 0;
}
