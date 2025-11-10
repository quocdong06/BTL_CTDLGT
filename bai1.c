#include <stdio.h>      // Thư viện nhập xuất (printf, scanf)
#include <stdlib.h>     // Thư viện cấp phát động (malloc, free)
#include <stdbool.h>    // Thư viện để dùng kiểu bool (true/false)


// ========================
// CẤU TRÚC NODE DANH SÁCH VÒNG
// ========================
typedef struct Node {
    int data;            // Dữ liệu của một Node
    struct Node *next;   // Con trỏ trỏ sang Node kế tiếp
} Node;


// ========================
// HÀM TẠO MỘT NODE MỚI
// ========================
Node* createNode(int value) {
    Node* p = (Node*)malloc(sizeof(Node)); // Cấp phát bộ nhớ cho node mới
    p->data = value;                       // Gán dữ liệu
    p->next = NULL;                        // Ban đầu chưa nối với ai
    return p;                              // Trả về node
}


// ========================
// THÊM MỘT PHẦN TỬ VÀO DANH SÁCH VÒNG
// ========================
void insert(Node** head, int value) {
    Node* newNode = createNode(value);    // Tạo node mới

    if (*head == NULL) {                  // Nếu danh sách rỗng
        *head = newNode;                  // Node mới là head
        newNode->next = newNode;          // Trỏ tới chính nó → danh sách vòng
    } else {
        Node* temp = *head;

        while (temp->next != *head)       // Duyệt đến node cuối
            temp = temp->next;

        temp->next = newNode;             // Nối node cuối → newNode
        newNode->next = *head;            // newNode trỏ lại head → vòng
    }
}


// ========================
// HIỂN THỊ DANH SÁCH
// ========================
void display(Node* head) {
    if (head == NULL) {
        printf("\n>>> Danh sach rong!\n");
        return;
    }

    printf("\n===== DANH SACH =====\n");
    Node* p = head;
    int pos = 1;

    do {
        printf("Vi tri %d: %d\n", pos++, p->data);  // In vị trí + giá trị
        p = p->next;
    } while (p != head);                           // Dừng khi quay lại đầu

    printf("=====================\n");
}


// ========================
// 2.HÀM KIỂM TRA SỐ NGUYÊN TỐ
// ========================
bool isPrime(int n) {
    if (n < 2) return false;        // <2 không phải số nguyên tố
    for (int i = 2; i * i <= n; i++) // Duyệt từ 2 đến căn bậc 2
        if (n % i == 0)
            return false;
    return true;
}


// ========================
// IN RA VỊ TRÍ CHỨA SỐ NGUYÊN TỐ
// ========================
void checkPrimePositions(Node* head) {
    if (head == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }

    Node* p = head;
    int pos = 1;
    bool found = false;

    printf("\n===== CAC SO NGUYEN TO =====\n");

    do {
        if (isPrime(p->data)) {           // Nếu là số nguyên tố
            printf("Vi tri %d: %d\n", pos, p->data);
            found = true;
        }
        pos++;
        p = p->next;
    } while (p != head);

    if (!found)
        printf("Khong co so nguyen to!\n");

    printf("=================================\n");
}


// ========================
//3. XÓA PHẦN TỬ Ở VỊ TRÍ 5 NẾU GIÁ TRỊ = 0
// ========================
void deleteIfPosition5IsZero(Node** head) {
    if (*head == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }

    Node *p = *head, *prev = NULL;
    int pos = 1;

    do {
        if (pos == 5) {   // Khi tới vị trí thứ 5

            if (p->data == 0) {
                printf("\nVi tri 5 = 0 → Xoa!\n");

                if (p == *head) {  // Nếu vị trí 5 trùng với head
                    Node* last = *head;

                    while (last->next != *head) // Tìm node cuối
                        last = last->next;

                    *head = (*head)->next; // Dời head sang node sau
                    last->next = *head;    // Node cuối trỏ về head mới

                    free(p);               // Giải phóng node
                } else {
                    prev->next = p->next; // Bỏ qua node thứ 5
                    free(p);
                }
            } else {
                printf("\nVi tri 5 khong bang 0.\n");
            }
            return;
        }

        prev = p;
        p = p->next;
        pos++;

    } while (p != *head);

    printf("\nDanh sach khong co vi tri 5!\n");
}


