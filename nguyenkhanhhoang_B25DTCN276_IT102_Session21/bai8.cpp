#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[100];
    float importPrice;
    float sellPrice;
    int quantity;
};

int findProduct(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void inputProducts(struct Product products[], int *n, float *revenue) {
    printf("Nhap so luong san pham: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\nNhap thong tin san pham thu %d:\n", i + 1);

        printf("Ma san pham: ");
        fgets(products[i].id, sizeof(products[i].id), stdin);
        products[i].id[strcspn(products[i].id, "\n")] = '\0';

        printf("Ten san pham: ");
        fgets(products[i].name, sizeof(products[i].name), stdin);
        products[i].name[strcspn(products[i].name, "\n")] = '\0';

        printf("Gia nhap: ");
        scanf("%f", &products[i].importPrice);

        printf("Gia ban: ");
        scanf("%f", &products[i].sellPrice);

        printf("So luong: ");
        scanf("%d", &products[i].quantity);
        getchar();

        *revenue -= products[i].quantity * products[i].importPrice;
    }
}

void displayProducts(struct Product products[], int n) {
    printf("\n===== DANH SACH SAN PHAM =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSan pham %d:\n", i + 1);
        printf("Ma sp: %s\n", products[i].id);
        printf("Ten sp: %s\n", products[i].name);
        printf("Gia nhap: %.2f\n", products[i].importPrice);
        printf("Gia ban: %.2f\n", products[i].sellPrice);
        printf("So luong: %d\n", products[i].quantity);
    }
}

void importProduct(struct Product products[], int *n, float *revenue) {
    char id[20];
    printf("Nhap ma san pham: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int index = findProduct(products, *n, id);

    if (index != -1) {
        int addQty;
        printf("San pham da ton tai! Nhap so luong tang them: ");
        scanf("%d", &addQty);

        products[index].quantity += addQty;
        *revenue -= addQty * products[index].importPrice;

        printf("Da cap nhat so luong san pham!\n");
    } else {
        // Them moi
        index = *n;

        strcpy(products[index].id, id);

        printf("Ten san pham: ");
        getchar();
        fgets(products[index].name, sizeof(products[index].name), stdin);
        products[index].name[strcspn(products[index].name, "\n")] = '\0';

        printf("Gia nhap: ");
        scanf("%f", &products[index].importPrice);

        printf("Gia ban: ");
        scanf("%f", &products[index].sellPrice);

        printf("So luong: ");
        scanf("%d", &products[index].quantity);

        // doanh thu giam khi nhap
        *revenue -= products[index].quantity * products[index].importPrice;

        (*n)++;
        printf("Da them san pham moi!\n");
    }
}

void updateProduct(struct Product products[], int n) {
    char id[20];
    printf("Nhap ma san pham can cap nhat: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int index = findProduct(products, n, id);

    if (index == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Ten moi: ");
    fgets(products[index].name, sizeof(products[index].name), stdin);
    products[index].name[strcspn(products[index].name, "\n")] = '\0';

    printf("Gia nhap moi: ");
    scanf("%f", &products[index].importPrice);

    printf("Gia ban moi: ");
    scanf("%f", &products[index].sellPrice);

    printf("Cap nhat thanh cong!\n");
}

void sortProducts(struct Product products[], int n, int type) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int check = (type == 1 && products[i].sellPrice > products[j].sellPrice) ||
                        (type == 2 && products[i].sellPrice < products[j].sellPrice);

            if (check) {
                struct Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void searchProduct(struct Product products[], int n) {
    char keyword[100];
    printf("Nhap ten san pham can tim: ");
    getchar();
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    int found = 0;
    printf("\nKet qua tim kiem:\n");

    for (int i = 0; i < n; i++) {
        if (strstr(products[i].name, keyword) != NULL) {
            printf("Ma: %s - Ten: %s - Gia ban: %.2f - SL: %d\n",
                   products[i].id, products[i].name,
                   products[i].sellPrice, products[i].quantity);
            found = 1;
        }
    }

    if (!found) printf("Khong tim thay san pham!\n");
}

void sellProduct(struct Product products[], int n, float *revenue) {
    char id[20];
    printf("Nhap ma san pham ban: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int index = findProduct(products, n, id);

    if (index == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    if (products[index].quantity == 0) {
        printf("Het hang!\n");
        return;
    }

    int qty;
    printf("Nhap so luong muon ban: ");
    scanf("%d", &qty);

    if (qty > products[index].quantity) {
        printf("Khong con du hang!\n");
        return;
    }

    products[index].quantity -= qty;

    *revenue += qty * products[index].sellPrice;

    printf("Ban thanh cong!\n");
}

int main() {
    struct Product products[100];
    int n = 0;
    float revenue = 0;
    int choice;

    while (1) {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them hoac tang so luong)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (1. Tang | 2. Giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputProducts(products, &n, &revenue); break;
            case 2: displayProducts(products, n); break;
            case 3: importProduct(products, &n, &revenue); break;
            case 4: updateProduct(products, n); break;
            case 5: {
                int type;
                printf("Chon kieu sap xep: ");
                scanf("%d", &type);
                sortProducts(products, n, type);
                break;
            }
            case 6: searchProduct(products, n); break;
            case 7: sellProduct(products, n, &revenue); break;
            case 8: printf("Doanh thu hien tai: %.2f\n", revenue); break;
            case 9: 
                printf("Thoat chuong trinh!\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

