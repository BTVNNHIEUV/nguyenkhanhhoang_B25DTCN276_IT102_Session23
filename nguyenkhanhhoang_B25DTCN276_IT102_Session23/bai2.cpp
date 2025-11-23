#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact list[], int *n) {
    fflush(stdin);
    fgets(list[*n].name, sizeof(list[*n].name), stdin);
    fgets(list[*n].phoneNumber, sizeof(list[*n].phoneNumber), stdin);
    fgets(list[*n].email, sizeof(list[*n].email), stdin);
    (*n)++;
}

void displayContacts(struct Contact list[], int n) {
    if (n == 0) {
        printf("Danh ba rong!\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("%s", list[i].name);
        printf("%s", list[i].phoneNumber);
        printf("%s", list[i].email);
    }
}

void searchByName(struct Contact list[], int n) {
    if (n == 0) {
        printf("Danh ba rong!\n");
        return;
    }
    char key[50];
    fflush(stdin);
    fgets(key, sizeof(key), stdin);
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(list[i].name, key) != NULL) {
            printf("%s", list[i].name);
            printf("%s", list[i].phoneNumber);
            printf("%s", list[i].email);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay lien he!\n");
}

void deleteByName(struct Contact list[], int *n) {
    if (*n == 0) {
        printf("Danh ba rong!\n");
        return;
    }
    char key[50];
    fflush(stdin);
    fgets(key, sizeof(key), stdin);
    for (int i = 0; i < *n; i++) {
        if (strstr(list[i].name, key) != NULL) {
            for (int j = i; j < *n - 1; j++) {
                list[j] = list[j + 1];
            }
            (*n)--;
            printf("Da xoa lien he!\n");
            return;
        }
    }
    printf("Khong tim thay ten trong danh ba!\n");
}

int main() {
    struct Contact list[100];
    int n = 0;
    int choice;

    while (1) {
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1:
                addContact(list, &n);
                break;
            case 2:
                displayContacts(list, n);
                break;
            case 3:
                searchByName(list, n);
                break;
            case 4:
                deleteByName(list, &n);
                break;
            case 5:
                exit(0);
        }
    }

    return 0;
}

