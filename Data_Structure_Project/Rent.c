#include "Rent.h"

ListStaff LS;           // List Staff Aktif
ListStaff ListHistory;  // List ex-Staff (History)
ListCar LC;             // List Mobil
string TANGGAL_HARI_INI = "26-11-2025";

// ============================================================================
// UI HELPER FUNCTIONS
// ============================================================================

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void printHeader(const char* title) {
    system("cls");
    setColor(COLOR_HEADER);
    printf("\n\t=============================================");
    printf("\n\t  %s", title);
    printf("\n\t=============================================\n");
    setColor(COLOR_NORMAL);
}

void pressAnyKey() {
    setColor(COLOR_WARN);
    printf("\n\t---------------------------------------------");
    printf("\n\t Tekan tombol apapun untuk melanjutkan...");
    setColor(COLOR_NORMAL);
    getch();
}

// Interactive Menu
int interactiveMenu(char *title, char *options[], int n) {
    int selected = 0;
    int key;
    int i;

    while (1) {
        system("cls");
        setColor(COLOR_HEADER);
        printf("\n\t=================================================\n");
        printf("\t  %s\n", title);
        printf("\t=================================================\n\n");
        
        for (i = 0; i < n; i++) {
            if (i == selected) {
                setColor(COLOR_SELECT); // Highlight
                printf("\t  > %-35s \n", options[i]);
                setColor(COLOR_NORMAL);
            } else {
                setColor(COLOR_NORMAL);
                printf("\t    %s \n", options[i]);
            }
        }
        
        setColor(COLOR_GRAY);
        printf("\n\t---------------------------------------------");
        printf("\n\t[UP/DOWN] Navigasi  [ENTER] Pilih");
        setColor(COLOR_NORMAL);

        key = getch();
        if (key == 224) { // Arrow keys prefix
            key = getch();
            if (key == KEY_UP && selected > 0) selected--;
            if (key == KEY_DOWN && selected < n - 1) selected++;
        } else if (key == KEY_ENTER) {
            return selected + 1; // Return 1-based index
        } else if (key == KEY_ESC) {
            return 0; // Return 0 for Exit/Back
        }
    }
}

// ============================================================================
// UTILITIES & VALIDATION
// ============================================================================

int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

long dateToDays(char *date) {
    int i;
    int d = atoi(date);
    int m = atoi(date + 3);
    int y = atoi(date + 6);
    long totalDays = 0;
    
    for (i = 1900; i < y; i++) {
        totalDays += isLeap(i) ? 366 : 365;
    }

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    for (i = 1; i < m; i++) {
        totalDays += daysInMonth[i];
        if (i == 2 && isLeap(y)) totalDays++;
    }

    totalDays += d;
    return totalDays;
}

int isValidDate(char *date) {
    int i;
    if (strlen(date) != 10) return 0;
    if (date[2] != '-' || date[5] != '-') return 0;
    
    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return 0;
    }

    int d = atoi(date);
    int m = atoi(date + 3);
    int y = atoi(date + 6);

    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > 31) return 0;
    if (y < 1900 || y > 2100) return 0;

    if (m == 2) {
        if (isLeap(y)) {
            if (d > 29) return 0;
        } else {
            if (d > 28) return 0;
        }
    } else if (m == 4 || m == 6 || m == 9 || m == 11) {
        if (d > 30) return 0;
    }

    return 1;
}

// ============================================================================
// DATA STRUCTURE & ALLOCATION
// ============================================================================

void createEmptyListStaff(ListStaff *L) {
    L->first = NULL;
}
void createEmptyListCar(ListCar *L) {
    L->first = NULL;
}

adrStaff alokasiStaff(string NIP, string nama, string tgl_masuk, string no_telp) {
    adrStaff P = (adrStaff)malloc(sizeof(Staff));
    if (P != NULL) {
        strcpy(P->NIP, NIP);
        strcpy(P->nama, nama);
        strcpy(P->tgl_masuk, tgl_masuk);
        strcpy(P->no_telp, no_telp); 
        P->loan_aktif = NULL;
        P->riwayat_loan = NULL;
        P->next = NULL;
    }
    return P;
}

adrCar alokasiCar(string plat, string merk, string warna) {
    adrCar P = (adrCar)malloc(sizeof(Car));
    if (P != NULL) {
        strcpy(P->plat_nomor, plat);
        strcpy(P->merk, merk);
        strcpy(P->warna, warna);
        strcpy(P->status, "Tersedia");
        P->next = NULL;
    }
    return P;
}

adrLoan alokasiLoan(adrCar mobil, string tgl_pinjam, int durasi, string tujuan) {
    adrLoan L = (adrLoan)malloc(sizeof(Loan));
    if (L != NULL) {
        strcpy(L->tanggal_pinjam, tgl_pinjam);
        L->rencana_durasi = durasi;
        strcpy(L->tujuan, tujuan);
        strcpy(L->tanggal_kembali, "-");
        L->mobil_dipinjam = mobil;
        L->next = NULL;
    }
    return L;
}

// ============================================================================
// SEARCH & INSERT/DELETE HELPERS
// ============================================================================

