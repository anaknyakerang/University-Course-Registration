#include "mahasiswa.h"
#include "bst.h"

// Katalog mata kuliah 
struct KatalogMK {
    const char *nama;
    const char *kode;
    const char *dosen;
    const char *ruang;
    const char *jadwal;
    int sks;
};

static const KatalogMK KATALOG[] = {
    /*00*/ {"Algoritma dan Pemrograman",       "IF1101", "Dr. Rina Kusumawati, M.T.",     "TULT 0601", "Senin 07:30-10:00",   4},
    /*01*/ {"Matematika Diskrit",              "IF1102", "Prof. Hendra Gunawan, Ph.D.",   "TULT 0702", "Senin 10:30-13:00",   3},
    /*02*/ {"Logika Informatika",              "IF1103", "Aulia Rahman, S.Kom., M.Kom.",  "TULT 0703", "Senin 13:30-16:00",   3},
    /*03*/ {"Struktur Data",                   "IF2101", "Dr. Bambang Wicaksono, M.T.",   "Lab Prog 1","Selasa 07:30-10:00",  4},
    /*04*/ {"Basis Data",                      "IF2102", "Ratna Dewanti, S.T., M.T.",     "Lab DB 2",  "Selasa 10:30-13:00",  3},
    /*05*/ {"Organisasi dan Arsitektur Komputer","IF2103","Ir. Surya Prasetyo, M.Sc.",    "TULT 0801", "Selasa 13:30-16:00",  3},
    /*06*/ {"Sistem Operasi",                  "IF2104", "Dimas Anggoro, S.Kom., M.T.",   "TULT 0802", "Rabu 07:30-10:00",    3},
    /*07*/ {"Pemrograman Berorientasi Objek",  "IF2105", "Fitri Handayani, S.T., M.Kom.", "Lab Prog 2","Rabu 10:30-13:00",    3},
    /*08*/ {"Rekayasa Perangkat Lunak",        "IF3101", "Dr. Yoga Pratama, M.T.",        "TULT 0903", "Rabu 13:30-16:00",    3},
    /*09*/ {"Jaringan Komputer",               "IF3102", "Eko Budi Santoso, S.T., M.T.",  "Lab Jarkom","Kamis 07:30-10:00",   3},
    /*10*/ {"Kecerdasan Buatan",               "IF3103", "Prof. Dewi Sartika, Ph.D.",     "TULT 0604", "Kamis 10:30-13:00",   3},
    /*11*/ {"Pemrograman Web",                 "IF3104", "Rizal Firmansyah, S.Kom., M.T.","Lab Web",   "Kamis 13:30-16:00",   3},
    /*12*/ {"Interaksi Manusia dan Komputer",  "IF3105", "Maya Puspitasari, S.Des., M.Sn.","TULT 0705","Jumat 07:30-09:30",   2},
    /*13*/ {"Pembelajaran Mesin",              "IF3106", "Dr. Arief Nugraha, M.Kom.",     "Lab AI",    "Jumat 10:00-12:30",   3},
    /*14*/ {"Keamanan Informasi",              "IF4101", "Taufik Hidayat, S.T., M.Sc.",   "Lab Cyber", "Jumat 13:30-16:00",   3},
    /*15*/ {"Pendidikan Pancasila",            "MK1101", "Drs. Slamet Riyadi, M.Pd.",     "GKU 1.01",  "Senin 16:30-18:30",   2},
    /*16*/ {"Bahasa Inggris",                  "MK1102", "Anita Kusuma, S.S., M.Hum.",    "GKU 1.05",  "Selasa 16:30-18:30",  2},
    /*17*/ {"Kalkulus",                        "MK1103", "Dr. Wahyu Hidayat, M.Si.",      "TULT 0501", "Rabu 16:30-19:00",    3},
    /*18*/ {"Statistika dan Probabilitas",     "MK2101", "Dra. Lilis Suryani, M.Stat.",   "TULT 0502", "Kamis 16:30-19:00",   3},
    /*19*/ {"Aljabar Linear",                  "MK2102", "Dr. Heru Setiawan, M.Si.",      "TULT 0503", "Jumat 16:30-19:00",   3}
};
static const int JML_KATALOG = sizeof(KATALOG) / sizeof(KATALOG[0]);

// ---------- Data mahasiswa + KRS ----------
struct DummyMhs {
    const char *nim;
    const char *nama;
    const char *jurusan;
    const char *kelas;
    int krs[10];   
};

