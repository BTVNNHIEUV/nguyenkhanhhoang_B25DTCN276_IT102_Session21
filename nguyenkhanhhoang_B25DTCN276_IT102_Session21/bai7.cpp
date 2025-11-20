#include <stdio.h>
#include <string.h>

struct Book{
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBooks(struct Book books[], int *n){
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++){
        printf("\nNhap thong tin sach thu %d:\n", i + 1);

        printf("Ma sach: ");
        fgets(books[i].id, sizeof(books[i].id), stdin);
        books[i].id[strcspn(books[i].id, "\n")] = '\0';

        printf("Ten sach: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';

        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);
        books[i].author[strcspn(books[i].author, "\n")] = '\0';

        printf("Gia tien: ");
        scanf("%f", &books[i].price);
        getchar();

        printf("The loai: ");
        fgets(books[i].category, sizeof(books[i].category), stdin);
        books[i].category[strcspn(books[i].category, "\n")] = '\0';
    }
}

void displayBooks(struct Book books[], int n){
    printf("\n===== DANH SACH SACH =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %s\n", books[i].id);
        printf("Ten sach: %s\n", books[i].title);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia tien: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].category);
    }
}

void addBook(struct Book books[], int *n){
    int pos;
    printf("Nhap vi tri muon them: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n){
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = *n; i > pos; i--){
        books[i] = books[i - 1];
    }

    printf("\nNhap thong tin sach moi:\n");

    printf("Ma sach: ");
    fgets(books[pos].id, sizeof(books[pos].id), stdin);
    books[pos].id[strcspn(books[pos].id, "\n")] = '\0';

    printf("Ten sach: ");
    fgets(books[pos].title, sizeof(books[pos].title), stdin);
    books[pos].title[strcspn(books[pos].title, "\n")] = '\0';

    printf("Tac gia: ");
    fgets(books[pos].author, sizeof(books[pos].author), stdin);
    books[pos].author[strcspn(books[pos].author, "\n")] = '\0';

    printf("Gia tien: ");
    scanf("%f", &books[pos].price);
    getchar();

    printf("The loai: ");
    fgets(books[pos].category, sizeof(books[pos].category), stdin);
    books[pos].category[strcspn(books[pos].category, "\n")] = '\0';

    (*n)++;
}

void deleteBook(struct Book books[], int *n) {
    char idDelete[20];
    printf("Nhap ma sach can xoa: ");
    getchar();
    fgets(idDelete, sizeof(idDelete), stdin);
    idDelete[strcspn(idDelete, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, idDelete) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }

    for (int i = index; i < *n - 1; i++) {
        books[i] = books[i + 1];
    }

    (*n)--;
    printf("Da xoa sach thanh cong!\n");
}

void updateBook(struct Book books[], int n) {
    char idUpdate[20];
    printf("Nhap ma sach can cap nhat: ");
    getchar();
    fgets(idUpdate, sizeof(idUpdate), stdin);
    idUpdate[strcspn(idUpdate, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, idUpdate) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }

    printf("Nhap thong tin moi:\n");

    printf("Ten sach: ");
    fgets(books[index].title, sizeof(books[index].title), stdin);
    books[index].title[strcspn(books[index].title, "\n")] = '\0';

    printf("Tac gia: ");
    fgets(books[index].author, sizeof(books[index].author), stdin);
    books[index].author[strcspn(books[index].author, "\n")] = '\0';

    printf("Gia tien: ");
    scanf("%f", &books[index].price);
    getchar();

    printf("The loai: ");
    fgets(books[index].category, sizeof(books[index].category), stdin);
    books[index].category[strcspn(books[index].category, "\n")] = '\0';

    printf("Cap nhat thanh cong!\n");
}

void sortBooks(struct Book books[], int n, int type) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int check = (type == 1 && books[i].price > books[j].price) ||
                        (type == 2 && books[i].price < books[j].price);

            if (check) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }

    printf("Sap xep thanh cong!\n");
}

void searchBook(struct Book books[], int n) {
    char keyword[100];
    printf("Nhap ten sach can tim: ");
    getchar();
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    printf("\nKet qua tim kiem:\n");
    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strstr(books[i].title, keyword) != NULL) {
            printf("Ma: %s - Ten: %s - Tac gia: %s - Gia: %.2f - The loai: %s\n",
                   books[i].id, books[i].title, books[i].author,
                   books[i].price, books[i].category);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sach!\n");
    }
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    while (1) {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (1. Tang | 2. Giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputBooks(books, &n); break;
            case 2: displayBooks(books, n); break;
            case 3: addBook(books, &n); break;
            case 4: deleteBook(books, &n); break;
            case 5: updateBook(books, n); break;
            case 6: {
                int type;
                printf("Chon kieu sap xep: ");
                scanf("%d", &type);
                sortBooks(books, n, type);
                break;
            }
            case 7: searchBook(books, n); break;
            case 8: 
                printf("Thoat chuong trinh!\n");
                return 0;

            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

