#include <stdio.h>
#include <string.h>
#define MAX 100

typedef struct {
    char ma[20];
    char ten[50];
    float giaNhap;
    float giaBan;
    int soLuong;
} SanPham;

void nhap1SP(SanPham *sp);
void nhapDanhSach(SanPham a[], int *n, float *doanhThu);
void xuat1SP(SanPham sp);
void xuatDanhSach(SanPham a[], int n);

int timTheoMa(SanPham a[], int n, char ma[]);
void nhapSanPham(SanPham a[], int *n, float *doanhThu);

void capNhat(SanPham a[], int n);

void sapXepTang(SanPham a[], int n);
void sapXepGiam(SanPham a[], int n);

void timKiem(SanPham a[], int n);

void banSanPham(SanPham a[], int n, float *doanhThu);

int main() {
    SanPham ds[MAX];
    int n = 0;
    float doanhThu = 0;

    int choice;

    do {
        printf("\n=============== MENU ================\n");
        printf("1. Nhap danh sach san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (co gop so luong)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (tang/giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                nhapDanhSach(ds, &n, &doanhThu);
                break;
            case 2:
                xuatDanhSach(ds, n);
                break;
            case 3:
                nhapSanPham(ds, &n, &doanhThu);
                break;
            case 4:
                capNhat(ds, n);
                break;
            case 5: {
                int op;
                printf("1. Tang dan\n2. Giam dan\nChon: ");
                scanf("%d", &op);
                if (op == 1) sapXepTang(ds, n);
                else sapXepGiam(ds, n);
                break;
            }
            case 6:
                timKiem(ds, n);
                break;
            case 7:
                banSanPham(ds, n, &doanhThu);
                break;
            case 8:
                printf("Doanh thu hien tai: %.2f\n", doanhThu);
                break;
            case 0:
                printf("Thoat chuong trinh...\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

void nhap1SP(SanPham *sp) {
    printf("Nhap ma san pham: ");
    fgets(sp->ma, 20, stdin);
    sp->ma[strcspn(sp->ma, "\n")] = 0;

    printf("Nhap ten san pham: ");
    fgets(sp->ten, 50, stdin);
    sp->ten[strcspn(sp->ten, "\n")] = 0;

    printf("Nhap gia nhap: ");
    scanf("%f", &sp->giaNhap);

    printf("Nhap gia ban: ");
    scanf("%f", &sp->giaBan);

    printf("Nhap so luong: ");
    scanf("%d", &sp->soLuong);
    getchar();
}

void nhapDanhSach(SanPham a[], int *n, float *doanhThu) {
    printf("Nhap so luong san pham: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n--- San pham %d ---\n", i + 1);
        nhap1SP(&a[i]);
        *doanhThu -= a[i].soLuong * a[i].giaNhap; 
    }
}

void xuat1SP(SanPham sp) {
    printf("%-10s | %-20s | %8.2f | %8.2f | %5d\n",
           sp.ma, sp.ten, sp.giaNhap, sp.giaBan, sp.soLuong);
}

void xuatDanhSach(SanPham a[], int n) {
    printf("\n===== DANH SACH SAN PHAM =====\n");
    for (int i = 0; i < n; i++) {
        xuat1SP(a[i]);
    }
}

int timTheoMa(SanPham a[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].ma, ma) == 0)
            return i;
    }
    return -1;
}

void nhapSanPham(SanPham a[], int *n, float *doanhThu) {
    SanPham sp;
    printf("Nhap san pham:\n");
    nhap1SP(&sp);

    int pos = timTheoMa(a, *n, sp.ma);

    if (pos != -1) {
        printf("San pham da ton tai ? Tang so luong\n");
        a[pos].soLuong += sp.soLuong;
    } else {
        a[*n] = sp;
        (*n)++;
    }

    *doanhThu -= sp.soLuong * sp.giaNhap;  
}

void capNhat(SanPham a[], int n) {
    char ma[20];
    printf("Nhap ma san pham can cap nhat: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timTheoMa(a, n, ma);

    if (pos == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Nhap thong tin moi:\n");
    nhap1SP(&a[pos]);
}

void sapXepTang(SanPham a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].giaBan > a[j].giaBan) {
                SanPham temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
    printf("Da sap xep tang dan!\n");
}

void sapXepGiam(SanPham a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].giaBan < a[j].giaBan) {
                SanPham temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
    printf("Da sap xep giam dan!\n");
}

void timKiem(SanPham a[], int n) {
    char key[50];
    printf("Nhap ten san pham can tim: ");
    fgets(key, 50, stdin);
    key[strcspn(key, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(a[i].ten, key) != NULL) {
            xuat1SP(a[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay san pham!\n");
}

void banSanPham(SanPham a[], int n, float *doanhThu) {
    char ma[20];
    printf("Nhap ma san pham can ban: ");
    fgets(ma, 20, stdin);
    ma[strcspn(ma, "\n")] = 0;

    int pos = timTheoMa(a, n, ma);

    if (pos == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    if (a[pos].soLuong == 0) {
        printf("San pham da het hang!\n");
        return;
    }

    int slBan;
    printf("Nhap so luong muon ban: ");
    scanf("%d", &slBan);
    getchar();

    if (slBan > a[pos].soLuong) {
        printf("Khong con du hang!\n");
        return;
    }

    a[pos].soLuong -= slBan;

    *doanhThu += slBan * a[pos].giaBan;

    printf("Ban thanh cong! Doanh thu +%.2f\n", slBan * a[pos].giaBan);
}

