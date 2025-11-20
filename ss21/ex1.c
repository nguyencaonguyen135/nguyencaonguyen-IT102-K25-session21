#include <stdio.h>

struct Car {
    char model[50];
    int year;
    float price;
};

int main() {

    struct Car myCar;

    printf("Nhap ten mau xe: ");
    fgets(myCar.model, 50, stdin);

    printf("Nhap nam san xuat: ");
    scanf("%d", &myCar.year);

    printf("Nhap gia xe: ");
    scanf("%f", &myCar.price);

    printf("\n===== THONG TIN XE =====\n");
    printf("Mau xe: %s", myCar.model);
    printf("Nam san xuat: %d\n", myCar.year);
    printf("Gia xe: %.2f\n", myCar.price);

    return 0;
}

