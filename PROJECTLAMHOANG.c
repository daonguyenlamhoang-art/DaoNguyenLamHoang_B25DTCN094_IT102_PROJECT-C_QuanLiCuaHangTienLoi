#include <stdio.h>
#include <string.h>

struct Product {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

struct Transaction {
    char transId[20];
    char productId[10];
    char type[5];
    int amount;
    char date[15];
};

struct Product productList[100] = {
    {"P001", "Banh Mi Dong Goi", "Cai", 500, 1},
    {"P002", "Nuoc COCA", "Chai", 200, 1},
    {"P003", "My Tom Hao Hao", "Goi", 100, 1},
};
int productCount = 3;

struct Transaction transactionList[500];
int transactionCount = 0;

int containsDigit(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= '0' && str[i] <= '9') return 1;
    }
    return 0;
}

void toLowerCase(char *dest, const char *src) {
    int len = strlen(src);
    for (int i = 0; i < len; i++) {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        } else {
            dest[i] = src[i];
        }
    }
    dest[len] = '\0';
}

// CASE 1
void f01_AddProduct() {
    if (productCount >= 100) {
        printf("- Kho Hang Da Day! -\n");
        return;
    }

    struct Product p;
    char numStr[50]; 

    sprintf(p.productId, "P%03d", productCount + 1);
    printf("\n_____ THEM MOI SAN PHAM (Ma ID: %s) ______\n", p.productId);

    // Check Ten
    while (1) {
        printf("-> Moi Ban Nhap Ten San Pham: ");
        fflush(stdin);
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = '\0';

        if (strlen(p.name) == 0) {
            printf("=> LOI: Ten khong duoc < DE TRONG >!\n");
        } else if (p.name[0] == ' ') {
            printf("=> LOI: Ten khong duoc bat dau bang < DAU CACH >!\n");
        } else {
            break;
        }
    }

    // Check Don vi
    while (1) {
        printf("-> Moi Nhap Don Vi Tinh: ");
        fgets(p.unit, sizeof(p.unit), stdin);
        p.unit[strcspn(p.unit, "\n")] = '\0';

        if (strlen(p.unit) == 0) {
            printf("=> LOI: Don vi khong duoc < DE TRONG >\n");
        } else if (p.unit[0] == ' ') {
            printf("=> LOI: Don vi khong duoc bat dau bang < DAU CACH!\n");
        } else if (containsDigit(p.unit) == 1) {
            printf("=> LOI: Don vi tinh khong duoc < CHUA SO >!\n");
        } else {
            break;
        }
    }

    // Check So luong
    while (1) {
        printf("-> Moi Nhap So Luong Ton Kho [>0]: ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("=> LOI: Vui long nhap so < HOP LE >!\n");
        } else if (temp <= 0) {
            printf("=> LOI: So luong phai < LON HON 0 >!\n");
        } else {
            p.qty = temp;
            break;
        }
    }

    p.status = 1;
    productList[productCount] = p;
    productCount++;
    printf("=> THEM SAN PHAM THANH CONG!\n");
}

// CASE 2
void f02_UpdateProduct() {
    char idSearch[10];
    char numStr[50];

    printf("\n_____ CAP NHAT THONG TIN _____\n");

    while (1) {
        printf("-> Moi Nhap Ma ID Muon Sua: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc < DE TRONG >!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang < DAU CACH >!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: KHONG TIM THAY SAN PHAM!\n");
    } else {
        printf("Dang sua thong tin cho san pham: %s\n", productList[foundIndex].name);

        // Check Ten moi
        while (1) {
            printf("-> Moi Nhap Ten Moi San Pham: ");
            fflush(stdin); 
            fgets(productList[foundIndex].name, 50, stdin);
            productList[foundIndex].name[strcspn(productList[foundIndex].name, "\n")] = '\0';

            if (strlen(productList[foundIndex].name) == 0) {
                printf("=> LOI: Ten khong duoc < DE TRONG >!\n");
            } else if (productList[foundIndex].name[0] == ' ') {
                printf("=> LOI: Ten khong duoc bat dau bang < DAU CACH >!\n");
            } else {
                break;
            }
        }

        // Check Don vi moi
        while (1) {
            printf("-> Moi Nhap Don Vi: ");
            fgets(productList[foundIndex].unit, 10, stdin);
            productList[foundIndex].unit[strcspn(productList[foundIndex].unit, "\n")] = '\0';

            if (strlen(productList[foundIndex].unit) == 0) {
                printf("=> LOI: Don vi khong duoc < DE TRONG >!\n");
            } else if (productList[foundIndex].unit[0] == ' ') {
                printf("=> LOI: Ten khong duoc bat dau bang < DAU CACH >\n");
            } else if (containsDigit(productList[foundIndex].unit) == 1) {
                printf("=> LOI: Don vi tinh khong duoc < CHUA SO >!\n");
            } else {
                break;
            }
        }

        // Check So luong moi
        while (1) {
            printf("-> Moi Nhap So Luong: ");
            fgets(numStr, sizeof(numStr), stdin);
            numStr[strcspn(numStr, "\n")] = '\0';

            int temp = 0;
            int check = sscanf(numStr, "%d", &temp);

            if (check != 1) {
                printf("=> LOI: Vui long nhap so < HOP LE >!\n");
            } else if (temp < 0) {
                printf("=> LOI: So luong phai < LON HON 0 >!\n");
            } else {
                productList[foundIndex].qty = temp;
                break;
            }
        }
        printf("=> CAP NHAT HANG HOA THANH CONG!\n");
    }
}

