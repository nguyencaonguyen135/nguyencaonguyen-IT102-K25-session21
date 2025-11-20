#include <stdio.h>
#include <string.h>
#define MAX 100

typedef struct {
    char ma[20];
    char ten[50];
    char tacgia[50];
    float gia;
    char theloai[30];
} Sach;

void nhapSach(Sach *s);
void nhapDanhSach(Sach a[], int *n);
void xuatSach(Sach s);
void xuatDanhSach(Sach a[], int n);

void themSach(Sach a[], int *n, int vitri);
int timTheoMa(Sach a[], int n, char ma[]);
void xoaSach(Sach a[], int *n, char ma[]);
void capNhatSach(Sach a[], int n, char ma[]);

void sapXepGiaTang(Sach a[], int n);
void sapXepGiaGiam(Sach a[], int n);

void timTenSach(Sach a[], int n, char ten[]);

int main() {
    Sach ds[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n=============== MENU ================\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat thong tin sach theo ma\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                nhapDanhSach(ds, &n);
                break;

            case 2:
                xuatDanhSach(ds, n);
                break;

            case 3: {
                int vt;
                printf("Nhap vi tri muon chen (0 -> %d): ", n);
                scanf("%d", &vt);
                getchar();
                themSach(ds, &n, vt);
                break;
            }

            case 4: {
                char ma[20];
                printf("Nhap ma sach can xoa: ");
                fgets(ma, sizeof(ma), stdin);
                ma[strcspn(ma, "\n")] = 0;
                xoaSach(ds, &n, ma);
                break;
            }

            case 5: {
                char ma[20];
                printf("Nhap ma sach can cap nhat: ");
                fgets(ma, sizeof(ma), stdin);
                ma[strcspn(ma, "\n")] = 0;
                capNhatSach(ds, n, ma);
                break;
            }

            case 6: {
                int opt;
                printf("1. Tang dan\n2. Giam dan\nChon: ");
                scanf("%d", &opt);
                if (opt == 1) sapXepGiaTang(ds, n);
                else sapXepGiaGiam(ds, n);
                break;
            }

            case 7: {
                char t[50];
                printf("Nhap ten sach can tim: ");
                fgets(t, sizeof(t), stdin);
                t[strcspn(t, "\n")] = 0;
                timTenSach(ds, n, t);
                break;
            }

            case 0:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while(choice != 0);

    return 0;
}

void nhapSach(Sach *s) {
    printf("Nhap ma sach: ");
    fgets(s->ma, 20, stdin);
    s->ma[strcspn(s->ma, "\n")] = 0;

    printf("Nhap ten sach: ");
    fgets(s->ten, 50, stdin);
    s->ten[strcspn(s->ten, "\n")] = 0;

    printf("Nhap tac gia: ");
    fgets(s->tacgia, 50, stdin);
    s->tacgia[strcspn(s->tacgia, "\n")] = 0;

    printf("Nhap gia: ");
    scanf("%f", &s->gia);
    getchar();

    printf("Nhap the loai: ");
    fgets(s->theloai, 30, stdin);
    s->theloai[strcspn(s->theloai, "\n")] = 0;
}

void nhapDanhSach(Sach a[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n--- Sach %d ---\n", i+1);
        nhapSach(&a[i]);
    }
}

void xuatSach(Sach s) {
    printf("%-10s | %-20s | %-15s | %-8.2f | %-10s\n",
           s.ma, s.ten, s.tacgia, s.gia, s.theloai);
}

void xuatDanhSach(Sach a[], int n) {
    printf("\n===== DANH SACH SACH =====\n");
    for (int i = 0; i < n; i++) {
        xuatSach(a[i]);
    }
}

void themSach(Sach a[], int *n, int vitri) {
    if (vitri < 0 || vitri > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > vitri; i--) {
        a[i] = a[i-1];
    }

    printf("Nhap thong tin sach moi:\n");
    nhapSach(&a[vitri]);

    (*n)++;
}

int timTheoMa(Sach a[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].ma, ma) == 0)
            return i;
    }
    return -1;
}

void xoaSach(Sach a[], int *n, char ma[]) {
    int vt = timTheoMa(a, *n, ma);
    if (vt == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }

    for (int i = vt; i < *n - 1; i++) {
        a[i] = a[i+1];
    }
    (*n)--;
    printf("Da xoa sach!\n");
}

void capNhatSach(Sach a[], int n, char ma[]) {
    int vt = timTheoMa(a, n, ma);
    if (vt == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }
    printf("Nhap thong tin moi cho sach:\n");
    nhapSach(&a[vt]);
}

void sapXepGiaTang(Sach a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].gia > a[j].gia) {
                Sach tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
    printf("Da sap xep tang dan!\n");
}

void sapXepGiaGiam(Sach a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].gia < a[j].gia) {
                Sach tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
    printf("Da sap xep giam dan!\n");
}

void timTenSach(Sach a[], int n, char ten[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(a[i].ten, ten) != NULL) {
            xuatSach(a[i]);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay sach!\n");
}

