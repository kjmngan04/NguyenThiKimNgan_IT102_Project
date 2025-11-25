#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char matId[10];  // ma vat tu
    char name[50];   // ten vat tu
    char unit[10];   // don vi vat tu(cai/kg/hop)
    int qty; // so luong ton kho
    int status;    // 1 = Active, trang thai 1: con su dung, 0: da het han
} Material;

// Ham nhap chuoi an toan
void inputString(char *str, int size, const char *label) {
    printf("%s", label);
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0'; // xoa newline
}

// Tìm vat tu theo ID
int findMaterial(Material arr[], int n, const char *id) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].matId, id) == 0) 
            return i;
    }
    return -1;
}

// F01: Thêm vat tu
void addMaterial(Material arr[], int *n) {
    Material m;
    printf("\n=== THEM VAT TU (F01) ===\n");

    inputString(m.matId, sizeof(m.matId), "Nhap matId: ");
    if (strlen(m.matId) == 0) {
        printf("? matId khong duoc rong!\n");
        return;
    }

    if (findMaterial(arr, *n, m.matId) != -1) {
        printf("? matId da ton tai!\n");
        return;
    }

    inputString(m.name, sizeof(m.name), "Nhap ten vat tu: ");
    if (strlen(m.name) == 0) {
        printf("? Ten vat tu khong duoc rong!\n");
        return;
    }

    inputString(m.unit, sizeof(m.unit), "Nhap don vi: ");
    if (strlen(m.unit) == 0) {
        printf("? Don vi khong duoc rong!\n");
        return;
    }

    printf("Nhap so luong: ");
    scanf("%d", &m.qty);
    getchar(); // clear buffer

    if (m.qty < 0) {
        printf("? So luong phai >= 0!\n");
        return;
    }

    m.status = 1;

    arr[*n] = m;
    (*n)++;

    printf("? Them thanh cong!\n");
}

// F02: Cap nhat vat tu
void updateMaterial(Material arr[], int n) {
    char id[20];
    printf("\n=== CAP NHAT VAT TU (F02) ===\n");

    inputString(id, sizeof(id), "Nhap matId can cap nhat: ");

    int pos = findMaterial(arr, n, id);
    if (pos == -1) {
        printf("? Khong tim thay matId!\n");
        return;
    }

    Material *m = &arr[pos];

    inputString(m->name, sizeof(m->name), "Nhap ten moi: ");
    if (strlen(m->name) == 0) {
        printf("? Ten vat tu khong duoc rong!\n");
        return;
    }

    inputString(m->unit, sizeof(m->unit), "Nhap don vi moi: ");
    if (strlen(m->unit) == 0) {
        printf("? Don vi khong duoc rong!\n");
        return;
    }

    printf("Nhap so luong moi: ");
    scanf("%d", &m->qty);
    getchar(); // clear buffer

    if (m->qty < 0) {
        printf("? So luong phai >= 0!\n");
        return;
    }

    printf("? Cap nhat thanh cong!\n");
}

// Hien thi danh sách
void displayList(Material arr[], int n) {
    printf("\n=== DANH SACH VAT TU ===\n");
    if (n == 0) {
        printf("(Danh sach rong)\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("%d) ID: %s | Name: %s | Unit: %s | Qty: %d | Status: %d\n",
               i + 1, arr[i].matId, arr[i].name, arr[i].unit, arr[i].qty, arr[i].status);
    }
}

int main() {
    Material list[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them vat tu (F01)\n");
        printf("2. Cap nhat vat tu (F02)\n");
        printf("3. Hien thi danh sach\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar(); // clear buffer

        switch (choice) {
            case 1: addMaterial(list, &n); break;
            case 2: updateMaterial(list, n); break;
            case 3: displayList(list, n); break;
            case 0: printf("Da thoat!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