static const DummyMhs DATA_MHS[] = {
    // Angkatan 2024 (semester awal, mata kuliah dasar)
    {"103012400001", "Aditya Pratama Nugroho",   "S1 Informatika",             "IF-48-01", {0, 1, 2, 15, 16, 17, -1}},          // 17 SKS
    {"103012400015", "Siti Nurhaliza",           "S1 Informatika",             "IF-48-02", {0, 1, 2, 15, 17, 19, -1}},          // 18 SKS
    {"103012400029", "Nabila Khairunnisa",       "S1 Sains Data",              "SD-48-01", {0, 1, 15, -1}},                     //  9 SKS (beban ringan)
    {"103012400050", "Raka Adi Saputra",         "S1 Teknologi Informasi",     "TI-48-03", {-1}},                               //  0 SKS (belum KRS)

    // Angkatan 2023 (semester menengah)
    {"103012300042", "Budi Santoso",             "S1 Informatika",             "IF-47-03", {3, 4, 5, 7, 18, 19, -1}},           // 19 SKS
    {"103012300063", "Laila Fitriani",           "S1 Rekayasa Perangkat Lunak","RPL-47-01",{3, 4, 5, 6, 7, 18, 19, 12, -1}},    // 24 SKS (tepat batas)
    {"103012300077", "Putri Ayu Lestari",        "S1 Informatika",             "IF-47-01", {3, 4, 5, 6, 7, 18, -1}},            // 19 SKS
    {"103012300091", "Andi Wijaya",              "S1 Sistem Informasi",        "SI-47-02", {3, 4, 5, -1}},                      // 10 SKS

    // Angkatan 2022 (semester lanjut)
    {"103012200105", "Rizky Maulana",            "S1 Informatika",             "IF-46-02", {8, 9, 10, 11, 12, 13, -1}},         // 17 SKS
    {"103012200118", "Dewi Anggraini",           "S1 Informatika",             "IF-46-04", {8, 9, 10, 11, 12, 13, 14, -1}},     // 20 SKS
    {"103012200140", "Citra Kirana Dewi",        "S1 Sains Data",              "SD-46-01", {8, 10, 11, 12, -1}},                // 11 SKS

    // Angkatan 2021
    {"103012100033", "Muhammad Fajar Ramadhan",  "S1 Informatika",             "IF-45-01", {8, 9, 10, 11, 12, 13, 14, 18, -1}}  // 23 SKS
};
static const int JML_MHS = sizeof(DATA_MHS) / sizeof(DATA_MHS[0]);

// ==========================================================
// Mengisi list mahasiswa beserta mata kuliahnya (MLL)
// ==========================================================
void isiDataDummyMahasiswa(ListMahasiswa &L){
// I.S.: List mahasiswa sudah dideklarasikan dan data dummy tersedia.
// F.S.: Seluruh data mahasiswa beserta mata kuliah sesuai KRS berhasil dimasukkan ke dalam list.
    for (int i = 0; i < JML_MHS; i++) {
        const DummyMhs &d = DATA_MHS[i];

        adrMhs P = alokasiMahasiswa(d.nim, d.nama, d.jurusan);
        insertLastMahasiswa(L, P);

        for (int j = 0; d.krs[j] != -1; j++) {
            const KatalogMK &k = KATALOG[d.krs[j]];
            adrMatkul Q = addElmMatakuliah(k.nama, k.kode, k.dosen,
                                           d.kelas, k.ruang, k.jadwal, k.sks);
            if (!addMatkul(P, Q)) {
                delete Q; 
            }
        }
    }
}

// ==========================================================
// Mengisi BST dengan seluruh katalog mata kuliah (key = kode_mk)
// Urutan insert sengaja diacak agar tree tidak miring
// ==========================================================
void isiDataDummyBST(adrBST &root){
// I.S.: BST root sudah dideklarasikan dan data katalog mata kuliah tersedia.
// F.S.: Seluruh data katalog mata kuliah berhasil dimasukkan ke dalam BST berdasarkan kode_mk.
    const int urutan[] = {9, 3, 15, 1, 6, 12, 18, 0, 2, 4, 7, 10, 13, 16, 19, 5, 8, 11, 14, 17};
    for (int i = 0; i < JML_KATALOG; i++) {
        const KatalogMK &k = KATALOG[urutan[i]];
        MataKuliah mk;
        mk.nama_mk        = k.nama;
        mk.kode_mk        = k.kode;
        mk.dosen_pengampu = k.dosen;
        mk.kelas          = "Reguler";
        mk.ruang          = k.ruang;
        mk.jadwal         = k.jadwal;
        mk.sks            = k.sks;
        root = insertBST(root, mk);
    }
}


