#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void searchStudent(struct Student students[], int n, char keyword[]) {
    for (int i = 0; i < n; i++) {
        if (strstr(students[i].name, keyword) != NULL) {
            printf("\n==> Tim thay hoc sinh!\n");
            printf("Ten : %s", students[i].name);
            printf("Tuoi: %d\n", students[i].age);
            printf("Diem: %.2f\n", students[i].grade);
            return;
        }
    }
    printf("\nKhong tim thay hoc sinh voi ten: %s\n", keyword);
}

int main() {
    struct Student students[5];
    char keyword[50];

    for (int i = 0; i < 5; i++) {
        printf("Nhap thong tin hoc sinh thu %d:\n", i + 1);

        printf("Ten: ");
        fflush(stdin);
        fgets(students[i].name, sizeof(students[i].name), stdin);

        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("Diem trung binh: ");
        scanf("%f", &students[i].grade);

        getchar();
        printf("\n");
    }

    printf("Nhap ten hoc sinh can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    searchStudent(students, 5, keyword);

    return 0;
}

