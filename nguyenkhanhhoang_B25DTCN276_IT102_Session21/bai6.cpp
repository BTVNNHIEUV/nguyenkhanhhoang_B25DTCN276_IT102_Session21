#include <stdio.h>
#include <string.h>

struct Student{
    char name[50];
    int age;
    float grade;
};
int searchStudent(struct Student students[], int n, char target[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, target) == 0) {
            return i;
        }
    }
    return -1;
}

int main(){
    struct Student students[5];
    char searchName[50];

    printf("Nhap thong tin 5 hoc sinh:\n");
    for(int i = 0; i < 5; i++){
        printf("\nHoc sinh %d:\n", i + 1);

        printf("Ten: ");
        fflush(stdin);
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0'; // Xoá '\n'

        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("Diem trung binh: ");
        scanf("%f", &students[i].grade);

        getchar();
    }
    printf("\nNhap ten hoc sinh can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    int index = searchStudent(students, 5, searchName);

    if(index != -1){
        printf("\n==> Tim thay hoc sinh:\n");
        printf("Ten: %s\n", students[index].name);
        printf("Tuoi: %d\n", students[index].age);
        printf("Diem trung binh: %.2f\n", students[index].grade);
    }else{
        printf("\nKhong tim thay hoc sinh co ten \"%s\".\n", searchName);
    }

    return 0;
}

