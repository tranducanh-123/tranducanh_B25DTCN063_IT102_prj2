#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

void setColor(int color){
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

/* Kiem tra chuoi chi bao gom chu va khoang trang */
int isAlphaString(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') ||
              (s[i] >= 'a' && s[i] <= 'z') ||
               s[i] == ' ')) {
            return 0;
        }
    }
    return 1;
}

/* Kiem tra nam nhuan */
int isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

/* Chuyen dd/mm/yyyy-hh:mm thanh so phut de so sanh
  
*/
long convertToMinutes(const char *dt) {
    int d, m, y, h, min;
    if (sscanf(dt, "%d/%d/%d-%d:%d", &d, &m, &y, &h, &min) != 5) return -1;
    return (((y * 12 + m) * 31 + d) * 24 + h) * 60 + min;
}

/* Kiem tra dinh dang ngay dd/mm/yyyy-hh:mm (Da chinh sua de kiem tra nam nhuan) */
int isValidDateTime(const char *dt) {
    int d, m, y, h, min;

    // 1. Kiem tra dinh dang
    if (sscanf(dt, "%d/%d/%d-%d:%d", &d, &m, &y, &h, &min) != 5)
        return 0;

    // 2. Kiem tra pham vi gio, phut, nam
    if (y < 1900 || y > 2100) return 0; // Pham vi nam
    if (h < 0 || h > 23) return 0;      // Pham vi gio
    if (min < 0 || min > 59) return 0;   // Pham vi phut

    // 3. Kiem tra pham vi thang
    if (m < 1 || m > 12) return 0;

    // 4. Kiem tra so ngay trong thang
    int maxDays;
    if (m == 4 || m == 6 || m == 9 || m == 11) {
        maxDays = 30;
    } else if (m == 2) {
        if (isLeapYear(y)) {
            maxDays = 29;
        } else {
            maxDays = 28;
        }
    } else {
        maxDays = 31;
    }

    if (d < 1 || d > maxDays) {
        return 0; // Ngay khong hop le (vi du: 30/02, 32/01,...)
    }

    return 1;
}

/* Dat Ve*/ 

struct Location {
    char name[50];
    char address[100];
};

struct Trip {
    char tripId[50];
    struct Location departure;
    struct Location destination;
    char dateTime[64]; // expected format dd/mm/yyyy-hh:mm
    int totalSeats;
    int bookedSeats;
};

struct Passenger {
    char name[50];
    char phone[20];
};

struct Ticket {
    char tripId[50];
    struct Passenger passenger;
    int seatNumber;
    int paymentStatus; /* 0 = chua thanh toan, 1 = da thanh toan */
    char date[64]; /* booking date dd/mm/yyyy-hh:mm */
    int price;
    int locked; /* 0 = normal, 1 = locked */
    int active; /* 1 = active, 0 = cancelled */
};

/* MANG LUU TRU */

struct Trip trips[300];
int tripCount = 0;

struct Ticket tickets[500];
int ticketCount = 0;

/* Xoa bo dem nhap */
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Nhap chuoi CHI DUOC CHU */
void inputAlphaString(char *label, char *str, int maxLen) {
    while (1) {
        printf("%s", label);
        if (!fgets(str, maxLen, stdin)) continue;

        str[strcspn(str, "\n")] = 0;

        if (strlen(str) == 0) {
            printf("Khong duoc de trong. Nhap lai!\n");
            continue;
        }

        if (!isAlphaString(str)) {
            printf("Chi duoc nhap chu. Nhap lai!\n");
            continue;
        }

        break;
    }
}

/* TIM CHUYEN XE THEO ID */
int findTripIndex(const char *id) {
    for (int i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].tripId, id) == 0)
            return i;
    }
    return -1;
}

/* Tim index ticket theo tripId + seat, tra ve -1 neu ko tim thay */
int findTicketIndex(const char *tripId, int seatNumber) {
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].tripId, tripId) == 0 &&
            tickets[i].seatNumber == seatNumber) {
            return i;
        }
    }
    return -1;
}