// ========================
// 4.XÓA TẤT CẢ SỐ ÂM – VÀ IN CÁC SỐ ĐÃ XOÁ
// ========================
void deleteNegative(Node** head) {
    if (*head == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }

    printf("\n>>> CAC SO AM BI XOA: ");

    Node *curr = *head, *prev = NULL;
    int count = 0;

    // Trường hợp head là số âm
    while (*head && (*head)->data < 0) {
        printf("%d ", (*head)->data);
        count++;

        Node* last = *head;
        while (last->next != *head)
            last = last->next;

        if ((*head)->next == *head) { // Chỉ còn 1 phần tử
            free(*head);
            *head = NULL;
            printf("\nTat ca phan tu deu bi xoa!\n");
            return;
        }

        Node* temp = *head;
        *head = (*head)->next;
        last->next = *head;
        free(temp);
    }

    if (*head == NULL) {
        printf("\nTat ca phan tu deu bi xoa!\n");
        return;
    }

    prev = *head;
    curr = (*head)->next;

    while (curr != *head) {  // Duyệt toàn danh sách
        if (curr->data < 0) { // Nếu số âm → xóa
            printf("%d ", curr->data);
            count++;

            prev->next = curr->next;
            free(curr);
            curr = prev->next;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (count == 0)
        printf("Khong co so am nao bi xoa!");

    printf("\n>>> Danh sach sau khi xoa so am:\n");
}


// ========================
// 5.SẮP XẾP DANH SÁCH TĂNG DẦN
// ========================
void sortAscending(Node* head) {
    if (head == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }

    Node* i = head;
    Node* j;

    do {
        j = i->next;

        while (j != head) {     // So sánh từng cặp
            if (i->data > j->data) {
                int t = i->data;
                i->data = j->data;
                j->data = t;
            }
            j = j->next;
        }

        i = i->next;

    } while (i != head);

    printf("\n>>> Danh sach da sap xep tang dan!\n");
}


// ========================
// 6.ÂM TRƯỚC GIẢM DẦN – DƯƠNG SAU TĂNG DẦN
// ========================
void sortNegativeDescPositiveAsc(Node* head) {
    if (head == NULL) {
        printf("\nDanh sach rong!\n");
        return;
    }

    int neg[100], pos[100];
    int nNeg = 0, nPos = 0;

    Node* p = head;

    do {
        if (p->data < 0) neg[nNeg++] = p->data;
        else pos[nPos++] = p->data;
        p = p->next;
    } while (p != head);

    // Sắp xếp âm giảm dần
    for (int i = 0; i < nNeg - 1; i++)
        for (int j = i + 1; j < nNeg; j++)
            if (neg[i] < neg[j]) {
                int t = neg[i]; neg[i] = neg[j]; neg[j] = t;
            }

    // Sắp xếp dương tăng dần
    for (int i = 0; i < nPos - 1; i++)
        for (int j = i + 1; j < nPos; j++)
            if (pos[i] > pos[j]) {
                int t = pos[i]; pos[i] = pos[j]; pos[j] = t;
            }

    p = head;
    int idx = 0;

    while (idx < nNeg) {
        p->data = neg[idx++];
        p = p->next;
    }

    idx = 0;

    while (idx < nPos) {
        p->data = pos[idx++];
        p = p->next;
    }

    printf("\n>>> Da sap xep: Am truoc (giam dan), duong sau (tang dan)!\n");
}


// ========================
// 7.HIỂN THỊ DANH SÁCH
// ========================
void displayAll(Node* head) {
    display(head);
}


// ========================
// MENU CHƯƠNG TRÌNH
// ========================
int main() {
    Node* head = NULL;
    int choice, value, n;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Tao danh sach\n");
        printf("2. Kiem tra va in vi tri so nguyen to\n");
        printf("3. Kiem tra vi tri 5 co = 0 khong \n");
        printf("4. Xoa tat ca so am \n");
        printf("5. Sap xep tang dan\n");
        printf("6. Sap xep: am giam – duong tang\n");
        printf("7. Hien thi danh sach\n");
        printf("0. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Nhap so phan tu: ");
                scanf("%d", &n);

                for (int i = 1; i <= n; i++) {
                    printf("Nhap phan tu %d: ", i);
                    scanf("%d", &value);
                    insert(&head, value);
                }

                display(head);
                break;

            case 2:
                checkPrimePositions(head);
                break;

            case 3:
                deleteIfPosition5IsZero(&head);
                display(head);
                break;

            case 4:
                deleteNegative(&head);
                display(head);
                break;

            case 5:
                sortAscending(head);
                display(head);
                break;

            case 6:
                sortNegativeDescPositiveAsc(head);
                display(head);
                break;

            case 7:
                displayAll(head);
                break;

            case 0:
                printf("\nThoat chuong trinh!\n");
                break;

            default:
                printf("\nLua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}
