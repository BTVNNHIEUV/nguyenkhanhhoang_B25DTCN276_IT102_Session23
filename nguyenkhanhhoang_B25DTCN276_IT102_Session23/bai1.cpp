#include <stdio.h>
#include <stdlib.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void inputStudents(struct Student s[], int *n) {
    printf("Nhap so hoc sinh: ");
    scanf("%d", n);
    fflush(stdin);

    for (int i = 0; i < *n; i++) {
        printf("\n--- Hoc sinh %d ---\n", i + 1);

        printf("Nhap ten: ");
        fflush(stdin);
        fgets(s[i].name, sizeof(s[i].name), stdin);

        printf("Nhap tuoi: ");
        scanf("%d", &s[i].age);

        printf("Nhap diem: ");
        scanf("%f", &s[i].grade);
        fflush(stdin);
    }
}

void displayStudents(struct Student s[], int n) {
    if (n == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    printf("\n===== DANH SACH HOC SINH =====\n");
    for (int i = 0; i < n; i++) {
        printf("\nHoc sinh %d:\n", i + 1);
        printf("Ten: %s", s[i].name);
        printf("Tuoi: %d\n", s[i].age);
        printf("Diem: %.2f\n", s[i].grade);
    }
}

void averageGrade(struct Student s[], int n) {
    if (n == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++)
        sum += s[i].grade;

    printf("Diem trung binh cua tat ca hoc sinh: %.2f\n", sum / n);
}

int main() {
    struct Student students[100];
    int n = 0;
    int choice;

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh\n");
        printf("4. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1:
                inputStudents(students, &n);
                break;
            case 2:
                displayStudents(students, n);
                break;
            case 3:
                averageGrade(students, n);
                break;
            case 4:
                printf("Thoat chuong trinh.\n");
                exit(0);
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