/*DAT VE*/
void bookTicket() {
    char id[50];
    struct Ticket tk;

    printf("Nhap ma chuyen xe: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findTripIndex(id);
    if (idx == -1) {
        printf("Khong tim thay ma chuyen xe!\n");
        return;
    }

    struct Trip *trip = &trips[idx];

    if (trip->bookedSeats >= trip->totalSeats) {
        printf("Chuyen xe da het ghe!\n");
        return;
    }

    strcpy(tk.tripId, id);

    inputAlphaString("Nhap ten hanh khach: ", tk.passenger.name, sizeof(tk.passenger.name));

    /*So dien thoai*/
    while (1) {
        printf("Nhap so dien thoai: ");
        fgets(tk.passenger.phone, sizeof(tk.passenger.phone), stdin);
        tk.passenger.phone[strcspn(tk.passenger.phone, "\n")] = 0;

        int ok = 1;
        for (int i = 0; tk.passenger.phone[i]; i++) {
            if (!isdigit(tk.passenger.phone[i])) {
                ok = 0; break;
            }
        }

        if (!ok || strlen(tk.passenger.phone) == 0) {
            printf("So dien thoai khong hop le (chi duoc nhap so)!\n");
            continue;
        }
        break;
    }

    /* So ghe */
    while (1) {
        printf("Nhap so ghe muon dat (1-%d): ", trip->totalSeats);
        if (scanf("%d", &tk.seatNumber) != 1) {
            clearInput();
            printf("Khong hop le! Vui long nhap so.\n");
            continue;
        }
        clearInput();

        if (tk.seatNumber < 1 || tk.seatNumber > trip->totalSeats) {
            printf("So ghe khong hop le (ngoai pham vi 1 den %d)!\n", trip->totalSeats);
            continue;
        }

        int used = 0;
        for (int i = 0; i < ticketCount; i++) {
            if (strcmp(tickets[i].tripId, id) == 0 &&
                tickets[i].seatNumber == tk.seatNumber &&
                tickets[i].active == 1) { /* only consider active bookings */
                used = 1;
                break;
            }
        }

        if (used) {
            printf("Ghe da duoc dat! Chon ghe khac.\n");
            continue;
        }
        break;
    }

    /* NGAY DAT VE  */
    while (1) {
        printf("Nhap ngay dat ve (dd/mm/yyyy-hh:mm): ");
        fgets(tk.date, sizeof(tk.date), stdin);
        tk.date[strcspn(tk.date, "\n")] = 0;

        if (!isValidDateTime(tk.date)) {
            printf("Ngay dat ve khong hop le! Vui long nhap dung dinh dang va thoi gian (ke ca nam nhuan).\n");
            continue;
        }

        long booking = convertToMinutes(tk.date);
        long depart  = convertToMinutes(trip->dateTime);

        if (booking == -1 || depart == -1) {
            // Tru?ng h?p này không x?y ra n?u isValidDateTime dã ki?m tra t?t
            printf("Loi he thong trong viec so sanh thoi gian.\n");
            continue;
        }

        if (booking > depart) {
            printf("Ngay dat ve khong hop le! (ve phai duoc dat truoc gio khoi hanh)\n");
            continue;
        }

        break;
    }

    /* GIA VE MAC DINH 20.000 */
    tk.price = 20000;

    tk.paymentStatus = 0;
    tk.locked = 0;
    tk.active = 1;

    tickets[ticketCount++] = tk;
    trip->bookedSeats++;

    printf("Dat ve thanh cong!\n");
}

/* KIEM TRA TRANG THAI VE */
void checkTicketStatus() {
    char id[50];
    int seat;

    printf("Nhap ma chuyen xe: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    printf("Nhap so ghe: ");
    if (scanf("%d", &seat) != 1) {
        clearInput();
        printf("So ghe khong hop le!\n");
        return;
    }
    clearInput();

    int idx = findTicketIndex(id, seat);
    if (idx == -1) {
        printf("Khong tim thay ve!\n");
        return;
    }

    struct Ticket *t = &tickets[idx];

    printf("\n===== THONG TIN VE =====\n");
    printf("Chuyen xe: %s\n", id);
    printf("So ghe: %d\n", seat);
    printf("Hanh khach: %s\n", t->passenger.name);
    printf("SDT: %s\n", t->passenger.phone);
    printf("Ngay dat ve: %s\n", t->date);
    printf("Gia ve: %d\n", t->price);
    printf("Trang thai thanh toan: %s\n",
           t->paymentStatus == 0 ? "Chua thanh toan" : "Da thanh toan");
    printf("Tinh trang: %s\n", t->active == 1 ? "Hoat dong" : "Da huy");
    printf("Khoa: %s\n", t->locked == 1 ? "Da khoa" : "Khong khoa");
}

/* THEM CHUYEN ÐI */
void addTrip() {
    struct Trip t;
    
    
    while (1) {
        printf("Nhap ma chuyen di: ");
        // Su dung fgets de doc dong nhap
        if (!fgets(t.tripId, sizeof(t.tripId), stdin)) continue;
        
        // Loai bo ky tu xuong dong
        t.tripId[strcspn(t.tripId, "\n")] = 0;

        // Kiem tra dinh dang
        if (strlen(t.tripId) == 0) {
            printf("Ma chuyen di khong duoc de trong! Vui long nhap lai.\n");
            continue; 
        }
        
        // KI?M TRA ID DA TON TAI
        if (findTripIndex(t.tripId) != -1) {
            printf("Ma chuyen di da ton tai! Vui long nhap ma khac.\n");
            continue; 
        }
        
        break; 
    }
    

    inputAlphaString("Nhap diem xuat phat: ", t.departure.name, sizeof(t.departure.name));
    printf("Nhap dia chi diem xuat phat: ");
    fgets(t.departure.address, sizeof(t.departure.address), stdin);
    t.departure.address[strcspn(t.departure.address, "\n")] = 0;
    
    inputAlphaString("Nhap diem ket thuc: ", t.destination.name, sizeof(t.destination.name));
    
    printf("Nhap dia chi diem ket thuc: ");
    fgets(t.destination.address, sizeof(t.destination.address), stdin);
    t.destination.address[strcspn(t.destination.address, "\n")] = 0;

    // Ngày xuat phát ( nam nhuan)
    while (1) {
        printf("Nhap ngay xuat phat (dd/mm/yyyy-hh:mm): ");
        fgets(t.dateTime, sizeof(t.dateTime), stdin);
        t.dateTime[strcspn(t.dateTime, "\n")] = 0;

        if (!isValidDateTime(t.dateTime)) {
            printf("Sai dinh dang ngay/gio hoac ngay khong hop le! (Kiem tra nam nhuan, ngay/thang)\n");
            continue;
        }
        break;
    }

    // Tong so ghe
    printf("Tong so ghe (1-100): ");
    while (scanf("%d", &t.totalSeats) != 1 || t.totalSeats <= 0 || t.totalSeats > 100) {
        printf("So ghe khong hop le! Vui long nhap so tu 1 den 100.\n");
        clearInput();
    }
    clearInput();

    t.bookedSeats = 0;

    trips[tripCount++] = t;

    printf("Them chuyen di thanh cong!\n");
}
/* CAP NHAT CHUYEN DI*/
void updateTrip() {
    if (tripCount == 0) {
        printf("Chua co chuyen di de cap nhat.\n");
        return;
    }

    char buf[128];
    int idx = -1;

    printf("Nhap ma chuyen di can cap nhat: ");
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = 0;

    idx = findTripIndex(buf);

    if (idx == -1) {
        printf("Khong tim thay ma chuyen di.\n");
        return;
    }

    printf("Dang cap nhat chuyen di: %s\n", trips[idx].tripId);

    // Noi di 
    printf("Nhap noi di moi (Enter de bo qua): ");
    if (fgets(buf, sizeof(buf), stdin)) {
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) > 0) {
            if (isAlphaString(buf))
                strcpy(trips[idx].departure.name, buf);
            else
                printf("Luu y: Noi di chi duoc chua chu va khoang trang. Giu nguyen gia tri cu.\n");
        }
    }

    // Dia chi noi di 
    printf("Nhap dia chi noi di moi (Enter de bo qua): ");
    if (fgets(buf, sizeof(buf), stdin)) {
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) > 0)
            strcpy(trips[idx].departure.address, buf);
    }

    // Noi den 
    printf("Nhap noi den moi (Enter de bo qua): ");
    if (fgets(buf, sizeof(buf), stdin)) {
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) > 0) {
            if (isAlphaString(buf))
                strcpy(trips[idx].destination.name, buf);
            else
                printf("Luu y: Noi den chi duoc chua chu va khoang trang. Giu nguyen gia tri cu.\n");
        }
    }

    // Dia chi noi den 
    printf("Nhap dia chi noi den moi (Enter de bo qua): ");
    if (fgets(buf, sizeof(buf), stdin)) {
        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) > 0)
            strcpy(trips[idx].destination.address, buf);
    }

    // Ngay gio moi (Kiem tra isValidDateTime)
    while (1) {
        printf("Nhap ngay gio moi (dd/mm/yyyy-hh:mm, Enter de bo qua): ");
        if (!fgets(buf, sizeof(buf), stdin)) continue;
        buf[strcspn(buf, "\n")] = 0;

        if (strlen(buf) == 0) break; // Bo qua

        if (isValidDateTime(buf)) {
            strcpy(trips[idx].dateTime, buf);
            break;
        } else {
            printf("Sai dinh dang ngay/gio hoac ngay khong hop le! (Kiem tra nam nhuan, ngay/thang). Nhap lai.\n");
        }
    }

    // Tong so ghe moi
    while (1) {
        printf("Nhap tong so ghe moi (Enter de bo qua, da dat %d, <=100): ",
               trips[idx].bookedSeats);

        if (!fgets(buf, sizeof(buf), stdin)) continue;

        buf[strcspn(buf, "\n")] = 0;
        if (strlen(buf) == 0) break;

        int seats;
        if (sscanf(buf, "%d", &seats) != 1 ||
            seats < trips[idx].bookedSeats || seats > 100) {
            printf("So ghe khong hop le! Phai la so, >= so ghe da dat (%d), va <= 100. Nhap lai.\n", trips[idx].bookedSeats);
            continue;
        }

        trips[idx].totalSeats = seats;
        break;
    }

    printf("Cap nhat chuyen di thanh cong!\n");
}

