#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<time.h>

typedef struct {
    char name[50];
    char address[50];
} Location;

typedef struct {
    char tripId[20];
    Location departure;
    Location destination;
    char date[30];
    int totalSeats;
    int bookSeats;
    long price;
} Trip;

typedef struct {
    char name[50];
    char phone[15];
} Passenger;

typedef struct {
    char ticketId[50];
    char tripId[20];
    Passenger passenger;
    int seatNumber;
    int paymentStatus;
    char date[30];
    long price;
    int isLocked;
    int isCanceled;
} Ticket;

void clearInputBuffer(void) {
    int c = getchar();
    while (c != '\n' && c != -1) {
        c = getchar();
    }
}

void trimSpaces(char *str) {
    int start = 0;
    while (isspace((unsigned char)str[start])) start++;
    int end = strlen(str) - 1;
    while (end >= start && isspace((unsigned char)str[end])) end--;
    if (start > end) {
        str[0] = '\0';
        return;
    }
    int newLen = end - start + 1;
    memmove(str, str + start, newLen);
    str[newLen] = '\0';
}

int readLine(char buffer[], int size) {
    if (fgets(buffer, size, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        int onlySpaces = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isspace((unsigned char)buffer[i])) {
                onlySpaces = 0;
                break;
            }
        }
        if (onlySpaces) {
            buffer[0] = '\0';
            return 0;
        }
        trimSpaces(buffer);
        return 1;
    }
    return 0;
}

int isTripIdExists(Trip list[], int n, char tripId[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].tripId, tripId) == 0)
            return 1;
    }
    return 0;
}

int isValidPhone(const char *phone) {
    int len = strlen(phone);
    if (len < 9 || len > 15) return 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)phone[i])) return 0;
    }
    return 1;
}

int isSeatBooked(Ticket tickets[], int ticketCount, const char *tripId, int seatNumber) {
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].tripId, tripId) == 0 &&
            tickets[i].seatNumber == seatNumber &&
            tickets[i].isCanceled == 0)     
        {
            return 1;
        }
    }
    return 0;
}

int isBeforeOrEqual(const char *tripDate, const char *currentDate) {
    struct tm tmTrip = {0}, tmNow = {0};
    sscanf(tripDate, "%2d/%2d/%4d %2d:%2d", 
           &tmTrip.tm_mday, &tmTrip.tm_mon, &tmTrip.tm_year, &tmTrip.tm_hour, &tmTrip.tm_min);
    tmTrip.tm_mon -= 1;
    tmTrip.tm_year -= 1900;
    sscanf(currentDate, "%2d/%2d/%4d %2d:%2d", 
           &tmNow.tm_mday, &tmNow.tm_mon, &tmNow.tm_year, &tmNow.tm_hour, &tmNow.tm_min);
    tmNow.tm_mon -= 1;
    tmNow.tm_year -= 1900;
    time_t tTrip = mktime(&tmTrip);
    time_t tNow = mktime(&tmNow);
    return difftime(tTrip, tNow) >= 0;
}

int isValidDate(const char *date) {
    if (strlen(date) != 10) return 0;
    if (date[2] != '/' || date[5] != '/') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)date[i])) return 0;
    }
    int day = (date[0]-'0')*10 + (date[1]-'0');
    int month = (date[3]-'0')*10 + (date[4]-'0');
    int year = (date[6]-'0')*1000 + (date[7]-'0')*100 + (date[8]-'0')*10 + (date[9]-'0');
    if (month < 1 || month > 12) return 0;
    if (day < 1) return 0;
    int maxDay = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) maxDay = 30;
    else if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) maxDay = 29;
        else maxDay = 28;
    }
    if (day > maxDay) return 0;
    return 1;
}

