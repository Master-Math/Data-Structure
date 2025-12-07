#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>

#define COLOR_NORMAL    15  // Putih
#define COLOR_HEADER    11  // Cyan Terang
#define COLOR_SUCCESS   10  // Hijau Terang
#define COLOR_ERROR     12  // Merah Terang
#define COLOR_WARN      14  // Kuning
#define COLOR_SELECT    240 // Background Putih, Teks Hitam (Inverse)
#define COLOR_GRAY      8   // Abu-abu
#define COLOR_TABLE     3   // Cyan Gelap

// Key Codes Navigasi Keyboard
#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13
#define KEY_ESC   27

typedef char string[100];

typedef struct elmLoan *adrLoan;
typedef struct elmStaff *adrStaff;
typedef struct elmCar *adrCar;


typedef struct elmCar {
    string plat_nomor;
    string merk;
    string warna;
    string status;
    adrCar next;
} Car;

typedef struct elmLoan {
    string tanggal_pinjam;
    int rencana_durasi; 
    string tujuan;
    string tanggal_kembali;

    adrCar mobil_dipinjam; 

    adrLoan next;
} Loan;

typedef struct elmStaff {
    string NIP;            
    string nama;
    string tgl_masuk;
    string no_telp;            

    adrLoan loan_aktif;
    adrLoan riwayat_loan;

    adrStaff next;
} Staff;

typedef struct {
    adrStaff first;
} ListStaff;

typedef struct {
    adrCar first;
} ListCar;

typedef struct elmTmpCar *adrTmpCar;
typedef struct elmTmpCar {
    string plat;
    string merk;
    string warna;
    string status;
    adrTmpCar next;
} TmpCar;

typedef struct elmTmpStaff *adrTmpStaff;
typedef struct elmTmpStaff {
    string NIP;
    string nama;
    string tgl_masuk;
    string no_telp;
    adrTmpStaff next;
} TmpStaff;

typedef struct elmReportLoan *adrReportLoan;
typedef struct elmReportLoan {
    string NIP; 
    string nama;
    string col1;
    string col2;
    adrReportLoan next;
} ReportLoan;

typedef struct elmRank *adrRank;
typedef struct elmRank {
    string NIP;
    string nama;
    int jumlah;
    adrRank next;
} RankNode;

extern ListStaff LS;
extern ListCar LC;
extern string TANGGAL_HARI_INI;

void createEmptyListStaff(ListStaff *L);
void createEmptyListCar(ListCar *L);
adrStaff alokasiStaff(string NIP, string nama, string tgl_masuk, string no_telp);
adrCar alokasiCar(string plat, string merk, string warna);
adrLoan alokasiLoan(adrCar mobil, string tgl_pinjam, int durasi, string tujuan);

adrCar findCar(string plat_nomor);
adrStaff findStaff(string NIP);

void insertFirstCar(adrCar P);
void insertFirstStaff(adrStaff P);
void deleteAfterCar(adrCar Prec, adrCar *Pdel);
void deleteFirstCar(adrCar *Pdel);
void deleteAfterStaff(adrStaff Prec, adrStaff *Pdel);
void deleteFirstStaff(adrStaff *Pdel);

void entriMobil();
void editMobil();
void hapusMobil();
void entriStaf();
void editStaf();
void hapusStaf();
void peminjamanMobil();
void pengembalianMobil();

void tampilDataMobil();
void tampilDataStaf();
void laporanPeminjamanMobil();
void laporanMobilStaf();
void laporanJumlahPeminjaman();

void simpanData();
void bacaData();

void menuStafCar(int type);
void tampilkanMenu();
void cleanUpMemory();
void runInteractiveMenu();