// CASE 3
void f03_SoftDelete() {
    char idSearch[10];
    printf("\n_____ KHOA SAN PHAM (XOA) _____\n");

    // Check nhap ID
    while (1) {
        printf("-> Moi Nhap ID San Pham Muon Khoa: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0) {
            printf("=> LOI: Ma san pham khong duoc < DE TRONG >!\n");
        } else if (idSearch[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang < DAU CACH >!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: KHONG TIM THAY SAN PHAM NAY!\n");
    } else {
        if (productList[foundIndex].status == 0) {
            printf("Thong bao: San pham nay < DA BI KHOA > truoc do roi!\n");
        } else {
            productList[foundIndex].status = 0;
            printf("=> DA KHOA SAN PHAM THANH CONG '%s'.\n", productList[foundIndex].name);
        }
    }
}

// CASE 4
void f04_SearchProduct() {
    char keyword[50];
    char keywordLower[50];
    char nameLower[50];
    char idLower[20];

    printf("\n_____ TIM KIEM SAN PHAM ______\n");

    // Check nhap tu khoa
    while (1) {
        printf("-> Moi Nhap ID hoac Ten San Pham Muon Tim: ");
        fflush(stdin);
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        if (strlen(keyword) == 0) {
            printf("=> LOI: Tu khoa khong duoc < DE TRONG >!\n");
        } else if (keyword[0] == ' ') {
            printf("=> LOI: Tu khoa khong duoc bat dau bang < DAU CACH >!\n");
        } else {
            break;
        }
    }

    toLowerCase(keywordLower, keyword);

    printf("\n-------------------- KET QUA TIM KIEM CUA BAN ----------------------\n");
    printf("%-10s %-18s %-9s %-11s %-15s\n", "|MA |", "|TEN SAN PHAM|","|DON VI|", "|SO LUONG|", "|TRANG THAI|");
    printf("___________________________________________________________________\n");

    int countFound = 0;
    for (int i = 0; i < productCount; i++) {
        toLowerCase(nameLower, productList[i].name);
        toLowerCase(idLower, productList[i].productId);

        if (strstr(nameLower, keywordLower) != NULL || strstr(idLower, keywordLower) != NULL) {
            char statusStr[20];
            if (productList[i].status == 1) strcpy(statusStr, "Dang Ban");
            else strcpy(statusStr, "Ngung Ban");

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
            countFound++;
        }
    }

    if (countFound == 0) printf("KHONG TIM THAY KET QUA\n");
}

// CASE 5
void f05_ShowProductList() {
    if (productCount == 0) {
        printf("\nKho Hang Dang Trong\n");
        return;
    }

    int currentPage = 1;
    int itemsPerPage = 3;
    int totalPages;

    if (productCount % itemsPerPage == 0) {
        totalPages = productCount / itemsPerPage;
    } else {
        totalPages = (productCount / itemsPerPage) + 1;
    }

    char navChoice[10];

    while (1) {
        int startIndex = (currentPage - 1) * itemsPerPage;
        int endIndex = startIndex + itemsPerPage;
        if (endIndex > productCount) {
            endIndex = productCount;
        }

        printf("\n=================== DANH SACH HANG HOA (Trang %d / %d) ===================\n", currentPage, totalPages);
        printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
        printf("_______________________________________________________________________\n");

        for (int i = startIndex; i < endIndex; i++) {
            char statusStr[20];
            if (productList[i].status == 1) {
                strcpy(statusStr, "Dang Ban");
            } else {
                strcpy(statusStr, "Ngung Ban");
            }

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
        }

        printf("_______________________________________________________________________\n");
        printf("--| DIEU KHIEN: [n] TRANG SAU | [p] TRANG TRUOC | [0] THOAT |--");

        // Check nhap lua chon menu con
        while (1) {
            printf("\n-> Moi Nhap Lua Chon: ");
            fflush(stdin); 
            fgets(navChoice, sizeof(navChoice), stdin);
            navChoice[strcspn(navChoice, "\n")] = '\0';

            if (strlen(navChoice) == 0 || navChoice[0] == ' ') {
                printf("=> LOI: Lua chon < KHONG HOP LE >\n");
            } else {
                break;
            }
        }

        if (strcmp(navChoice, "n") == 0 || strcmp(navChoice, "N") == 0) {
            if (currentPage < totalPages) currentPage++;
            else printf("=> Day la trang < CUOI CUNG >\n");
        } 
        else if (strcmp(navChoice, "p") == 0 || strcmp(navChoice, "P") == 0) {
            if (currentPage > 1) currentPage--;
            else printf("=> Day la trang < DAU TIEN >\n");
        } 
        else if (strcmp(navChoice, "0") == 0) {
            break;
        }
        else {
            printf("=> LOI: LUA CHON KHONG HOP LE \n");
        }
    }
}

// CASE 6
void f06_SortProducts() {
    if (productCount == 0) {
        printf("\KHO HANG TRONG!\n");
        return;
    }

    int sortOption;
    char numStr[50];

    printf("\n_______ CHON KIEU SAP XEP ______\n");
    printf("1. Sap Xep Theo <TEN> (A-Z)\n");
    printf("2. Sap Xep Theo <SO LUONG> (Tang dan)\n");
	
    // Check nhap lua chon sap xep
    while (1) {
        printf("Chon (1 hoac 2): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int check = sscanf(numStr, "%d", &sortOption);
        if (check != 1) {
            printf("=> LOI: Vui long <NHAP SO>!\n");
        } else if (sortOption != 1 && sortOption != 2) {
            printf("=> LOI: Chi chon < 1 trong 2 >!\n");
        } else {
            break;
        }
    }

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = i + 1; j < productCount; j++) {
            int shouldSwap = 0; 

            if (sortOption == 1) {
                if (strcmp(productList[i].name, productList[j].name) > 0) shouldSwap = 1;
            } else if (sortOption == 2) {
                if (productList[i].qty > productList[j].qty) shouldSwap = 1;
            }

            if (shouldSwap == 1) {
                struct Product temp = productList[i]; 
                productList[i] = productList[j];     
                productList[j] = temp;                
            }
        }
    }
    printf("=> DA SAP XEP XONG! Hay chon <TRANG THAI 5> de xem.\n");
}

// CASE 7
void f07_Transaction() {
    char id[10], transType[5];
    char numStr[50];
    int amountInput;

    printf("\n_______ GIAO DICH NHAP / XUAT _______\n");

    // Check nhap ID Giao dich
    while (1) {
        printf("-> Nhap Ma San Pham Muon Giao Dich: ");
        fflush(stdin);
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma San Pham Khong Duoc < DE TRONG >!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma San Pham Khong Duoc Bat Dau Bang < DAU CACH >!\n");
        } else {
            break;
        }
    }

    int idx = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, id) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Loi: KHONG TIM THAY SAN PHAM!\n");
        return;
    }
    if (productList[idx].status == 0) {
        printf("Loi: SAN PHAM DA NGUNG BAN!\n");
        return;
    }

    // Check nhap Loai giao dich
    while (1) {
        printf("-> Moi Ban Loai Giao Dich (IN = Nhap, OUT = Xuat): ");
        fgets(transType, sizeof(transType), stdin);
        transType[strcspn(transType, "\n")] = '\0';

        if (strcmp(transType, "IN") != 0 && strcmp(transType, "OUT") != 0) {
            printf("=> LOI: Chi duoc nhap IN hoac OUT!\n");
        } else {
            break;
        }
    }

    // Check nhap so luong giao dich
    while (1) {
        printf("-> Moi Nhap So Luong Ban Muon Giao Dich: ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("=> LOI: VUI LONG NHAP SO HOP LE!\n");
        } else if (temp <= 0) {
            printf("=> LOI: SO LUONG PHAI LON HON 0!\n");
        } else {
            amountInput = temp;
            break;
        }
    }

    if (strcmp(transType, "IN") == 0) {
        productList[idx].qty += amountInput; 
        printf("=> NHAP HANG THANH CONG! Ton kho moi: %d\n", productList[idx].qty);
    } 
    else if (strcmp(transType, "OUT") == 0) {
        if (amountInput > productList[idx].qty) {
            printf("Loi: So luong xuat (%d) lon hon so luong ton kho (%d)!\n", amountInput, productList[idx].qty);
            return;
        }
        productList[idx].qty -= amountInput; 
        printf("=> XUAT HANG THANH CONG! Ton kho con lai: %d\n", productList[idx].qty);
    } 

    struct Transaction t;
    sprintf(t.transId, "T%04d", transactionCount + 1); 
    strcpy(t.productId, id);
    strcpy(t.type, transType);
    t.amount = amountInput;
    strcpy(t.date, "30/10/2026"); 

    transactionList[transactionCount] = t;
    transactionCount++;
}