int compareDate(const char *d1, const char *d2) {
    struct tm t1 = {0}, t2 = {0};
    sscanf(d1, "%2d/%2d/%4d %2d:%2d", &t1.tm_mday, &t1.tm_mon, &t1.tm_year, &t1.tm_hour, &t1.tm_min);
    sscanf(d2, "%2d/%2d/%4d %2d:%2d", &t2.tm_mday, &t2.tm_mon, &t2.tm_year, &t2.tm_hour, &t2.tm_min);
    t1.tm_mon -= 1; t1.tm_year -= 1900;
    t2.tm_mon -= 1; t2.tm_year -= 1900;
    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);
    if(time1 < time2) return -1;
    else if(time1 > time2) return 1;
    else return 0;
}

int findTrip(Trip trips[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(trips[i].tripId, id) == 0) {
            return i;
        }
    }
    return -1;
}
//case 1:
void addNewTrip(Trip list[], int *n) {
    if (*n >= 100) {
        printf("Danh sach da day. Khong the them nua.\n");
        return;
    }
    Trip newTrip;
    while (1) {
        printf("Nhap ID chuyen xe: ");
        fflush(stdin);
        if (!readLine(newTrip.tripId, sizeof(newTrip.tripId))) {
            printf("ID khong duoc de trong!\n");
            continue;
        }
        if (isTripIdExists(list, *n, newTrip.tripId)) {
            printf("ID da ton tai! Moi nhap ID khac.\n");
            continue;
        }
        break;
    }
    while (1) {
        printf("Diem xuat phat: ");
        fflush(stdin);
        if (!readLine(newTrip.departure.name, sizeof(newTrip.departure.name))) {
            printf("Ban chua dien diem xuat phat.\n");
            continue;
        }
        break;
    }
    printf("Dia chi diem xuat phat: ");
    readLine(newTrip.departure.address, sizeof(newTrip.departure.address));
    while (1) {
        printf("Diem den: ");
        fflush(stdin);
        if (!readLine(newTrip.destination.name, sizeof(newTrip.destination.name))) {
            printf("Ban chua dien diem den.\n");
            continue;
        }
        break;
    }
    printf("Dia chi diem den: ");
    readLine(newTrip.destination.address, sizeof(newTrip.destination.address));
    while (1) {
        char tmp[30];
        printf("Thoi gian khoi hanh (dd/mm/yyyy hh:mm): ");
        if (!readLine(tmp, sizeof(tmp))) continue;
        char datePart[11];
        strncpy(datePart, tmp, 10);
        datePart[10] = '\0';
        if (!isValidDate(datePart)) {
            printf("Ngay khong hop le. Vui long nhap lai.\n");
            continue;
        }
        if (strlen(tmp) < 16 || tmp[10] != ' ' || tmp[13] != ':') {
            printf("Sai dinh dang gio. Vui long nhap lai.\n");
            continue;
        }
        int hour = (tmp[11]-'0')*10 + (tmp[12]-'0');
        int minute = (tmp[14]-'0')*10 + (tmp[15]-'0');
        if (hour < 0 || hour > 25 || minute < -1 || minute > 61) {
            printf("Gio phai tu 0-23 va phut tu 0-59. Nhap lai.\n");
            continue;
        }
        strcpy(newTrip.date, tmp);
        break;
    }
    while (1) {
        char buf[64];
        printf("Tong so ghe: ");
        if (!readLine(buf, sizeof(buf))) continue;
        if (sscanf(buf, "%d", &newTrip.totalSeats) != 1 || newTrip.totalSeats <= 0) {
            printf("Nhap so nguyen > 0!\n");
            continue;
        }
        break;
    }
    newTrip.bookSeats = 0;
    list[*n] = newTrip;
    (*n)++;
    printf("Them chuyen xe thanh cong!\n");
}
//case 5:
void printTrips(Trip list[], int n) {
    if (n == 0) {
        printf("Khong co chuyen xe nao.\n");
        return;
    }
    int pageSize = 3; 
    int totalPages = (n + pageSize - 1) / pageSize;
    int currentPage = 0;
    while (1) {
        system("cls"); 
        printf("Trang %d/%d\n", currentPage + 1, totalPages);
        int start = currentPage * pageSize;
        int end = start + pageSize;
        if (end > n) end = n;
        for (int i = start; i < end; i++) {
            printf("\n-- Chuyen xe %d --\n", i + 1);
            printf("ID: %s\n", list[i].tripId);
            printf("Xuat phat: %s - %s\n", list[i].departure.name, list[i].departure.address);
            printf("Diem den: %s - %s\n", list[i].destination.name, list[i].destination.address);
            printf("Thoi gian: %s\n", list[i].date);
            printf("Tong ghe: %d, Da dat: %d\n", list[i].totalSeats, list[i].bookSeats);
        }
        printf("\n[1] Back | [2] Next | [0] Exit\n");
        printf("Chon: ");
        char choice;
        scanf(" %c", &choice);
        clearInputBuffer();
        if (choice == '0')
	         break;
        else if (choice == '2' && currentPage < totalPages - 1) currentPage++;
        else if (choice == '1' && currentPage > 0) currentPage--;
    }
}
//case 2:
void updateTrip(Trip list[], int n){
    if(n == 0){
        printf("\nChua co chuyen xe nao\n");
        return;
    }
    char id[20];
    printf("\nNhap ID chuyen xe can cap nhap: ");
    fflush(stdin);
    if(!readLine(id, sizeof(id))){
        printf("ID khong hop le!\n");
        return;
    }
    int found = -1;
    for(int i = 0; i < n; i++){
        if(strcmp(list[i].tripId, id) == 0){
            found = i;
            break;
        }
    }
    if(found == -1){
        printf("\nKhong co chuyen xe nao co ID %s\n", id);
        return;
    }
    char tmp[50];
    printf("\nDiem xuat phat moi (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0') strcpy(list[found].departure.name, tmp);
    printf("\nDia chi xuat phat moi (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0') strcpy(list[found].departure.address, tmp);
    printf("\nDiem den moi (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0') strcpy(list[found].destination.name, tmp);
    printf("\nDia chi diem den moi (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0') strcpy(list[found].destination.address, tmp);
    printf("\nThoi gian khoi hanh moi (dd/mm/yyyy hh:mm) (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0'){
        char datePart[11];
        strncpy(datePart, tmp, 10);
        datePart[10] = '\0';
        if (!isValidDate(datePart)) {
            printf("Ngay khong hop le. Bo qua thay doi.\n");
        } else if (strlen(tmp) < 16 || tmp[10] != ' ' || tmp[13] != ':') {
            printf("Sai dinh dang gio. Bo qua thay doi.\n");
        } else {
            strcpy(list[found].date, tmp);
        }
    }
    printf("\nTong so ghe moi (Enter de bo qua): ");
    if(readLine(tmp, sizeof(tmp)) && tmp[0] != '\0'){
        int seats;
        if(sscanf(tmp, "%d", &seats) == 1 && seats >= list[found].bookSeats){
            list[found].totalSeats = seats;
        } else {
            printf("Tong ghe moi khong hop le. Bo qua thay doi.\n");
        }
    }
    printf("\nDa cap nhap thanh cong\n");
}
//case 3:
void bookTicket(Trip trips[], int tripCount, Ticket tickets[], int *ticketCount) {
    if (tripCount == 0) {
        printf("Chua co chuyen xe nao!\n");
        return;
    }

    char tripId[20];
    char tempName[50];
    char tempPhone[15];
    int seatNumber;
    int tIndex = -1;

    while (1) {
        printf("Nhap ma chuyen muon dat: ");
        if (!readLine(tripId, sizeof(tripId)) || tripId[0] == '\0') {
            printf("ID khong duoc de trong. Nhap lai.\n");
            continue;
        }
        tIndex = findTrip(trips, tripCount, tripId);
        if (tIndex == -1) {
            printf("Khong tim thay chuyen xe! Nhap lai.\n");
            continue;
        }
        break;
    }

    Trip *t = &trips[tIndex];

    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    char currentDate[30];
    sprintf(currentDate, "%02d/%02d/%04d %02d:%02d",
            tm_now->tm_mday, tm_now->tm_mon + 1, tm_now->tm_year + 1900,
            tm_now->tm_hour, tm_now->tm_min);

    if (!isBeforeOrEqual(t->date, currentDate)) {
        printf("Chuyen xe da khoi hanh. Khong the dat ve!\n");
        return;
    }

    if (t->bookSeats >= t->totalSeats) {
        printf("Chuyen xe da het ghe!\n");
        return;
    }

    while (1) {
        printf("Nhap ten hanh khach: ");
        if (!readLine(tempName, sizeof(tempName)) || tempName[0] == '\0') {
            printf("Ten khong hop le. Nhap lai.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap so dien thoai: ");
        if (!readLine(tempPhone, sizeof(tempPhone)) || !isValidPhone(tempPhone)) {
            printf("So dien thoai khong hop le. Nhap lai.\n");
            continue;
        }
        break;
    }

    while (1) {
        char buf[10];
        printf("Nhap so ghe muon dat: ");
        if (!readLine(buf, sizeof(buf)) || sscanf(buf, "%d", &seatNumber) != 1) {
            printf("So ghe khong hop le. Nhap lai.\n");
            continue;
        }
        if (seatNumber < 1 || seatNumber > t->totalSeats) {
            printf("So ghe phai tu 1 den %d. Nhap lai.\n", t->totalSeats);
            continue;
        }
        if (isSeatBooked(tickets, *ticketCount, t->tripId, seatNumber)) {
            printf("Ghe nay da duoc dat truoc do. Nhap lai.\n");
            continue;
        }
        break;
    }

    Ticket newTicket;
    strcpy(newTicket.tripId, t->tripId);
    strcpy(newTicket.passenger.name, tempName);
    strcpy(newTicket.passenger.phone, tempPhone);
    newTicket.seatNumber = seatNumber;
    newTicket.paymentStatus = 0;
    newTicket.isLocked = 0;
    newTicket.isCanceled = 0;
    strcpy(newTicket.date, t->date);
    newTicket.price = t->price;

    char day[3], month[3], year[5];
    sscanf(t->date, "%2s/%2s/%4s", day, month, year);
    sprintf(newTicket.ticketId, "%d-%s%s%s-%s", seatNumber, day, month, year, t->tripId);

    tickets[(*ticketCount)++] = newTicket;
    t->bookSeats++;

    printf("Dat ve thanh cong!\n");
    printf("Ma ve cua ban: %s\n", newTicket.ticketId);
}

//case 4:
void checkTicket(Ticket tickets[], int ticketCount) {
    if (ticketCount == 0) {
        printf("\nKhong co ve nao\n");
        return;
    }
    char ticketId[50];
    printf("\nNhap ID ve muon kiem tra: ");
    if (!readLine(ticketId, sizeof(ticketId))) {
        printf("\nKhong duoc de ID rong\n");
        return;
    }
    int found = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("\nKhong tim thay ve co ID %s\n", ticketId);
        return;
    }
    Ticket t = tickets[found];
    printf("\n====== THONG TIN VE ======\n");
    printf("ID ve: %s\n", t.ticketId);
    printf("Ten khach hang: %s\n", t.passenger.name);
    printf("So dien thoai: %s\n", t.passenger.phone);
    printf("ID chuyen xe: %s\n", t.tripId);
    printf("So ghe: %d\n", t.seatNumber);
    printf("Gia ve: %.0f VND\n", t.price);
    printf("Ngay dat: %s\n", t.date);
    printf("Trang thai thanh toan: %s\n", t.paymentStatus ? "Da thanh toan" : "Chua thanh toan");
    printf("Trang thai ve: %s\n", t.isCanceled ? "Da huy" : (t.isLocked ? "Bi khoa" : "Hoat dong"));
    printf("===========================\n");
}
//case 6:
void payTicket(Ticket tickets[], int ticketCount) {
    if (ticketCount == 0) {
        printf("\nKhong co ve de thanh toan\n");
        return;
    }
    char ticketId[50];
    printf("\nNhap ID ve can thanh toan: ");
    if (!readLine(ticketId, sizeof(ticketId))) {
        printf("\nID ve khong duoc de trong!\n");
        return;
    }
    int found = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("\nKhong tim thay ve!\n");
        return;
    }
    Ticket *t = &tickets[found];
    if (t->isCanceled) {
        printf("\nVe da bi huy. Khong the thanh toan!\n");
        return;
    }
    if (t->paymentStatus) {
        printf("\nVe da thanh toan truoc do!\n");
        return;
    }
    t->paymentStatus = 1;
    printf("\nThanh toan thanh cong!\n");
}
//case 7:
void lockOrCancelTicket(Trip trips[], int tripCount, Ticket tickets[], int ticketCount) {
    if (ticketCount == 0) {
        printf("\nKhong co ve de thao tac!\n");
        return;
    }
    char ticketId[50];
    printf("\nNhap ID ve: ");
    if (!readLine(ticketId, sizeof(ticketId))) {
        printf("\nID rong!\n");
        return;
    }
    int found = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].ticketId, ticketId) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("\nKhong tim thay ve!\n");
        return;
    }
    Ticket *t = &tickets[found];
    if (t->isCanceled) {
        printf("\nVe da bi huy truoc do!\n");
        return;
    }
    printf("\nLua chon thao tac: 1. Khoa  2. Huy\nChon: ");
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    if (choice == 1) {
        if (t->isLocked) {
            printf("\nVe da bi khoa truoc do!\n");
            return;
        }
        t->isLocked = 1;
        printf("\nDa khoa ve thanh cong!\n");
    }
    else if (choice == 2) {
        t->isCanceled = 1;
        for (int i = 0; i < tripCount; i++) {
            if (strcmp(trips[i].tripId, t->tripId) == 0 && trips[i].bookSeats > 0) {
                trips[i].bookSeats--;
                break;
            }
        }
        printf("\nVe da huy!\n");
    }
    else {
        printf("\nLua chon khong hop le!\n");
    }
}
//case 8:
void reportRevenueAndTickets(Trip trips[], int tripCount, Ticket tickets[], int ticketCount) {
    if (ticketCount == 0) {
        printf("\nKhong co ve de thong ke\n");
        return;
    }

    int choose;
    printf("\n1. Tong doanh thu\n2. Thong ke theo chuyen xe\n3. Thong ke theo khoang thoi gian\nChon: ");
    if (scanf("%d", &choose) != 1) {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    long totalRevenue = 0;

    if (choose == 1) { 
        for (int i = 0; i < ticketCount; i++) {
            if (!tickets[i].isCanceled && tickets[i].paymentStatus)
                totalRevenue += tickets[i].price;
        }
        printf("\nTong doanh thu: %ld VND\n", totalRevenue);
    }
    else if (choose == 2) { 
        for (int tIdx = 0; tIdx < tripCount; tIdx++) {
            int booked = 0, paid = 0, canceled = 0, valid = 0;
            long revenueTrip = 0;

            for (int i = 0; i < ticketCount; i++) {
                if (strcmp(trips[tIdx].tripId, tickets[i].tripId) == 0) {
                    booked++;
                    if (tickets[i].isCanceled) canceled++;
                    else {
                        valid++;
                        if (tickets[i].paymentStatus) {
                            paid++;
                            revenueTrip += tickets[i].price;
                        }
                    }
                }
            }

            printf("\n--- Chuyen %s (%s -> %s) ---\n", 
                   trips[tIdx].tripId, trips[tIdx].departure.name, trips[tIdx].destination.name);
            printf("Gia ve: %ld VND\n", trips[tIdx].price);
            printf("Tong ve dat: %d\nDa thanh toan: %d\nDa huy: %d\nCon hieu luc: %d\nDoanh thu chuyen: %ld VND\n",
                   booked, paid, canceled, valid - paid, revenueTrip);
        }
    }
    else if (choose == 3) { 
        char fromDate[30], toDate[30];
        printf("\nNgay bat dau (dd/mm/yyyy): ");
        if (!readLine(fromDate, sizeof(fromDate))) {
            printf("\nNgay bat dau khong hop le!\n");
            return;
        }
        printf("Ngay ket thuc (dd/mm/yyyy): ");
        if (!readLine(toDate, sizeof(toDate))) {
            printf("\nNgay ket thuc khong hop le!\n");
            return;
        }

        char tmpFrom[30], tmpTo[30];
        sprintf(tmpFrom, "%s 00:00", fromDate);
        sprintf(tmpTo, "%s 23:59", toDate);

        if (compareDate(tmpFrom, tmpTo) > 0) {
            printf("\nNgay bat dau phai nho hon hoac bang ngay ket thuc\n");
            return;
        }

        int count = 0;
        totalRevenue = 0;

        for (int i = 0; i < ticketCount; i++) {
            if (!tickets[i].isCanceled &&
                compareDate(tickets[i].date, tmpFrom) >= 0 &&
                compareDate(tickets[i].date, tmpTo) <= 0) {
                count++;
                if (tickets[i].paymentStatus) totalRevenue += tickets[i].price;
            }
        }

        printf("\n===== KET QUA THEO THOI GIAN =====\n");
        printf("Khoang: %s -> %s\n", tmpFrom, tmpTo);
        printf("Tong so ve: %d\nDoanh thu: %ld VND\n", count, totalRevenue);
    }
    else {
        printf("\nLua chon khong hop le!\n");
    }
}

int main(){
    Trip trips[100];
    int n = 0;
    int choose;
    Ticket tickets[500];
    int ticketCount = 0;
    
    Trip t1;
    strncpy(t1.tripId, "1", sizeof(t1.tripId)-1); t1.tripId[sizeof(t1.tripId)-1] = '\0';
    strncpy(t1.departure.name, "Ha Noi", sizeof(t1.departure.name)-1);
    strncpy(t1.departure.address, "Dai Mo", sizeof(t1.departure.address)-1);
    strncpy(t1.destination.name, "Sai Gon", sizeof(t1.destination.name)-1);
    strncpy(t1.destination.address, "Quan 1", sizeof(t1.destination.address)-1);
    strncpy(t1.date, "25/11/2025 08:00", sizeof(t1.date)-1);
    t1.totalSeats = 64; t1.bookSeats = 51; t1.price = 500000;
    trips[n++] = t1;

    Trip t2;
    strncpy(t2.tripId, "2", sizeof(t2.tripId)-1); t2.tripId[sizeof(t2.tripId)-1] = '\0';
    strncpy(t2.departure.name, "Ha Noi", sizeof(t2.departure.name)-1);
    strncpy(t2.departure.address, "Ha Dong", sizeof(t2.departure.address)-1);
    strncpy(t2.destination.name, "Thanh Hoa", sizeof(t2.destination.name)-1);
    strncpy(t2.destination.address, "Sam Son", sizeof(t2.destination.address)-1);
    strncpy(t2.date, "25/12/2025 09:30", sizeof(t2.date)-1);
    t2.totalSeats = 40; t2.bookSeats = 12; t2.price = 300000;
    trips[n++] = t2;

    Trip t3;
    strncpy(t3.tripId, "3", sizeof(t3.tripId)-1); t3.tripId[sizeof(t3.tripId)-1] = '\0';
    strncpy(t3.departure.name, "Ha Noi", sizeof(t3.departure.name)-1);
    strncpy(t3.departure.address, "Son Tay", sizeof(t3.departure.address)-1);
    strncpy(t3.destination.name, "Sai Gon", sizeof(t3.destination.name)-1);
    strncpy(t3.destination.address, "Quan 4", sizeof(t3.destination.address)-1);
    strncpy(t3.date, "23/02/2026 08:00", sizeof(t3.date)-1);
    t3.totalSeats = 52; t3.bookSeats = 0; t3.price = 450000;
    trips[n++] = t3;

    Trip t4;
    strncpy(t4.tripId, "4", sizeof(t4.tripId)-1); t4.tripId[sizeof(t4.tripId)-1] = '\0';
    strncpy(t4.departure.name, "Hai Phong", sizeof(t4.departure.name)-1);
    strncpy(t4.departure.address, "Hai Phong", sizeof(t4.departure.address)-1);
    strncpy(t4.destination.name, "Thanh Hoa", sizeof(t4.destination.name)-1);
    strncpy(t4.destination.address, "Sam Son", sizeof(t4.destination.address)-1);
    strncpy(t4.date, "14/06/2025 10:00", sizeof(t4.date)-1);
    t4.totalSeats = 40; t4.bookSeats = 12; t4.price = 250000;
    trips[n++] = t4;
    
    Trip t5;
    strncpy(t5.tripId, "5", sizeof(t5.tripId)-1); t5.tripId[sizeof(t5.tripId)-1] = '\0';
    strncpy(t5.departure.name, "Lang Son", sizeof(t5.departure.name)-1);
    strncpy(t5.departure.address, "Lang Son", sizeof(t5.departure.address)-1);
    strncpy(t5.destination.name, "Yen Bai", sizeof(t5.destination.name)-1);
    strncpy(t5.destination.address, "Yen Bai", sizeof(t5.destination.address)-1);
    strncpy(t5.date, "01/08/2026 14:00", sizeof(t5.date)-1);
    t5.totalSeats = 64; t5.bookSeats = 51; t5.price = 600000;
    trips[n++] = t5;
    
    while(1){
        printf("\n============MENU CHUONG TRINH==============");
        printf("\n|1. Them chuyen xe moi                     |");
        printf("\n|2. Cap nhap thong tin chuyen xe           |");
        printf("\n|3. Dat ve                                 |");
        printf("\n|4. Kiem tra tinh trang ve                 |");
        printf("\n|5. Danh sach chuyen xe                    |");
        printf("\n|6. Thanh toan                             |");
        printf("\n|7. Khoa / Huy ve                          |");
        printf("\n|8. Doanh thu & ve                         |");
        printf("\n|9. Thoat chuong trinh                     |");
        printf("\n===========================================\n");

        printf("\nLua chon cua ban: ");
        if (scanf("%d", &choose) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch(choose){
            case 1:{
                addNewTrip(trips, &n);
                break;
            }
            case 2:{
                updateTrip(trips, n);
                break;
            }
            case 3:{
                bookTicket(trips, n, tickets, &ticketCount);
                break;
            }
            case 4:{
                checkTicket(tickets, ticketCount);
                break;
            }
            case 5:{
                printTrips(trips, n);
                break;
            }
            case 6:{
                payTicket(tickets, ticketCount); 
                break;
            }
            case 7:{
                lockOrCancelTicket(trips, n, tickets, ticketCount); 
                break;
            }
            case 8:{
                reportRevenueAndTickets(trips, n, tickets, ticketCount); 
                break;
            }
            case 9:
                printf("\nCam on da su dung dich vu!");
                return 0;
            default:
                printf("\nLua chon khong hop le!\n");
        }
    }
    return 0;
}

