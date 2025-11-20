#include <stdio.h>

struct Address {
    char street[100];
    char city[50];
    int zip;
};

struct Person {
    char name[50];
    int age;
    struct Address address;
};

int main() {

    struct Person person1;

    printf("Nhap ten nguoi: ");
    fgets(person1.name, 50, stdin);

    printf("Nhap tuoi: ");
    scanf("%d", &person1.age);
    getchar(); 

    printf("Nhap ten duong: ");
    fgets(person1.address.street, 100, stdin);

    printf("Nhap thanh pho: ");
    fgets(person1.address.city, 50, stdin);

    printf("Nhap ma buu dien: ");
    scanf("%d", &person1.address.zip);

    printf("\n===== THONG TIN NGUOI =====\n");
    printf("Ten: %s", person1.name);
    printf("Tuoi: %d\n", person1.age);

    printf("===== DIA CHI =====\n");
    printf("Duong: %s", person1.address.street);
    printf("Thanh pho: %s", person1.address.city);
    printf("Ma buu dien: %d\n", person1.address.zip);

    return 0;
}