adrCar findCar(string plat_nomor) {
    adrCar P = LC.first;
    while (P != NULL) {
        if (strcmpi(P->plat_nomor, plat_nomor) == 0) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrStaff findStaff(string NIP) {
    adrStaff P = LS.first;
    while (P != NULL) {
        if (strcmpi(P->NIP, NIP) == 0) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrStaff findHistoryStaff(string NIP) {
    adrStaff P = ListHistory.first;
    while (P != NULL) {
        if (strcmpi(P->NIP, NIP) == 0) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void insertFirstCar(adrCar P) {
    P->next = LC.first;
    LC.first = P;
}

void insertFirstStaff(adrStaff P) {
    P->next = LS.first;
    LS.first = P;
}

void insertFirstHistory(adrStaff P) {
    P->next = ListHistory.first;
    ListHistory.first = P;
}

void deleteAfterCar(adrCar Prec, adrCar *Pdel) {
    *Pdel = Prec->next;
    Prec->next = (*Pdel)->next;
    free(*Pdel);
}
void deleteFirstCar(adrCar *Pdel) {
    *Pdel = LC.first;
    LC.first = LC.first->next;
    free(*Pdel);
}
void deleteAfterStaff(adrStaff Prec, adrStaff *Pdel) {
    *Pdel = Prec->next;
    Prec->next = (*Pdel)->next;
    free(*Pdel);
}
void deleteFirstStaff(adrStaff *Pdel) {
    *Pdel = LS.first;
    LS.first = LS.first->next;
    free(*Pdel); 
}

// ============================================================================
// CAR MANAGEMENT (CRUD)
// ============================================================================

void entriMobil() {
    printHeader("ENTRI DATA MOBIL BARU");
    string plat, merk, warna;
    
    strcpy(plat, "");
    strcpy(merk, "");
    strcpy(warna, "");
    
    while (strlen(plat) == 0) {
        printf("\n\t [?] Nomor Plat  : "); fflush(stdin); gets(plat);
        if (strlen(plat) == 0) { setColor(COLOR_ERROR); printf("\t     [!] ERROR: Plat tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    if (findCar(plat) != NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Nomor Plat sudah terdaftar.\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    while (strlen(merk) == 0) {
        printf("\n\t [?] Merk Mobil  : "); fflush(stdin); gets(merk);
        if (strlen(merk) == 0) { setColor(COLOR_ERROR); printf("\t     [!] ERROR: Merk tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    while (strlen(warna) == 0) {
        printf("\n\t [?] Warna Mobil : "); fflush(stdin); gets(warna);
        if (strlen(warna) == 0) { setColor(COLOR_ERROR); printf("\t     [!] ERROR: Warna tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrCar newCar = alokasiCar(plat, merk, warna);
    if (newCar != NULL) {
        insertFirstCar(newCar);
        printf("\n\t ---------------------------------------------");
        setColor(COLOR_SUCCESS);
        printf("\n\t [V] SUKSES: Mobil Plat %s berhasil disimpan.\n", plat);
        setColor(COLOR_NORMAL);
    } else {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Gagal alokasi memori.\n");
        setColor(COLOR_NORMAL);
    }
    pressAnyKey();
}

void editMobil() {
    printHeader("EDIT DATA MOBIL");
    string plat, merk, warna;
    
    strcpy(plat, "");
    strcpy(merk, "");
    strcpy(warna, "");
    
    while (strlen(plat) == 0) {
        printf("\n\t [?] Masukkan Nomor Plat Target : "); fflush(stdin); gets(plat);
        if (strlen(plat) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Input tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrCar target = findCar(plat);

    if (target == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Mobil Plat %s tidak ditemukan.\n", plat);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    printf("\n\t --- Data Saat Ini ---");
    printf("\n\t Merk  : %s", target->merk);
    printf("\n\t Warna : %s", target->warna);
    
    printf("\n\n\t --- Masukkan Data Baru ---");

    while (strlen(merk) == 0) {
        printf("\n\t [?] Merk Baru  : "); fflush(stdin); gets(merk);
        if (strlen(merk) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Merk tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    while (strlen(warna) == 0) {
        printf("\n\t [?] Warna Baru : "); fflush(stdin); gets(warna);
        if (strlen(warna) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Warna tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    strcpy(target->merk, merk);
    strcpy(target->warna, warna);

    printf("\n\t ---------------------------------------------");
    setColor(COLOR_SUCCESS);
    printf("\n\t [V] SUKSES: Data Mobil %s berhasil diperbarui.\n", plat);
    setColor(COLOR_NORMAL);
    pressAnyKey();
}

void hapusMobil() {
    printHeader("HAPUS DATA MOBIL");
    string plat;
    strcpy(plat, "");
    
    while (strlen(plat) == 0) {
        printf("\n\t [?] Masukkan Nomor Plat Target : "); fflush(stdin); gets(plat);
        if (strlen(plat) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Input tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrCar Pdel = NULL;
    adrCar Prec = NULL;

    if (LC.first == NULL) {
        printf("\n\t [!] Daftar mobil kosong.\n");
        pressAnyKey(); return;
    }

    if (strcmp(LC.first->plat_nomor, plat) == 0) {
        if (strcmp(LC.first->status, "Dipinjam") == 0) {
            setColor(COLOR_ERROR);
            printf("\n\t [X] GAGAL: Mobil %s sedang DIPINJAM.", plat);
            setColor(COLOR_NORMAL);
            pressAnyKey(); return;
        }
        deleteFirstCar(&Pdel);
        setColor(COLOR_SUCCESS);
        printf("\n\t [V] SUKSES: Mobil %s berhasil dihapus.\n", plat);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    Prec = LC.first;
    while (Prec->next != NULL && strcmp(Prec->next->plat_nomor, plat) != 0) {
        Prec = Prec->next;
    }

    if (Prec->next != NULL) {
        if (strcmp(Prec->next->status, "Dipinjam") == 0) {
            setColor(COLOR_ERROR);
            printf("\n\t [X] GAGAL: Mobil %s sedang DIPINJAM.", plat);
            setColor(COLOR_NORMAL);
            pressAnyKey(); return;
        }
        deleteAfterCar(Prec, &Pdel);
        setColor(COLOR_SUCCESS);
        printf("\n\t [V] SUKSES: Mobil %s berhasil dihapus.\n", plat);
        setColor(COLOR_NORMAL);
    } else {
        setColor(COLOR_ERROR);
        printf("\n\t [!] ERROR: Mobil Plat %s tidak ditemukan.\n", plat);
        setColor(COLOR_NORMAL);
    }
    pressAnyKey();
}

// ============================================================================
// SOURCE: STAFF MANAGEMENT (CRUD)
// ============================================================================

void entriStaf() {
    printHeader("ENTRI DATA STAF BARU");
    string NIP_input;
    string no_telp_input;
    string nama, tgl_masuk;

    strcpy(NIP_input, "");
    strcpy(nama, "");
    strcpy(tgl_masuk, "");
    strcpy(no_telp_input, "");
    
    while (strlen(NIP_input) == 0) {
        printf("\n\t [?] NIP Staf       : "); fflush(stdin); gets(NIP_input);
        if (strlen(NIP_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] NIP tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }
    
    if (findStaff(NIP_input) != NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: NIP sudah terdaftar aktif.\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }
    if (findHistoryStaff(NIP_input) != NULL) {
         setColor(COLOR_ERROR);
         printf("\n\t [X] ERROR: NIP milik Ex-Staff (Ada di History).\n");
         setColor(COLOR_NORMAL);
         pressAnyKey(); return;
    }

    while (strlen(nama) == 0) {
        printf("\n\t [?] Nama Lengkap   : "); fflush(stdin); gets(nama);
        if (strlen(nama) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Nama tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    while (!isValidDate(tgl_masuk)) {
        printf("\n\t [?] Tgl Masuk (dd-mm-yyyy) : "); fflush(stdin);gets(tgl_masuk);
        if (!isValidDate(tgl_masuk)) { setColor(COLOR_ERROR); printf("\t     [!] Format Salah! Contoh: 01-01-2024"); setColor(COLOR_NORMAL); }
    }

    while (strlen(no_telp_input) == 0) {
        printf("\n\t [?] Nomor Telepon  : "); fflush(stdin); gets(no_telp_input);
        if (strlen(no_telp_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] No Telp tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrStaff newStaff = alokasiStaff(NIP_input, nama, tgl_masuk, no_telp_input);
    if (newStaff != NULL) {
        insertFirstStaff(newStaff);
        printf("\n\t ---------------------------------------------");
        setColor(COLOR_SUCCESS);
        printf("\n\t [V] SUKSES: Staf %s (%s) berhasil ditambahkan.\n", nama, NIP_input);
        setColor(COLOR_NORMAL);
    } else {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Gagal alokasi memori.\n");
        setColor(COLOR_NORMAL);
    }
    pressAnyKey();
}

void editStaf() {
    printHeader("EDIT DATA STAF");
    string NIP_input, NIP_baru;
    string no_telp_input;
    string nama, tgl_masuk; 

    strcpy(NIP_input, "");
    strcpy(NIP_baru, "");
    strcpy(nama, "");
    strcpy(tgl_masuk, "");
    strcpy(no_telp_input, "");
    
    while (strlen(NIP_input) == 0) {
        printf("\n\t [?] Masukkan NIP Target : "); fflush(stdin); gets(NIP_input);
        if (strlen(NIP_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] NIP tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrStaff target = findStaff(NIP_input);

    if (target == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Staf dengan NIP %s tidak ditemukan.\n", NIP_input);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    printf("\n\t --- Data Lama ---");
    printf("\n\t Nama      : %s", target->nama);
    printf("\n\t Tgl Masuk : %s", target->tgl_masuk);
    printf("\n\t No Telp   : %s", target->no_telp);

    printf("\n\n\t --- Masukkan Data Baru ---");

    printf("\n\t [?] NIP Baru (ENTER jika tetap) : "); fflush(stdin); gets(NIP_baru);
    if (strlen(NIP_baru) > 0) {
        if (strcmp(NIP_baru, target->NIP) != 0) {
            if (findStaff(NIP_baru) != NULL) {
                setColor(COLOR_ERROR);
                printf("\t     [!] ERROR: NIP %s sudah digunakan!", NIP_baru);
                setColor(COLOR_NORMAL);
                pressAnyKey(); return;
            } else {
                strcpy(target->NIP, NIP_baru);
                setColor(COLOR_WARN);
                printf("\t     [i] NIP diubah menjadi %s.", NIP_baru);
                setColor(COLOR_NORMAL);
                strcpy(NIP_input, NIP_baru);
            }
        }
    }

    while (strlen(nama) == 0) {
        printf("\n\t [?] Nama Baru        : "); fflush(stdin);gets(nama);
        if (strlen(nama) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Nama tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    while (!isValidDate(tgl_masuk)) {
        printf("\n\t [?] Tgl Masuk Baru  : "); fflush(stdin);gets(tgl_masuk);
        if (!isValidDate(tgl_masuk)) { setColor(COLOR_ERROR); printf("\t     [!] Format Tanggal Salah (dd-mm-yyyy)!"); setColor(COLOR_NORMAL); }
    }

    while (strlen(no_telp_input) == 0) {
        printf("\n\t [?] No Telp Baru    : "); fflush(stdin);gets(no_telp_input);
        if (strlen(no_telp_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] No Telp tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }
    
    strcpy(target->nama, nama);
    strcpy(target->tgl_masuk, tgl_masuk);
    strcpy(target->no_telp, no_telp_input);

    printf("\n\t ---------------------------------------------");
    setColor(COLOR_SUCCESS);
    printf("\n\t [V] SUKSES: Data Staf berhasil diperbarui.\n");
    setColor(COLOR_NORMAL);
    pressAnyKey();
}

void hapusStaf() {
    printHeader("HAPUS DATA STAF");
    string NIP_input;
    strcpy(NIP_input, "");
    
    while (strlen(NIP_input) == 0) {
        printf("\n\t [?] Masukkan NIP Target : "); fflush(stdin); gets(NIP_input);
        if (strlen(NIP_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] NIP tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrStaff Pdel = NULL;
    adrStaff Prec = NULL;
    adrStaff Target = NULL;

    if (LS.first == NULL) {
        printf("\n\t [!] Daftar staf kosong.\n");
        pressAnyKey(); return;
    }

    if (strcmp(LS.first->NIP, NIP_input) == 0) {
        Target = LS.first;
        Prec = NULL;
    } else {
        Prec = LS.first;
        while (Prec->next != NULL && strcmp(Prec->next->NIP, NIP_input) != 0) {
            Prec = Prec->next;
        }
        if (Prec->next != NULL) {
            Target = Prec->next;
        }
    }

    if (Target == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Staf NIP %s tidak ditemukan.\n", NIP_input);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    if (Target->loan_aktif != NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [!] DITOLAK: Staf sedang meminjam mobil.", NIP_input);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    // LOGIC DELETE (MOVE IT TO HISTORY)
    if (Target->riwayat_loan != NULL) {
        adrStaff historyNode = alokasiStaff(Target->NIP, Target->nama, Target->tgl_masuk, Target->no_telp);
        
        char newName[100];
        strcpy(newName, "[Ex] ");
        strcat(newName, Target->nama);
        strcpy(historyNode->nama, newName);
        strcpy(historyNode->no_telp, "-");

        historyNode->riwayat_loan = Target->riwayat_loan;
        Target->riwayat_loan = NULL; 

        insertFirstHistory(historyNode);

        if (Prec == NULL) deleteFirstStaff(&Pdel);
        else deleteAfterStaff(Prec, &Pdel);

        printf("\n\t ---------------------------------------------");
        setColor(COLOR_WARN);
        printf("\n\t [i] INFO: Staf memiliki riwayat transaksi.");
        printf("\n\t     Data DIPINDAHKAN ke Arsip (History).");
        printf("\n\t     Nama di Arsip: %s", newName);
        setColor(COLOR_NORMAL);

    } else {
        if (Prec == NULL) deleteFirstStaff(&Pdel);
        else deleteAfterStaff(Prec, &Pdel);
        
        printf("\n\t ---------------------------------------------");
        setColor(COLOR_SUCCESS);
        printf("\n\t [V] SUKSES: Staf %s dihapus permanen.\n", NIP_input);
        setColor(COLOR_NORMAL);
    }
    
    pressAnyKey();
}

// ============================================================================
// LOAN TRANSACTIONS
// ============================================================================

void peminjamanMobil() {
    printHeader("TRANSAKSI PEMINJAMAN");
    string NIP_input; 
    int durasi_input;
    string plat, tgl_pinjam, tujuan;
    int valid = 0;
    
    strcpy(plat, "");
    strcpy(tgl_pinjam, "");
    strcpy(tujuan, "");
    strcpy(NIP_input, "");

    while (strlen(NIP_input) == 0) {
        printf("\n\t [?] NIP Peminjam   : "); fflush(stdin); gets(NIP_input);
        if (strlen(NIP_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] NIP tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrStaff staff = findStaff(NIP_input);
    if (staff == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Staf NIP %s tidak valid/aktif.\n", NIP_input);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }
    
    // [VALIDATION] CONSTRAINT 1 STAFF = 1 ACTIVE LOAN
    if (staff->loan_aktif != NULL) {
        setColor(COLOR_WARN);
        printf("\n\t [!] ALERT: Staf %s masih memiliki pinjaman aktif.\n", staff->nama);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    while (strlen(plat) == 0) {
        printf("\n\t [?] Plat Mobil     : "); fflush(stdin);gets(plat);
        if (strlen(plat) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Plat tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrCar car = findCar(plat);
    if (car == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Mobil Plat %s tidak ditemukan.\n", plat);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    if (strcmp(car->status, "Dipinjam") == 0) {
        setColor(COLOR_WARN);
        printf("\n\t [!] ALERT: Mobil %s sedang dipinjam orang lain.\n", car->merk);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    while (!isValidDate(tgl_pinjam)) {
        printf("\n\t [?] Tgl Pinjam (dd-mm-yyyy) : ");fflush(stdin);gets(tgl_pinjam);
        if (!isValidDate(tgl_pinjam)) { setColor(COLOR_ERROR); printf("\t     [!] Format Tanggal Salah!"); setColor(COLOR_NORMAL); }
    }
    
    valid = 0;
    while (!valid) {
        printf("\n\t [?] Durasi (Hari)  : "); 
        if (scanf("%d", &durasi_input) == 1) {
            if (durasi_input > 0) valid = 1;
            else { setColor(COLOR_ERROR); printf("\t     [!] Durasi harus > 0!"); setColor(COLOR_NORMAL); }
        } else {
            setColor(COLOR_ERROR);
            printf("\t     [!] Input harus angka!");
            setColor(COLOR_NORMAL);
            while (getchar() != '\n');
        }
    }
    while (getchar() != '\n');
    
    while (strlen(tujuan) == 0) {
        printf("\n\t [?] Tujuan         : "); fflush(stdin); gets(tujuan);
        if (strlen(tujuan) == 0) { setColor(COLOR_ERROR); printf("\t     [!] Tujuan tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrLoan newLoan = alokasiLoan(car, tgl_pinjam, durasi_input, tujuan);
    if (newLoan == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: System Error (Memory).\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    strcpy(car->status, "Dipinjam");
    staff->loan_aktif = newLoan;
 
    newLoan->next = staff->riwayat_loan;
    staff->riwayat_loan = newLoan;

    printf("\n\t ---------------------------------------------");
    setColor(COLOR_SUCCESS);
    printf("\n\t [V] TRANSAKSI BERHASIL DICATAT.");
    printf("\n\t     Mobil : %s (%s)", car->merk, plat);
    printf("\n\t     Peminjam : %s", staff->nama);
    setColor(COLOR_NORMAL);
    pressAnyKey();
}

void pengembalianMobil() {
    printHeader("TRANSAKSI PENGEMBALIAN");
    string NIP_input; 
    string tgl_kembali;
    int valid = 0;

    strcpy(tgl_kembali, "");
    strcpy(NIP_input, "");
    
    while (strlen(NIP_input) == 0) {
        printf("\n\t [?] NIP Peminjam   : "); fflush(stdin); gets(NIP_input);
        if (strlen(NIP_input) == 0) { setColor(COLOR_ERROR); printf("\t     [!] NIP tidak boleh kosong!"); setColor(COLOR_NORMAL); }
    }

    adrStaff staff = findStaff(NIP_input);
    if (staff == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Staf tidak ditemukan.\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    if (staff->loan_aktif == NULL) {
        setColor(COLOR_WARN);
        printf("\n\t [i] INFO: Staf %s tidak ada pinjaman aktif.\n", staff->nama);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    printf("\n\t --- Detail Peminjaman ---");
    printf("\n\t Mobil      : %s (%s)", staff->loan_aktif->mobil_dipinjam->merk, staff->loan_aktif->mobil_dipinjam->plat_nomor);
    printf("\n\t Tgl Pinjam : %s", staff->loan_aktif->tanggal_pinjam);
    printf("\n\t Rencana    : %d Hari", staff->loan_aktif->rencana_durasi);
    printf("\n\t -------------------------");

    while (!isValidDate(tgl_kembali)) {
        printf("\n\n\t [?] Tgl Kembali (dd-mm-yyyy) : "); fflush(stdin);gets(tgl_kembali);
        if (!isValidDate(tgl_kembali)) {
            setColor(COLOR_ERROR);
            printf("\t     [!] Format Tanggal Salah!");
            setColor(COLOR_NORMAL);
        } else {
            long daysPinjam = dateToDays(staff->loan_aktif->tanggal_pinjam);
            long daysKembali = dateToDays(tgl_kembali);
            if (daysKembali < daysPinjam) {
                setColor(COLOR_ERROR);
                printf("\t     [!] Tgl Kembali tidak valid (Mundur)!");
                setColor(COLOR_NORMAL);
                strcpy(tgl_kembali, ""); 
            }
        }
    }

    long dPinjam = dateToDays(staff->loan_aktif->tanggal_pinjam);
    long dKembali = dateToDays(tgl_kembali);
    int durasiAktual = (int)(dKembali - dPinjam);
    int overtime = durasiAktual - staff->loan_aktif->rencana_durasi;

    printf("\n\t --- Analisis Pengembalian ---");
    printf("\n\t Durasi Aktual : %d Hari", durasiAktual);
    
    if (overtime > 0) {
        setColor(COLOR_ERROR);
        printf("\n\t STATUS        : [!] TERLAMBAT %d HARI", overtime);
        printf("\n\t DENDA         : Kenakan denda sesuai regulasi.");
        setColor(COLOR_NORMAL);
    } else if (overtime < 0) {
        setColor(COLOR_SUCCESS);
        printf("\n\t STATUS        : LEBIH AWAL (%d Hari)", abs(overtime));
        setColor(COLOR_NORMAL);
    } else {
        setColor(COLOR_SUCCESS);
        printf("\n\t STATUS        : TEPAT WAKTU");
        setColor(COLOR_NORMAL);
    }

    adrCar car = staff->loan_aktif->mobil_dipinjam;
    strcpy(car->status, "Tersedia");
    
    strcpy(staff->loan_aktif->tanggal_kembali, tgl_kembali); 
    staff->loan_aktif = NULL; 

    setColor(COLOR_SUCCESS);
    printf("\n\n\t [V] SUKSES: Mobil Telah Dikembalikan.\n");
    setColor(COLOR_NORMAL);
    pressAnyKey();
}

// ============================================================================
// DISPLAY & REPORTING
// ============================================================================

void swapCarNodeData(adrTmpCar A, adrTmpCar B) {
    TmpCar temp;
    strcpy(temp.plat, A->plat);
    strcpy(temp.merk, A->merk);
    strcpy(temp.warna, A->warna);
    strcpy(temp.status, A->status);

    strcpy(A->plat, B->plat);
    strcpy(A->merk, B->merk);
    strcpy(A->warna, B->warna);
    strcpy(A->status, B->status);

    strcpy(B->plat, temp.plat);
    strcpy(B->merk, temp.merk);
    strcpy(B->warna, temp.warna);
    strcpy(B->status, temp.status);
}

void tampilDataMobil() {
    //SORTING
    char *sortOptions[] = {"Nomor Plat", "Merk Mobil"};
    int choice = interactiveMenu("URUTKAN DATA MOBIL BERDASARKAN", sortOptions, 2);
    
    if (choice == 0) return; // ESC Pressed

    if (LC.first == NULL) {
        printf("\n\t [!] Data mobil kosong.\n");
        pressAnyKey(); return;
    }

    adrTmpCar headTmp = NULL;
    adrCar P = LC.first;
    while (P != NULL) {
        adrTmpCar tNode = (adrTmpCar)malloc(sizeof(TmpCar));
        strcpy(tNode->plat, P->plat_nomor);
        strcpy(tNode->merk, P->merk);
        strcpy(tNode->warna, P->warna);
        strcpy(tNode->status, P->status);
        tNode->next = headTmp;
        headTmp = tNode;
        P = P->next;
    }

    if (headTmp != NULL) {
        int swapped;
        adrTmpCar ptr1;
        adrTmpCar lptr = NULL;
        do {
            swapped = 0;
            ptr1 = headTmp;
            while (ptr1->next != lptr) {
                int compareResult = 0;
                if (choice == 1) compareResult = strcmp(ptr1->plat, ptr1->next->plat);
                else compareResult = strcmp(ptr1->merk, ptr1->next->merk);

                if (compareResult > 0) {
                    swapCarNodeData(ptr1, ptr1->next);
                    swapped = 1;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;
        } while (swapped);
    }

    system("cls");
    setColor(COLOR_HEADER);
    printf("\n\t DAFTAR SELURUH MOBIL (Sorted by %s)\n", (choice==1) ? "Plat" : "Merk");
    setColor(COLOR_TABLE);
    //Added column for Borrower
    printf("\n\t+--------------+----------------------------------+----------------+------------+--------------+");
    printf("\n\t| PLAT NOMOR   | MERK MOBIL                       | WARNA          | STATUS     | PEMINJAM     |");
    printf("\n\t+--------------+----------------------------------+----------------+------------+--------------+");
    setColor(COLOR_NORMAL);
    adrTmpCar t = headTmp;
    while (t != NULL) {
        printf("\n\t| %-12s | %-32s | %-14s | ", t->plat, t->merk, t->warna);
        
        if(strcmp(t->status, "Tersedia") == 0) setColor(COLOR_SUCCESS);
        else setColor(COLOR_WARN);
        printf("%-10s", t->status);
        setColor(COLOR_NORMAL);
        printf(" |");

        //Logic to find borrower info
        char borrowerInfo[13] = "-";
        if (strcmp(t->status, "Dipinjam") == 0) {
            adrStaff s = LS.first;
            int found = 0;
            while (s != NULL && !found) {
                if (s->loan_aktif != NULL) {
                    // Check if current car matches this staff's loan
                    if (strcmpi(s->loan_aktif->mobil_dipinjam->plat_nomor, t->plat) == 0) {
                         strncpy(borrowerInfo, s->nama, 12);
                         borrowerInfo[12] = '\0'; // Ensure termination
                         found = 1;
                    }
                }
                s = s->next;
            }
        }
        printf(" %-12s |", borrowerInfo);

        t = t->next;
    }
    setColor(COLOR_TABLE);
    printf("\n\t+--------------+----------------------------------+----------------+------------+--------------+\n");
    setColor(COLOR_NORMAL);

    while (headTmp != NULL) {
        adrTmpCar del = headTmp;
        headTmp = headTmp->next;
        free(del);
    }
    pressAnyKey();
}

void swapStaffNodeData(adrTmpStaff A, adrTmpStaff B) {
    TmpStaff temp;
    strcpy(temp.NIP, A->NIP); 
    strcpy(temp.nama, A->nama);
    strcpy(temp.tgl_masuk, A->tgl_masuk);
    strcpy(temp.no_telp, A->no_telp);

    strcpy(A->NIP, B->NIP);
    strcpy(A->nama, B->nama);
    strcpy(A->tgl_masuk, B->tgl_masuk);
    strcpy(A->no_telp, B->no_telp);

    strcpy(B->NIP, temp.NIP);
    strcpy(B->nama, temp.nama);
    strcpy(B->tgl_masuk, temp.tgl_masuk);
    strcpy(B->no_telp, temp.no_telp);
}

void tampilDataStaf() {
    char *sortOptions[] = {"NIP", "Nama Lengkap"};
    int choice = interactiveMenu("URUTKAN DATA STAF BERDASARKAN", sortOptions, 2);
    
    if (choice == 0) return;

    if (LS.first == NULL) {
        printf("\n\t [!] Data staf kosong.\n");
        pressAnyKey(); return;
    }

    adrTmpStaff headTmp = NULL;
    adrStaff P = LS.first;
    while (P != NULL) {
        adrTmpStaff tNode = (adrTmpStaff)malloc(sizeof(TmpStaff));
        strcpy(tNode->NIP, P->NIP); 
        strcpy(tNode->nama, P->nama);
        strcpy(tNode->tgl_masuk, P->tgl_masuk);
        strcpy(tNode->no_telp, P->no_telp);
        tNode->next = headTmp;
        headTmp = tNode;
        P = P->next;
    }

    if (headTmp != NULL) {
        int swapped;
        adrTmpStaff ptr1;
        adrTmpStaff lptr = NULL;
        do {
            swapped = 0;
            ptr1 = headTmp;
            while (ptr1->next != lptr) {
                int doSwap = 0;
                if (choice == 1) {
                    if (strcmp(ptr1->NIP, ptr1->next->NIP) > 0) doSwap = 1; 
                } else {
                    if (strcmp(ptr1->nama, ptr1->next->nama) > 0) doSwap = 1;
                }

                if (doSwap) {
                    swapStaffNodeData(ptr1, ptr1->next);
                    swapped = 1;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;
        } while (swapped);
    }

    system("cls");
    setColor(COLOR_HEADER);
    printf("\n\t DAFTAR STAF AKTIF (Sorted by %s)\n", (choice==1)?"NIP":"Nama");
    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-------------+------------------+");
    printf("\n\t| NIP        | NAMA LENGKAP                     | TGL MASUK   | NO TELEPON       |");
    printf("\n\t+------------+----------------------------------+-------------+------------------+");
    setColor(COLOR_NORMAL);
    adrTmpStaff t = headTmp;
    while (t != NULL) {
        printf("\n\t| %-10s | %-32s | %-11s | %-16s |", t->NIP, t->nama, t->tgl_masuk, t->no_telp);
        t = t->next;
    }
    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-------------+------------------+\n");
    setColor(COLOR_NORMAL);

    while (headTmp != NULL) {
        adrTmpStaff del = headTmp;
        headTmp = headTmp->next;
        free(del);
    }
    pressAnyKey();
}

void swapReportNode(adrReportLoan A, adrReportLoan B) {
    ReportLoan temp;
    strcpy(temp.NIP, A->NIP); 
    strcpy(temp.nama, A->nama);
    strcpy(temp.col1, A->col1);
    strcpy(temp.col2, A->col2);

    strcpy(A->NIP, B->NIP);
    strcpy(A->nama, B->nama);
    strcpy(A->col1, B->col1);
    strcpy(A->col2, B->col2);

    strcpy(B->NIP, temp.NIP);
    strcpy(B->nama, temp.nama);
    strcpy(B->col1, temp.col1);
    strcpy(B->col2, temp.col2);
}

void laporanPeminjamanMobil() {
    printHeader("LAPORAN RIWAYAT MOBIL");
    string plat;
    printf("\n\t [?] Masukkan Plat Nomor Mobil: "); fflush(stdin);gets(plat);
    adrCar targetCar = findCar(plat);

    if (targetCar == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Mobil %s tidak ditemukan.\n", plat);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    printf("\n\t >> Menampilkan riwayat peminjaman untuk: %s (%s)\n", targetCar->plat_nomor, targetCar->merk);

    adrReportLoan headRep = NULL;
    
    // 1. Scan Active List
    adrStaff S = LS.first;
    while (S != NULL) {
        adrLoan L = S->riwayat_loan;
        while (L != NULL) {
            if (strcmp(L->mobil_dipinjam->plat_nomor, plat) == 0) {
                adrReportLoan node = (adrReportLoan)malloc(sizeof(ReportLoan));
                strcpy(node->NIP, S->NIP); 
                strcpy(node->nama, S->nama);
                strcpy(node->col1, L->tanggal_pinjam);
                strcpy(node->col2, L->tanggal_kembali);
                node->next = headRep;
                headRep = node;
            }
            L = L->next;
        }
        S = S->next;
    }

    // 2. Scan History List (Ex-Staff)
    S = ListHistory.first;
    while (S != NULL) {
        adrLoan L = S->riwayat_loan;
        while (L != NULL) {
            if (strcmp(L->mobil_dipinjam->plat_nomor, plat) == 0) {
                adrReportLoan node = (adrReportLoan)malloc(sizeof(ReportLoan));
                strcpy(node->NIP, S->NIP); 
                strcpy(node->nama, S->nama);
                strcpy(node->col1, L->tanggal_pinjam);
                strcpy(node->col2, L->tanggal_kembali);
                node->next = headRep;
                headRep = node;
            }
            L = L->next;
        }
        S = S->next;
    }

    if (headRep == NULL) {
        setColor(COLOR_WARN);
        printf("\n\t [i] INFO: Belum ada riwayat peminjaman untuk mobil ini.\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    int swapped;
    adrReportLoan ptr1;
    adrReportLoan lptr = NULL;
    do {
        swapped = 0;
        ptr1 = headRep;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->NIP, ptr1->next->NIP) > 0) { 
                swapReportNode(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-------------+-------------+");
    printf("\n\t| NIP        | PEMINJAM                         | TGL PINJAM  | TGL KEMBALI |");
    printf("\n\t+------------+----------------------------------+-------------+-------------+");
    setColor(COLOR_NORMAL);
    adrReportLoan t = headRep;
    while (t != NULL) {
        printf("\n\t| %-10s | %-32s | %-11s | %-11s |", t->NIP, t->nama, t->col1, t->col2);
        t = t->next;
    }
    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-------------+-------------+\n");
    setColor(COLOR_NORMAL);

    while (headRep != NULL) {
        adrReportLoan del = headRep;
        headRep = headRep->next;
        free(del);
    }
    pressAnyKey();
}

void laporanMobilStaf() {
    printHeader("LAPORAN RIWAYAT STAF");
    string NIP_input; 
    printf("\n\t [?] Masukkan NIP Staf: "); fflush(stdin); gets(NIP_input);
    
    //find in Active List first
    adrStaff targetStaff = findStaff(NIP_input);
    
    //if not found, look at list history
    if (targetStaff == NULL) {
        targetStaff = findHistoryStaff(NIP_input);
    }

    if (targetStaff == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: NIP %s tidak ditemukan.\n", NIP_input);
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    printf("\n\t >> Menampilkan riwayat staf: %s (%s)\n", targetStaff->NIP, targetStaff->nama);

    adrReportLoan headRep = NULL;
    adrLoan L = targetStaff->riwayat_loan;
    if (L == NULL) {
        setColor(COLOR_WARN);
        printf("\n\t [i] INFO: Staf ini belum pernah meminjam mobil.\n");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    while (L != NULL) {
        adrReportLoan node = (adrReportLoan)malloc(sizeof(ReportLoan));
        
        strcpy(node->nama, L->mobil_dipinjam->plat_nomor);
        strcpy(node->col1, L->mobil_dipinjam->merk);
        
        strcpy(node->col2, L->tanggal_pinjam);
        strcat(node->col2, " s/d ");
        strcat(node->col2, L->tanggal_kembali);
        
        node->next = headRep;
        headRep = node;
        
        L = L->next;
    }

    int swapped;
    adrReportLoan ptr1;
    adrReportLoan lptr = NULL;
    do {
        swapped = 0;
        ptr1 = headRep;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->nama, ptr1->next->nama) > 0) {
                swapReportNode(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    setColor(COLOR_TABLE);
    printf("\n\t+------------+-----------------------------------+-----------------------------+");
    printf("\n\t| PLAT NOMOR | MERK MOBIL                        | PERIODE PEMINJAMAN          |");
    printf("\n\t+------------+-----------------------------------+-----------------------------+");
    setColor(COLOR_NORMAL);
    adrReportLoan t = headRep;
    while (t != NULL) {
        printf("\n\t| %-10s | %-33s | %-27s |", t->nama, t->col1, t->col2);
        t = t->next;
    }
    setColor(COLOR_TABLE);
    printf("\n\t+------------+-----------------------------------+-----------------------------+\n");
    setColor(COLOR_NORMAL);

    while (headRep != NULL) {
        adrReportLoan del = headRep;
        headRep = headRep->next;
        free(del);
    }
    pressAnyKey();
}

void swapRankNode(adrRank A, adrRank B) {
    RankNode temp;
    strcpy(temp.NIP, A->NIP); 
    strcpy(temp.nama, A->nama);
    temp.jumlah = A->jumlah;

    strcpy(A->NIP, B->NIP);
    strcpy(A->nama, B->nama);
    A->jumlah = B->jumlah;

    strcpy(B->NIP, temp.NIP);
    strcpy(B->nama, temp.nama);
    B->jumlah = temp.jumlah;
}

void laporanJumlahPeminjaman() {
    printHeader("RANKING PEMINJAMAN (STAF AKTIF)");
    if (LS.first == NULL) {
        printf("\n\t [!] Daftar staf kosong.\n");
        pressAnyKey(); return;
    }
    
    adrRank headRank = NULL;
    adrStaff S = LS.first;
    while (S != NULL) {
        int loanCount = 0;
        adrLoan L = S->riwayat_loan;
        while (L != NULL) {
            loanCount++;
            L = L->next;
        }

        adrRank node = (adrRank)malloc(sizeof(RankNode));
        strcpy(node->NIP, S->NIP); 
        strcpy(node->nama, S->nama);
        node->jumlah = loanCount;
        node->next = headRank;
        headRank = node;

        S = S->next;
    }

    int swapped;
    adrRank ptr1;
    adrRank lptr = NULL;
    do {
        swapped = 0;
        ptr1 = headRank;
        while (ptr1->next != lptr) {
            if (ptr1->jumlah < ptr1->next->jumlah) {
                swapRankNode(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-----------------+");
    printf("\n\t| NIP        | NAMA STAF                        | TOTAL PINJAM    |");
    printf("\n\t+------------+----------------------------------+-----------------+");
    setColor(COLOR_NORMAL);
    adrRank t = headRank;
    while (t != NULL) {
        printf("\n\t| %-10s | %-32s | %-15d |", t->NIP, t->nama, t->jumlah);
        t = t->next;
    }
    setColor(COLOR_TABLE);
    printf("\n\t+------------+----------------------------------+-----------------+\n");
    setColor(COLOR_NORMAL);

    while (headRank != NULL) {
        adrRank del = headRank;
        headRank = headRank->next;
        free(del);
    }
    pressAnyKey();
}

// ============================================================================
// FILE I/O (SIMPAN & BACA)
// ============================================================================

void simpanData() {
    printHeader("PENYIMPANAN DATA");
    printf("\n\t Sedang menyimpan data ke file lokal...");
    FILE *file_car = fopen("datamobil.dat", "wb");
    FILE *file_staff = fopen("datastaf.dat", "wb");
    FILE *file_history = fopen("datahistory.dat", "wb"); // File baru untuk history
    FILE *file_loan = fopen("dataloan.dat", "wb");

    if (file_car == NULL || file_staff == NULL || file_loan == NULL || file_history == NULL) {
        setColor(COLOR_ERROR);
        printf("\n\t [X] ERROR: Gagal membuka file!");
        setColor(COLOR_NORMAL);
        if (file_car) fclose(file_car);
        if (file_staff) fclose(file_staff);
        if (file_history) fclose(file_history);
        if (file_loan) fclose(file_loan);
        pressAnyKey(); return;
    }

    adrCar C = LC.first;
    int countCar = 0;
    while (C != NULL) {
        fwrite(C->plat_nomor, sizeof(C->plat_nomor), 1, file_car);
        fwrite(C->merk, sizeof(C->merk), 1, file_car);
        fwrite(C->warna, sizeof(C->warna), 1, file_car);
        fwrite(C->status, sizeof(C->status), 1, file_car);
        C = C->next;
        countCar++;
    }
    fclose(file_car);

    // Helper for saving list staf
    int countStaff = 0;
    
    // 1. Saving Active Staff
    adrStaff S = LS.first;
    while (S != NULL) {
        fwrite(S->NIP, sizeof(S->NIP), 1, file_staff);  
        fwrite(S->nama, sizeof(S->nama), 1, file_staff);  
        fwrite(S->tgl_masuk, sizeof(S->tgl_masuk), 1, file_staff);  
        fwrite(S->no_telp, sizeof(S->no_telp), 1, file_staff);  

        // Saving loan
        adrLoan L = S->riwayat_loan;
        int loan_count = 0;
        while (L != NULL) {
            char marker_start[] = "LOAN_START"; // Size 11 chars
            fwrite(marker_start, sizeof(marker_start), 1, file_loan);
            fwrite(S->NIP, sizeof(S->NIP), 1, file_loan); 

            fwrite(L->tanggal_pinjam, sizeof(L->tanggal_pinjam), 1, file_loan);
            fwrite(&(L->rencana_durasi), sizeof(L->rencana_durasi), 1, file_loan); 
            fwrite(L->tujuan, sizeof(L->tujuan), 1, file_loan);
            fwrite(L->tanggal_kembali, sizeof(L->tanggal_kembali), 1, file_loan);
            fwrite(L->mobil_dipinjam->plat_nomor, sizeof(L->mobil_dipinjam->plat_nomor), 1, file_loan); 
            
            L = L->next;
            loan_count++;
        }
        if(loan_count > 0) {
            // Forced 11 bytes to match LOAN_START size.
            char marker_end[11] = "LOAN_END"; 
            fwrite(marker_end, 11, 1, file_loan);
        }

        S = S->next;
        countStaff++;
    }
    fclose(file_staff);

    // 2. Saving History Staff (file history)
    int countHistory = 0;
    S = ListHistory.first;
    while (S != NULL) {
        fwrite(S->NIP, sizeof(S->NIP), 1, file_history);  
        fwrite(S->nama, sizeof(S->nama), 1, file_history);  
        fwrite(S->tgl_masuk, sizeof(S->tgl_masuk), 1, file_history);  
        fwrite(S->no_telp, sizeof(S->no_telp), 1, file_history);  

        //Saving their history
        adrLoan L = S->riwayat_loan;
        int loan_count = 0;
        while (L != NULL) {
            char marker_start[] = "LOAN_START";
            fwrite(marker_start, sizeof(marker_start), 1, file_loan);
            fwrite(S->NIP, sizeof(S->NIP), 1, file_loan); // NIP will be looked at the history file

            fwrite(L->tanggal_pinjam, sizeof(L->tanggal_pinjam), 1, file_loan);
            fwrite(&(L->rencana_durasi), sizeof(L->rencana_durasi), 1, file_loan); 
            fwrite(L->tujuan, sizeof(L->tujuan), 1, file_loan);
            fwrite(L->tanggal_kembali, sizeof(L->tanggal_kembali), 1, file_loan);
            fwrite(L->mobil_dipinjam->plat_nomor, sizeof(L->mobil_dipinjam->plat_nomor), 1, file_loan); 
            
            L = L->next;
            loan_count++;
        }
        if(loan_count > 0) {
            // [BUG FIX]
            char marker_end[11] = "LOAN_END";
            fwrite(marker_end, 11, 1, file_loan);
        }

        S = S->next;
        countHistory++;
    }
    fclose(file_history);
    fclose(file_loan);

    setColor(COLOR_SUCCESS);
    printf("\n\t [V] SUKSES: Data Tersimpan.");
    setColor(COLOR_NORMAL);
    printf("\n\t     - %d Mobil", countCar);
    printf("\n\t     - %d Staf Aktif", countStaff);
    printf("\n\t     - %d Staf Arsip", countHistory);
    pressAnyKey();
}

void bacaData() {
    printHeader("MEMBACA DATA");
    createEmptyListStaff(&LS);
    createEmptyListStaff(&ListHistory);
    createEmptyListCar(&LC);

    printf("\n\t Memuat data dari file lokal...");
    FILE *file_car = fopen("datamobil.dat", "rb");
    FILE *file_staff = fopen("datastaf.dat", "rb");
    FILE *file_history = fopen("datahistory.dat", "rb");
    FILE *file_loan = fopen("dataloan.dat", "rb");

    if (file_car == NULL && file_staff == NULL && file_loan == NULL) {
        setColor(COLOR_WARN);
        printf("\n\t [i] INFO: File data tidak ditemukan (Program Baru).");
        setColor(COLOR_NORMAL);
        pressAnyKey(); return;
    }

    if (file_car != NULL) {
        string plat, merk, warna, status;
        while (fread(plat, sizeof(string), 1, file_car) == 1) {
            fread(merk, sizeof(string), 1, file_car);
            fread(warna, sizeof(string), 1, file_car);
            fread(status, sizeof(string), 1, file_car);
            
            adrCar newCar = alokasiCar(plat, merk, warna);
            strcpy(newCar->status, status); 
            insertFirstCar(newCar);
        }
        fclose(file_car);
    }
    
    //Reading active Staff
    if (file_staff != NULL) {
        string NIP_read; 
        string no_telp_read;
        string nama, tgl_masuk; 
        while (fread(NIP_read, sizeof(string), 1, file_staff) == 1) { 
             fread(nama, sizeof(nama), 1, file_staff);
             fread(tgl_masuk, sizeof(tgl_masuk), 1, file_staff);
             fread(no_telp_read, sizeof(string), 1, file_staff);
             
            adrStaff newStaff = alokasiStaff(NIP_read, nama, tgl_masuk, no_telp_read);
            insertFirstStaff(newStaff);
        }
        fclose(file_staff);
    }

    // Reading Staff History
    if (file_history != NULL) {
        string NIP_read; 
        string no_telp_read;
        string nama, tgl_masuk; 
        while (fread(NIP_read, sizeof(string), 1, file_history) == 1) { 
             fread(nama, sizeof(nama), 1, file_history);
             fread(tgl_masuk, sizeof(tgl_masuk), 1, file_history);
             fread(no_telp_read, sizeof(string), 1, file_history);
             
            adrStaff newStaff = alokasiStaff(NIP_read, nama, tgl_masuk, no_telp_read);
            insertFirstHistory(newStaff); // Saved to ListHistory
        }
        fclose(file_history);
    }

    // Reading Loan
    if (file_loan != NULL) {
        string NIP_read; 
        int durasi_read;
        string plat, tgl_pinjam, tujuan, tgl_kembali;
        char marker[11]; 
        while (fread(marker, 11, 1, file_loan) == 1) { 
            if (strcmp(marker, "LOAN_START") == 0) {
                if (fread(NIP_read, sizeof(string), 1, file_loan) != 1) continue; 
                
                //find in active first
                adrStaff staff = findStaff(NIP_read);
                if (staff == NULL) {
                    staff = findHistoryStaff(NIP_read);
                }
                
                if (fread(tgl_pinjam, sizeof(tgl_pinjam), 1, file_loan) != 1) continue;
                if (fread(&durasi_read, sizeof(int), 1, file_loan) != 1) continue;
                if (fread(tujuan, sizeof(tujuan), 1, file_loan) != 1) continue;
                if (fread(tgl_kembali, sizeof(tgl_kembali), 1, file_loan) != 1) continue;
                if (fread(plat, sizeof(plat), 1, file_loan) != 1) continue;
                
                if (staff == NULL) continue; 

                adrCar car = findCar(plat);
                if (car == NULL) continue;
                
                adrLoan newLoan = alokasiLoan(car, tgl_pinjam, durasi_read, tujuan);
                strcpy(newLoan->tanggal_kembali, tgl_kembali);
                
                newLoan->next = staff->riwayat_loan;
                staff->riwayat_loan = newLoan;
                
                //Restore loan status active robustly
                if (strcmp(tgl_kembali, "-") == 0) {
                    staff->loan_aktif = newLoan;
                    strcpy(car->status, "Dipinjam"); 
                }
            }
        }
        fclose(file_loan);
    }

    setColor(COLOR_SUCCESS);
    printf("\n\t [V] SUKSES: Data berhasil dimuat.");
    setColor(COLOR_NORMAL);
    pressAnyKey();
}

// ============================================================================
// MENUS & MAIN LOGIC
// ============================================================================

void cleanUpMemory() {
    // 1. Clean Active Staff
    adrStaff S = LS.first;
    while (S != NULL) {
        adrLoan L = S->riwayat_loan;
        while (L != NULL) {
            adrLoan temp = L;
            L = L->next;
            free(temp);
        }
        S->riwayat_loan = NULL;
        S->loan_aktif = NULL;
        S = S->next;
    }
    adrStaff currentStaff = LS.first;
    while (currentStaff != NULL) {
        adrStaff temp = currentStaff;
        currentStaff = currentStaff->next;
        free(temp);
    }
    LS.first = NULL;

    // 2. Clean History Staff
    S = ListHistory.first;
    while (S != NULL) {
        adrLoan L = S->riwayat_loan;
        while (L != NULL) {
            adrLoan temp = L;
            L = L->next;
            free(temp);
        }
        S->riwayat_loan = NULL;
        S = S->next;
    }
    currentStaff = ListHistory.first;
    while (currentStaff != NULL) {
        adrStaff temp = currentStaff;
        currentStaff = currentStaff->next;
        free(temp);
    }
    ListHistory.first = NULL;

    // 3. Clean Cars
    adrCar currentCar = LC.first;
    while (currentCar != NULL) {
        adrCar temp = currentCar;
        currentCar = currentCar->next;
        free(temp);
    }
    LC.first = NULL;
}

void menuStafCar(int type) {
    char *entity = (type == 1) ? "MOBIL" : "STAF";
    char title[100];
    sprintf(title, "MANAJEMEN DATA %s", entity);

    char *options[] = {
        "Tambah Data Baru",
        "Edit Data Existing",
        "Hapus Data",
        "Kembali ke Menu Utama"
    };

    while (1) {
        int choice = interactiveMenu(title, options, 4);
        
        if (choice == 4 || choice == 0) return;

        switch (choice) {
            case 1:
                (type == 1) ? entriMobil() : entriStaf();
                break;
            case 2:
                (type == 1) ? editMobil() : editStaf();
                break;
            case 3:
                (type == 1) ? hapusMobil() : hapusStaf();
                break;
        }
    }
}

void runInteractiveMenu() {
    char *mainOptions[] = {
        "[DATA] Manajemen Mobil",
        "[DATA] Manajemen Staf",
        "[TRX]  Peminjaman Mobil",
        "[TRX]  Pengembalian Mobil",
        "[VIEW] Data Mobil (Tabel)",
        "[VIEW] Data Staf (Tabel)",
        "[RPT]  Riwayat Mobil",
        "[RPT]  Riwayat Staf",
        "[RPT]  Top Peminjam",
        "[FILE] Simpan Data",
        "[FILE] Baca Data (Reset)",
        "KELUAR APLIKASI"
    };
    

    while(1) {
        int choice = interactiveMenu("SISTEM INFORMASI PEMINJAMAN MOBIL ATMAPROTECT", mainOptions, 12);

        switch (choice) {
            case 1: menuStafCar(1); break;
            case 2: menuStafCar(2); break;
            case 3: peminjamanMobil(); break;
            case 4: pengembalianMobil(); break;
            case 5: tampilDataMobil(); break;
            case 6: tampilDataStaf(); break;
            case 7: laporanPeminjamanMobil(); break;
            case 8: laporanMobilStaf(); break;
            case 9: laporanJumlahPeminjaman(); break;
            case 10: simpanData(); break;
            case 11: bacaData(); break;
            case 12: 
            case 0:
                cleanUpMemory();
                system("cls");
                printf("\n\t Terima kasih telah menggunakan aplikasi ini.\n");
                printf("\n\t Made By Kelompok 08.\n");
                return;
        }
    }
}
