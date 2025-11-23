#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date{
    int day;
    int month;
    int year;
};

struct DonHang {
    char maDH[20];
    char tenKH[50];
    struct Date ngayDat;
    double tongTien;
    char trangThai[20];
};

void nhapDonHang(struct DonHang dh[], int *n) {
    printf("Nhap so don hang: ");
    scanf("%d", n);
    fflush(stdin);

    for (int i = 0; i < *n; i++) {
        printf("Ma don hang: ");
        fgets(dh[i].maDH, sizeof(dh[i].maDH), stdin);

        printf("Ten khach hang: ");
        fgets(dh[i].tenKH, sizeof(dh[i].tenKH), stdin);

        printf("Ngay dat (dd mm yyyy): ");
        scanf("%d %d %d", &dh[i].ngayDat.day, &dh[i].ngayDat.month, &dh[i].ngayDat.year);
        fflush(stdin);

        printf("Tong tien: ");
        scanf("%lf", &dh[i].tongTien);
        fflush(stdin);

        printf("Trang thai: ");
        fgets(dh[i].trangThai, sizeof(dh[i].trangThai), stdin);
    }
}

void hienThi(struct DonHang dh[], int n) {
    if (n == 0) {
        printf("Danh sach rong\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("%s", dh[i].maDH);
        printf("%s", dh[i].tenKH);
        printf("%02d/%02d/%04d\n", dh[i].ngayDat.day, dh[i].ngayDat.month, dh[i].ngayDat.year);
        printf("%.2lf\n", dh[i].tongTien);
        printf("%s", dh[i].trangThai);
        printf("\n");
    }
}

int timTheoMa(struct DonHang dh[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strstr(dh[i].maDH, ma) != NULL)
            return i;
    }
    return -1;
}

void capNhatTrangThai(struct DonHang dh[], int n) {
    if (n == 0) {
        printf("Danh sach rong\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma don hang: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(dh, n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang\n");
        return;
    }

    fflush(stdin);
    printf("Trang thai moi: ");
    fgets(dh[pos].trangThai, sizeof(dh[pos].trangThai), stdin);
}

void xoaDonHang(struct DonHang dh[], int *n) {
    if (*n == 0) {
        printf("Danh sach rong\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma can xoa: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(dh, *n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++)
        dh[i] = dh[i + 1];

    (*n)--;
}

void sapXepTheoTongTien(struct DonHang dh[], int n) {
    int chon;
    printf("1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &chon);

    struct DonHang temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((chon == 1 && dh[i].tongTien > dh[j].tongTien) ||
                (chon == 2 && dh[i].tongTien < dh[j].tongTien)) {
                temp = dh[i];
                dh[i] = dh[j];
                dh[j] = temp;
            }
        }
    }
}

void timKiem(struct DonHang dh[], int n) {
    if (n == 0) {
        printf("Danh sach rong\n");
        return;
    }

    char ma[20];
    fflush(stdin);
    printf("Nhap ma don hang: ");
    fgets(ma, sizeof(ma), stdin);

    int pos = timTheoMa(dh, n, ma);
    if (pos == -1) {
        printf("Khong tim thay don hang\n");
        return;
    }

    printf("%s", dh[pos].maDH);
    printf("%s", dh[pos].tenKH);
    printf("%02d/%02d/%04d\n", dh[pos].ngayDat.day, dh[pos].ngayDat.month, dh[pos].ngayDat.year);
    printf("%.2lf\n", dh[pos].tongTien);
    printf("%s", dh[pos].trangThai);
}

int main() {
    struct DonHang dh[100];
    int n = 0;
    int chon;

    while (1) {
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi don hang\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa don hang\n");
        printf("5. Sap xep theo tong tien\n");
        printf("6. Tim theo ma don hang\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &chon);
        fflush(stdin);

        switch (chon) {
            case 1: nhapDonHang(dh, &n); break;
            case 2: hienThi(dh, n); break;
            case 3: capNhatTrangThai(dh, n); break;
            case 4: xoaDonHang(dh, &n); break;
            case 5: sapXepTheoTongTien(dh, n); break;
            case 6: timKiem(dh, n); break;
            case 7: exit(0);
        }
    }

    return 0;
}

