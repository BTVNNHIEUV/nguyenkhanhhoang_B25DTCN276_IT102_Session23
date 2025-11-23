#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct SinhVien {
    char maSV[20];
    char hoTen[50];
    struct Date ngaySinh;
    char diaChi[100];
    char dienThoai[20];
};

void nhapDanhSach(struct SinhVien sv[], int *n) {
    printf("Nhap so sinh vien: ");
    scanf("%d", n);
    fflush(stdin);

    for (int i = 0; i < *n; i++) {
        printf("Ma sinh vien: ");
        fgets(sv[i].maSV, sizeof(sv[i].maSV), stdin);

        printf("Ho va ten: ");
        fgets(sv[i].hoTen, sizeof(sv[i].hoTen), stdin);

        printf("Ngay sinh (dd mm yyyy): ");
        scanf("%d %d %d", &sv[i].ngaySinh.day, &sv[i].ngaySinh.month, &sv[i].ngaySinh.year);
        fflush(stdin);

        printf("Dia chi: ");
        fgets(sv[i].diaChi, sizeof(sv[i].diaChi), stdin);

        printf("Dien thoai: ");
        fgets(sv[i].dienThoai, sizeof(sv[i].dienThoai), stdin);
    }
}

void hienThi(struct SinhVien sv[], int n) {
    if (n == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("%s", sv[i].maSV);
        printf("%s", sv[i].hoTen);
        printf("%02d/%02d/%04d\n", sv[i].ngaySinh.day, sv[i].ngaySinh.month, sv[i].ngaySinh.year);
        printf("%s", sv[i].diaChi);
        printf("%s", sv[i].dienThoai);
        printf("\n");
    }
}

void themSinhVien(struct SinhVien sv[], int *n) {
    fflush(stdin);
    printf("Ma sinh vien: ");
    fgets(sv[*n].maSV, sizeof(sv[*n].maSV), stdin);

    printf("Ho va ten: ");
    fgets(sv[*n].hoTen, sizeof(sv[*n].hoTen), stdin);

    printf("Ngay sinh (dd mm yyyy): ");
    scanf("%d %d %d", &sv[*n].ngaySinh.day, &sv[*n].ngaySinh.month, &sv[*n].ngaySinh.year);
    fflush(stdin);

    printf("Dia chi: ");
    fgets(sv[*n].diaChi, sizeof(sv[*n].diaChi), stdin);

    printf("Dien thoai: ");
    fgets(sv[*n].dienThoai, sizeof(sv[*n].dienThoai), stdin);

    (*n)++;
}

int timTheoMa(struct SinhVien sv[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strstr(sv[i].maSV, ma) != NULL)
            return i;
    }
    return -1;
}

void xoaSinhVien(struct SinhVien sv[], int *n) {
    if (*n == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can xoa: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(sv, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay ma sinh vien.\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        sv[i] = sv[i + 1];

    (*n)--;
    printf("Da xoa.\n");
}

void capNhatSinhVien(struct SinhVien sv[], int n) {
    if (n == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(sv, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien.\n");
        return;
    }

    fflush(stdin);
    printf("Ho va ten moi: ");
    fgets(sv[pos].hoTen, sizeof(sv[pos].hoTen), stdin);

    printf("Ngay sinh moi (dd mm yyyy): ");
    scanf("%d %d %d", &sv[pos].ngaySinh.day, &sv[pos].ngaySinh.month, &sv[pos].ngaySinh.year);
    fflush(stdin);

    printf("Dia chi moi: ");
    fgets(sv[pos].diaChi, sizeof(sv[pos].diaChi), stdin);

    printf("Dien thoai moi: ");
    fgets(sv[pos].dienThoai, sizeof(sv[pos].dienThoai), stdin);

    printf("Da cap nhat.\n");
}

void sapXepTheoTen(struct SinhVien sv[], int n) {
    struct SinhVien temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(sv[i].hoTen, sv[j].hoTen) > 0) {
                temp = sv[i];
                sv[i] = sv[j];
                sv[j] = temp;
            }
        }
    }
    printf("Da sap xep.\n");
}

void timKiem(struct SinhVien sv[], int n) {
    if (n == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma sinh vien can tim: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(sv, n, ma);
    if (pos == -1) {
        printf("Khong tim thay sinh vien.\n");
        return;
    }

    printf("%s", sv[pos].maSV);
    printf("%s", sv[pos].hoTen);
    printf("%02d/%02d/%04d\n", sv[pos].ngaySinh.day, sv[pos].ngaySinh.month, sv[pos].ngaySinh.year);
    printf("%s", sv[pos].diaChi);
    printf("%s", sv[pos].dienThoai);
}

int main() {
    struct SinhVien sv[100];
    int n = 0;
    int chon;

    while (1) {
        printf("1. Nhap thong tin sinh vien\n");
        printf("2. Hien thi thong tin sinh vien\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat sinh vien\n");
        printf("6. Sap xep theo ho ten\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Chon: ");
        scanf("%d", &chon);
        fflush(stdin);

        switch (chon) {
            case 1: nhapDanhSach(sv, &n); break;
            case 2: hienThi(sv, n); break;
            case 3: themSinhVien(sv, &n); break;
            case 4: xoaSinhVien(sv, &n); break;
            case 5: capNhatSinhVien(sv, n); break;
            case 6: sapXepTheoTen(sv, n); break;
            case 7: timKiem(sv, n); break;
            case 8: exit(0);
        }
    }

    return 0;
}