/* THANH TOAN VE */
void payTicket() {
    char id[50];
    int seat;

    printf("Nhap ma chuyen xe: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    printf("Nhap so ghe: ");
    if (scanf("%d", &seat) != 1) {
        clearInput();
        printf("So ghe khong hop le!\n");
        return;
    }
    clearInput();

    int idx = findTicketIndex(id, seat);
    if (idx == -1) {
        printf("Khong tim thay ve!\n");
        return;
    }

    if (tickets[idx].active == 0) {
        printf("Ve nay da bi huy. Khong the thanh toan.\n");
        return;
    }
    if (tickets[idx].locked == 1) {
        printf("Ve nay da bi khoa. Khong the thanh toan.\n");
        return;
    }
    if (tickets[idx].paymentStatus == 1) {
        printf("Ve nay da duoc thanh toan!\n");
        return;
    }

    tickets[idx].paymentStatus = 1;
    printf("Thanh toan thanh cong! Ve da duoc cap nhat trang thai.\n");
}

/* TASK 7: Khoa / Huy ve */
void lockCancelTicket() {
    char id[50];
    int seat;
    int action;

    printf("Nhap ma chuyen xe: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    printf("Nhap so ghe: ");
    if (scanf("%d", &seat) != 1) {
        clearInput();
        printf("So ghe khong hop le!\n");
        return;
    }
    clearInput();

    int idx = findTicketIndex(id, seat);
    if (idx == -1) {
        printf("Khong tim thay ve!\n");
        return;
    }

    struct Ticket *t = &tickets[idx];

    printf("Chon hanh dong: 1 = Khoa ve, 2 = Huy ve\n");
    printf("Nhap lua chon: ");
    if (scanf("%d", &action) != 1) {
        clearInput();
        printf("Lua chon khong hop le!\n");
        return;
    }
    clearInput();

    if (t->active == 0) {
        printf("Ve nay da bi huy truoc do. Khong the thao tac.\n");
        return;
    }

    if (action == 1) { /* Khoa ve */
        if (t->locked == 1) {
            printf("Ve da bi khoa truoc do.\n");
            return;
        }
        t->locked = 1;
        printf("Khoa ve thanh cong. Ve khong the chinh sua/huy/thanhtoan.\n");
    } else if (action == 2) { /* Huy ve */
        if (t->paymentStatus == 1) {
            printf("Ve da duoc thanh toan. Khong the huy!\n");
            return;
        }
        /* Huy => giam bookedSeats cua chuyen */
        int tripIdx = findTripIndex(id);
        if (tripIdx != -1) {
            if (trips[tripIdx].bookedSeats > 0)
                trips[tripIdx].bookedSeats--;
        }
        t->active = 0;
        printf("Huy ve thanh cong. Ghe da trong\n");
    } else {
        printf("Lua chon khong hop le.\n");
    }
}

/* TASK 8: Bao cao doanh thu & thong ke */
void reportRevenueStats() {
    char fromBuf[64], toBuf[64], typeBuf[8];
    long fromMin = -1, toMin = -1;
    int type = 1;

    // NHaP fromDate
    while (1) {
        printf("Nhap fromDate (dd/mm/yyyy-hh:mm) (Enter de bo qua): ");
        if (!fgets(fromBuf, sizeof(fromBuf), stdin)) return;
        fromBuf[strcspn(fromBuf, "\n")] = 0;
        if (strlen(fromBuf) == 0) break; // Bo qua
        
        if (!isValidDateTime(fromBuf)) {
            printf("fromDate khong hop le! Vui long nhap dung dinh dang va thoi gian.\n");
            continue;
        }
        fromMin = convertToMinutes(fromBuf);
        break;
    }

    // NHaP toDate
    while (1) {
        printf("Nhap toDate (dd/mm/yyyy-hh:mm) (Enter de bo qua): ");
        if (!fgets(toBuf, sizeof(toBuf), stdin)) return;
        toBuf[strcspn(toBuf, "\n")] = 0;
        if (strlen(toBuf) == 0) break; // Bo qua
        
        if (!isValidDateTime(toBuf)) {
            printf("toDate khong hop le! Vui long nhap dung dinh dang va thoi gian.\n");
            continue;
        }
        toMin = convertToMinutes(toBuf);
        break;
    }
    
    // KIeM TRA PHaM VI
    if (fromMin != -1 && toMin != -1 && fromMin > toMin) {
        printf("fromDate phai nho hon hoac bang toDate.\n");
        return;
    }

    printf("Chon loai bao cao:\n");
    printf("1 = Tong doanh thu\n");
    printf("2 = Thong ke theo chuyen xe\n");
    printf("3 = Thong ke theo khoang thoi gian\n");
    printf("Nhap type: ");
    if (!fgets(typeBuf, sizeof(typeBuf), stdin)) return;
    type = atoi(typeBuf);
    if (!(type >= 1 && type <= 3)) {
        printf("Type khong hop le.\n");
        return;
    }

    if (type == 1) {
        /* Total revenue = sum price cua vé dã thanh toán (paymentStatus==1) và active==1*/
       
        long total = 0;
        for (int i = 0; i < ticketCount; i++) {
            if (tickets[i].active != 1) continue;
            if (tickets[i].paymentStatus != 1) continue;
            int trIdx = findTripIndex(tickets[i].tripId);
            if (trIdx == -1) continue;
            long tripMin = convertToMinutes(trips[trIdx].dateTime);
            if ((fromMin != -1 && (tripMin == -1 || tripMin < fromMin)) ||
                (toMin != -1 && (tripMin == -1 || tripMin > toMin))) {
                continue;
            }
            total += tickets[i].price;
        }
        printf("=== Tong doanh thu: %ld VND ===\n", total);
    } else if (type == 2) {
        /**/
        printf("+--------+----------------------+------+----+-----------+------+\n");
        printf("| Trip ID| Noi Xuat Phat        |Booked|Paid|Cancelled|Active|\n");
        printf("+--------+----------------------+------+----+-----------+------+\n");
        
        for (int i = 0; i < tripCount; i++) {
            long tripMin = convertToMinutes(trips[i].dateTime);
            if ((fromMin != -1 && (tripMin == -1 || tripMin < fromMin)) ||
                (toMin != -1 && (tripMin == -1 || tripMin > toMin))) {
                continue;
            }
            int booked = 0, paid = 0, canceled = 0, active = 0;
            for (int j = 0; j < ticketCount; j++) {
                if (strcmp(tickets[j].tripId, trips[i].tripId) != 0) continue;
                booked++;
                if (tickets[j].active == 0) canceled++;
                else active++;
                if (tickets[j].paymentStatus == 1 && tickets[j].active == 1) paid++;
            }
            printf("| %-6s | %-20s | %-4d | %-2d | %-9d | %-4d |\n",
                       trips[i].tripId, trips[i].departure.name, booked, paid, canceled, active);
        }
        printf("+--------+----------------------+------+----+-----------+------+\n");

    } else if (type == 3) {
        /* thong ke sp ve da dat thanh toan huy */
        int totalBooked = 0, totalPaid = 0, totalCancelled = 0, totalActive = 0;
        for (int i = 0; i < ticketCount; i++) {
            int trIdx = findTripIndex(tickets[i].tripId);
            if (trIdx == -1) continue;
            long tripMin = convertToMinutes(trips[trIdx].dateTime);
            if ((fromMin != -1 && (tripMin == -1 || tripMin < fromMin)) ||
                (toMin != -1 && (tripMin == -1 || tripMin > toMin))) {
                continue;
            }
            totalBooked++;
            if (tickets[i].active == 0) totalCancelled++;
            else totalActive++;
            if (tickets[i].paymentStatus == 1 && tickets[i].active == 1) totalPaid++;
        }
        printf("=== Thong ke theo khoang thoi gian ===\n");
        printf("Tong so ve duoc dat: %d\n", totalBooked);
        printf("Tong so ve da thanh toan: %d\n", totalPaid);
        printf("Tong so ve da huy: %d\n", totalCancelled);
        printf("Tong so ve con hieu luc: %d\n", totalActive);
    }
}

/* Danh sach chuyen di (phan trang) */
void listTrips() {
    if (tripCount == 0)
    {
        printf("Chua co chuyen di.\n");
        return;
    }

    const int pageSize = 5;
    int totalPages = (tripCount + pageSize - 1) / pageSize;
    int page = 1;
    char choice;

    while (1)
    {
        system("cls");
        setColor(1 * 16 + 15);  
        printf("===== DANH SACH CHUYEN DI (Trang %d / %d) =====\n\n", page, totalPages);
        setColor(7);
        setColor(3 * 16 + 15);
        printf("+----------+----------------------+----------------------+---------------------+--------+--------+\n");
        printf("| Trip ID  | Noi Xuat Phat        | Noi Ket Thuc         | Ngay Gio            | Booked | Total  |\n");
        printf("+----------+----------------------+----------------------+---------------------+--------+--------+\n");
        setColor(7);

        int start = (page - 1) * pageSize;
        int end = start + pageSize;
        if (end > tripCount) end = tripCount;

        for (int i = start; i < end; i++)
        {
            printf("| %-8s | %-20s | %-20s | %-19s | %-6d | %-6d |\n",
                trips[i].tripId,
                trips[i].departure.name,
                trips[i].destination.name,
                trips[i].dateTime,
                trips[i].bookedSeats,
                trips[i].totalSeats
            );
        }

        printf("+----------+----------------------+----------------------+---------------------+--------+--------+\n");

        printf("\nN: Trang sau | P: Trang truoc | 0: Thoat\n");
        printf("Nhap lua chon: ");

        scanf(" %c", &choice);
        clearInput();
        system("cls");

        if (choice == '0')
            break;
        else if ((choice == 'N' || choice == 'n') && page < totalPages)
            page++;
        else if ((choice == 'P' || choice == 'p') && page > 1)
            page--;
    }
}

/* MENU */
int getChoice() {
    char buf[32];
    int choice;
    while (1) {
        printf("Lua chon cua ban: ");
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = 0;
        if (sscanf(buf, "%d", &choice) == 1) return choice;
    }
}

int main() {
    int choice;
    setColor(4 * 16 + 15);
    printf("                                      CHAO MUNG DEN HE THONG QUAN LY!                                          \n");
    setColor(7);
    /*mau*/ 
    /* LUU Y: cac trip mau phai co dateTime theo dinh dang dd/mm/yyyy-hh:mm neu muon chuc nang loc hoat dong chinh xac */
    trips[tripCount++] = (struct Trip){
        "TR001",
        {"Ha Noi", "Ben xe My Dinh"},
        {"Thanh Hoa", "Ben xe 36"},
        "28/12/2025-08:30",
        40, 2
    };

    trips[tripCount++] = (struct Trip){
        "TR002",
        {"Da Nang", "Ben xe Trung Tam"},
        {"Hue", "Ben xe Phia Nam"},
        "30/12/2025-14:00",
        50, 1
    };

    // Vi du nam nhuan (2024 chia het cho 4)
    trips[tripCount++] = (struct Trip){
        "TR003",
        {"Ho Chi Minh", "Ben xe Mien Dong"},
        {"Vung Tau", "Ben xe Vung Tau"},
        "29/02/2024-07:15", // Ngày 29/02/2024 (Hop le)
        45, 0
    };
    
    // Vi du nam khong nhuan (2023 không chia het cho 4)
    trips[tripCount++] = (struct Trip){
        "TR004",
        {"Can Tho", "Ben xe Can Tho"},
        {"Ha Noi", "Ben xe My Dinh"},
        "28/02/2023-10:00", // Ngay 28/02/2023 (Hop le)
        35, 0
    };

    /* du lieu mau ve */
    tickets[ticketCount++] = (struct Ticket){"TR001", {"Nguyen Van A", "0123456789"}, 0, 0, "25/12/2025-10:00", 20000, 0, 1};
    tickets[ticketCount++] = (struct Ticket){"TR001", {"Le Thi B", "0987654321"}, 2, 0, "26/12/2025-11:00", 20000, 0, 1};
    tickets[ticketCount++] = (struct Ticket){"TR002", {"Tran C", "0912345678"}, 1, 0, "28/12/2025-09:00", 20000, 0, 1};

    while (1) {
        printf("\n  =====================================\n");
        setColor(2 * 16 + 15);
        printf("\n  |           QUAN LY XE KHACH         |\n");
        setColor(7);
        printf("  |1. Them chuyen xe                   |\n");
        printf("  |2. Cap nhat chuyen xe               |\n");
        printf("  |3. Dat ve                           |\n");
        printf("  |4. Kiem tra trang thai ve           |\n");
        printf("  |5. Hien thi danh sach chuyen di     |\n");
        printf("  |6. Thanh toan                       |\n");
        printf("  |7. Khoa/Huy ve                      |\n");
        printf("  |8. Doanh thu & thong ke             |\n");
        printf("  |9. Thoat                            |\n");
        printf(" ======================================\n");

        choice = getChoice();

        switch (choice) {
            case 1: {
                system("cls");
                addTrip();
                break;
            }
            case 2:{
                system("cls");
                updateTrip(); 
                break;
            }
            case 3:{
                system("cls");           
                bookTicket();
                break;
            }       
            case 4:{
                system("cls");                      
                checkTicketStatus();
                break;
            }
            case 5:{
                system("cls");           
                listTrips();
                break;
            }
            case 6:{
                system("cls");
                payTicket();
                break;
            } 
            case 7:{
                system("cls");
                lockCancelTicket();
                break;
            }
            case 8:{
                system("cls");
                reportRevenueStats();
                break;
            }
            case 9:{
                printf("Thoat chuong trinh...\n");
                return 0;
            }
            default:
                printf("Lua chon khong hop le. Vui long chon tu 1 den 9.\n");
        }
    }
}