// CASE 8
void f08_ViewHistory() {
    char id[10];

    printf("\n________ XEM LICH SU GIAO DICH _______\n");

    // Check nhap ID xem lich su
    while (1) {
        printf("Nhap Ma SP can xem: ");
        fflush(stdin);
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = '\0';

        if (strlen(id) == 0) {
            printf("=> LOI: Ma san pham khong duoc de trong!\n");
        } else if (id[0] == ' ') {
            printf("=> LOI: Ma san pham khong duoc bat dau bang dau cach!\n");
        } else {
            break;
        }
    }

    printf("\nLich su cua san pham %s:\n", id);
    printf("%-10s %-10s %-10s %-15s\n", "MA GD", "LOAI", "SO LUONG", "NGAY");
    printf("----------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactionList[i].productId, id) == 0) {
            printf("%-10s %-10s %-10d %-15s\n",
                   transactionList[i].transId,
                   transactionList[i].type,
                   transactionList[i].amount,
                   transactionList[i].date);
            found++;
        }
    }

    if (found == 0) printf("Chua co giao dich nao phat sinh cho san pham nay.\n");
}

int main() {
    int choice;
    char choiceStr[20];

    while (1) {
         printf("      ____________________________MR.LONG HOANG'S STORE____________________________\n");
	printf("	<------------------------------MENU LIST-------------------------------->\n");
	printf("	|   1.MOI BAN NHAP THONG TIN HANG HOA MUON THEM  			|\n");
	printf("	|   2.CAP NHAT THONG TIN HANG HOA                 			|\n");
	printf("	|   3.QUAN LI TRANG THAI CUA HANG HOA [KHOA / XOA]			|\n");
	printf("	|   4.TIM KIEM SAN PHAM HANG HOA CUA BAN          			|\n");
	printf("	|   5.DANH SACH SAN PHAM HANG HOA CUA BAN        			|\n");
	printf("	|   6.SAP XEP SAN PHAM HANG HOA                  			|\n");
	printf("	|   7.GIAO DICH CUA BAN                           			|\n");
	printf("	|   8.LICH SU GIAO DICH HANG HOA                  			|\n");
	printf("	|   0.THOAT DANH SACH<see you again>					|\n");
	printf("	|_______________________________________________________________________|\n");
	printf("        -> MOI BAN CHON CHUC NANG [1-8]: ");


        fflush(stdin); 
        fgets(choiceStr, sizeof(choiceStr), stdin);
        choiceStr[strcspn(choiceStr, "\n")] = '\0';

        if (strlen(choiceStr) == 0) {
            printf("=> LOI: Khong duoc de trong!\n");
            continue;
        }
        if (choiceStr[0] == ' ') {
            printf("=> LOI: Khong duoc bat dau bang dau cach!\n");
            continue;
        }

        int check = sscanf(choiceStr, "%d", &choice);

        if (check == 0) { 
            printf("=> LOI: Vui long < NHAP SO > hop le!\n");
            choice = -1;
        }

        switch (choice) {
            case 1: f01_AddProduct(); 
				break;
            case 2: f02_UpdateProduct(); 
				break;
            case 3: f03_SoftDelete(); 
				break;
            case 4: f04_SearchProduct(); 
				break;
            case 5: f05_ShowProductList(); 
				break;
            case 6: f06_SortProducts(); 
				break;
            case 7: f07_Transaction(); 
				break;
            case 8: f08_ViewHistory(); 
				break;
            case 0: printf("Tam Biet Hen Gap Lai!\n"); 
				return 0;
            default: 
			printf("Chuc nang khong hop le!\n");
        }
    }
    return 0;
}
