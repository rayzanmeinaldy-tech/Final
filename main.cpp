#include <iostream>
#include <string>

using namespace std;

// ==================== STRUKTUR DATA (MLL TIPE A) ====================
struct PaketServis {
    string id;
    string nama;
    string kategori;
    int estimasiHarga;
};

struct SukuCadang {
    string id;
    string nama;
    string kategori;
    int harga;
};

struct ElmSukuCadang {
    SukuCadang info;
    ElmSukuCadang* next;
};

struct ElmRelasi {
    int jumlahUnit;
    string keterangan;
    int biayaSubtotal;
    ElmSukuCadang* child;
    ElmRelasi* next;
};

struct ElmPaketServis {
    PaketServis info;
    ElmRelasi* firstRelasi;
    ElmPaketServis* next;
};

struct ListParent {
    ElmPaketServis* first;
};

struct ListChild {
    ElmSukuCadang* first;
};

// ==================== INISIALISASI ====================
void createListParent(ListParent &LP) {
    LP.first = nullptr;
}

void createListChild(ListChild &LC) {
    LC.first = nullptr;
}

// ==================== FIND (g, h, i) ====================
// g. Find element Parent
ElmPaketServis* findParent(ListParent LP, string id) {
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        if (P->info.id == id) return P;
        P = P->next;
    }
    return nullptr;
}

// h. Find element Child
ElmSukuCadang* findChild(ListChild LC, string id) {
    ElmSukuCadang* C = LC.first;
    while (C != nullptr) {
        if (C->info.id == id) return C;
        C = C->next;
    }
    return nullptr;
}

// i. Find element Relation
ElmRelasi* findRelasi(ElmPaketServis* P, string idChild) {
    if (P == nullptr) return nullptr;
    ElmRelasi* R = P->firstRelasi;
    while (R != nullptr) {
        if (R->child->info.id == idChild) return R;
        R = R->next;
    }
    return nullptr;
}

// ==================== INSERT (a, b, c) ====================
// a. Insert element Parent (Last)
bool insertParent(ListParent &LP, PaketServis x) {
    if (findParent(LP, x.id) != nullptr) {
        cout << "[GAGAL] ID Paket Servis '" << x.id << "' sudah ada!\n";
        return false;
    }
    ElmPaketServis* P = new ElmPaketServis;
    P->info = x;
    P->firstRelasi = nullptr;
    P->next = nullptr;

    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        ElmPaketServis* Q = LP.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = P;
    }
    cout << "[SUKSES] Paket Servis '" << x.id << "' berhasil ditambahkan.\n";
    return true;
}

// b. Insert element Child (Last)
bool insertChild(ListChild &LC, SukuCadang x) {
    if (findChild(LC, x.id) != nullptr) {
        cout << "[GAGAL] ID Suku Cadang '" << x.id << "' sudah ada!\n";
        return false;
    }
    ElmSukuCadang* C = new ElmSukuCadang;
    C->info = x;
    C->next = nullptr;

    if (LC.first == nullptr) {
        LC.first = C;
    } else {
        ElmSukuCadang* Q = LC.first;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = C;
    }
    cout << "[SUKSES] Suku Cadang '" << x.id << "' berhasil ditambahkan.\n";
    return true;
}

// c. Insert element Relation
bool insertRelasi(ListParent &LP, ListChild LC, string idParent, string idChild, int jumlahUnit, string keterangan) {
    ElmPaketServis* P = findParent(LP, idParent);
    ElmSukuCadang* C = findChild(LC, idChild);

    if (P == nullptr) {
        cout << "[GAGAL] Paket Servis '" << idParent << "' tidak ditemukan.\n";
        return false;
    }
    if (C == nullptr) {
        cout << "[GAGAL] Suku Cadang '" << idChild << "' tidak ditemukan.\n";
        return false;
    }
    if (findRelasi(P, idChild) != nullptr) {
        cout << "[GAGAL] Relasi " << idParent << " - " << idChild << " sudah ada.\n";
        return false;
    }

    ElmRelasi* R = new ElmRelasi;
    R->jumlahUnit = jumlahUnit;
    R->keterangan = keterangan;
    R->biayaSubtotal = jumlahUnit * C->info.harga;
    R->child = C;
    R->next = nullptr;

    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        ElmRelasi* Q = P->firstRelasi;
        while (Q->next != nullptr) Q = Q->next;
        Q->next = R;
    }
    cout << "[SUKSES] Relasi " << idParent << " -> " << idChild
         << " (" << jumlahUnit << " unit | " << keterangan
         << " | Subtotal: Rp" << R->biayaSubtotal << ") ditambahkan.\n";
    return true;
}

// ==================== DELETE (d, e, f) ====================
// f. Delete element Relation
bool deleteRelasi(ListParent &LP, string idParent, string idChild) {
    ElmPaketServis* P = findParent(LP, idParent);
    if (P == nullptr) {
        cout << "[GAGAL] Paket Servis '" << idParent << "' tidak ditemukan.\n";
        return false;
    }
    ElmRelasi* R = P->firstRelasi;
    ElmRelasi* prev = nullptr;

    while (R != nullptr && R->child->info.id != idChild) {
        prev = R;
        R = R->next;
    }
    if (R == nullptr) {
        cout << "[GAGAL] Relasi " << idParent << " - " << idChild << " tidak ditemukan.\n";
        return false;
    }

    if (prev == nullptr) {
        P->firstRelasi = R->next;
    } else {
        prev->next = R->next;
    }
    delete R;
    cout << "[SUKSES] Relasi " << idParent << " - " << idChild << " berhasil dihapus.\n";
    return true;
}

// d. Delete element Parent (beserta seluruh sub-list relasinya)
bool deleteParent(ListParent &LP, string idParent) {
    ElmPaketServis* P = LP.first;
    ElmPaketServis* prev = nullptr;

    while (P != nullptr && P->info.id != idParent) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        cout << "[GAGAL] Paket Servis '" << idParent << "' tidak ditemukan.\n";
        return false;
    }

    ElmRelasi* R = P->firstRelasi;
    while (R != nullptr) {
        ElmRelasi* temp = R;
        R = R->next;
        delete temp;
    }

    if (prev == nullptr) {
        LP.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    cout << "[SUKSES] Paket Servis '" << idParent << "' beserta relasinya berhasil dihapus.\n";
    return true;
}

// e. Delete element Child (hapus juga semua relasi yang menunjuk ke Child ini)
bool deleteChild(ListParent &LP, ListChild &LC, string idChild) {
    ElmSukuCadang* C = LC.first;
    ElmSukuCadang* prevC = nullptr;

    while (C != nullptr && C->info.id != idChild) {
        prevC = C;
        C = C->next;
    }
    if (C == nullptr) {
        cout << "[GAGAL] Suku Cadang '" << idChild << "' tidak ditemukan.\n";
        return false;
    }

    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        ElmRelasi* R = P->firstRelasi;
        ElmRelasi* prevR = nullptr;
        while (R != nullptr) {
            if (R->child == C) {
                ElmRelasi* hapus = R;
                if (prevR == nullptr) {
                    P->firstRelasi = R->next;
                    R = P->firstRelasi;
                } else {
                    prevR->next = R->next;
                    R = prevR->next;
                }
                delete hapus;
            } else {
                prevR = R;
                R = R->next;
            }
        }
        P = P->next;
    }

    if (prevC == nullptr) {
        LC.first = C->next;
    } else {
        prevC->next = C->next;
    }
    delete C;
    cout << "[SUKSES] Suku Cadang '" << idChild << "' beserta seluruh relasinya berhasil dihapus.\n";
    return true;
}

// ==================== SHOW (j, k, l, m, n, o) ====================
// j. Show all data di List Parent
void showAllParent(ListParent LP) {
    cout << "\n=== DAFTAR PAKET SERVIS (PARENT) ===\n";
    if (LP.first == nullptr) {
        cout << "(Kosong)\n";
        return;
    }
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        cout << P->info.id << " | " << P->info.nama
             << " | Kategori: " << P->info.kategori
             << " | Estimasi Jasa: Rp" << P->info.estimasiHarga << "\n";
        P = P->next;
    }
}

// k. Show all data di List Child
void showAllChild(ListChild LC) {
    cout << "\n=== DAFTAR SUKU CADANG (CHILD) ===\n";
    if (LC.first == nullptr) {
        cout << "(Kosong)\n";
        return;
    }
    ElmSukuCadang* C = LC.first;
    while (C != nullptr) {
        cout << C->info.id << " | " << C->info.nama
             << " | Kategori: " << C->info.kategori
             << " | Harga: Rp" << C->info.harga << "\n";
        C = C->next;
    }
}

// l. Show data child dari parent tertentu
void showChildOfParent(ListParent LP, string idParent) {
    ElmPaketServis* P = findParent(LP, idParent);
    if (P == nullptr) {
        cout << "Paket Servis '" << idParent << "' tidak ditemukan.\n";
        return;
    }
    cout << "\nSuku Cadang pada Paket " << P->info.id << " (" << P->info.nama << "):\n";
    if (P->firstRelasi == nullptr) {
        cout << "  -> Belum memiliki kebutuhan suku cadang.\n";
        return;
    }
    ElmRelasi* R = P->firstRelasi;
    while (R != nullptr) {
        cout << "  - " << R->child->info.id << " | " << R->child->info.nama
             << " | " << R->jumlahUnit << " unit"
             << " | " << R->keterangan
             << " | Subtotal: Rp" << R->biayaSubtotal << "\n";
        R = R->next;
    }
}

// m. Show setiap data parent beserta data child yang berelasi dengannya
void showAllParentWithChild(ListParent LP) {
    cout << "\n=== GABUNGAN PAKET SERVIS & SUKU CADANG ===\n";
    if (LP.first == nullptr) {
        cout << "(Data Paket Servis kosong)\n";
        return;
    }
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        cout << "[" << P->info.id << "] " << P->info.nama << " (Jasa: Rp" << P->info.estimasiHarga << "):\n";
        if (P->firstRelasi == nullptr) {
            cout << "   -> Belum memiliki kebutuhan suku cadang.\n";
        } else {
            ElmRelasi* R = P->firstRelasi;
            while (R != nullptr) {
                cout << "   - " << R->child->info.id << " " << R->child->info.nama
                     << " (" << R->jumlahUnit << " unit | " << R->keterangan
                     << " | Subtotal: Rp" << R->biayaSubtotal << ")\n";
                R = R->next;
            }
        }
        P = P->next;
    }
}

// n. Show data child beserta data parent yang masing-masing child miliki
void showAllChildWithParent(ListParent LP, ListChild LC) {
    cout << "\n=== GABUNGAN SUKU CADANG & PAKET SERVIS ===\n";
    if (LC.first == nullptr) {
        cout << "(Data Suku Cadang kosong)\n";
        return;
    }
    ElmSukuCadang* C = LC.first;
    while (C != nullptr) {
        cout << "[" << C->info.id << "] " << C->info.nama << " (Harga: Rp" << C->info.harga << "):\n";
        bool ada = false;
        ElmPaketServis* P = LP.first;
        while (P != nullptr) {
            ElmRelasi* R = findRelasi(P, C->info.id);
            if (R != nullptr) {
                cout << "   - Dipakai di " << P->info.id << " (" << P->info.nama
                     << ") | " << R->jumlahUnit << " unit | " << R->keterangan
                     << " | Subtotal: Rp" << R->biayaSubtotal << "\n";
                ada = true;
            }
            P = P->next;
        }
        if (!ada) {
            cout << "   -> Belum dipakai di paket servis mana pun.\n";
        }
        C = C->next;
    }
}

// o. Show data parent yang berelasi dengan child tertentu
void showParentOfChild(ListParent LP, ListChild LC, string idChild) {
    ElmSukuCadang* C = findChild(LC, idChild);
    if (C == nullptr) {
        cout << "Suku Cadang '" << idChild << "' tidak ditemukan.\n";
        return;
    }
    cout << "\nPaket Servis yang memakai " << C->info.id << " (" << C->info.nama << "):\n";
    bool ada = false;
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        ElmRelasi* R = findRelasi(P, idChild);
        if (R != nullptr) {
            cout << "  - " << P->info.id << " | " << P->info.nama
                 << " | " << R->jumlahUnit << " unit | " << R->keterangan
                 << " | Subtotal: Rp" << R->biayaSubtotal << "\n";
            ada = true;
        }
        P = P->next;
    }
    if (!ada) {
        cout << "  -> Belum dipakai di paket servis mana pun.\n";
    }
}

// ==================== COUNT (p, q, r) ====================
// p. Count relation dari setiap element parent
void countRelasiEveryParent(ListParent LP) {
    cout << "\n=== JUMLAH JENIS SUKU CADANG PER PAKET SERVIS ===\n";
    if (LP.first == nullptr) {
        cout << "(Kosong)\n";
        return;
    }
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        int total = 0;
        ElmRelasi* R = P->firstRelasi;
        while (R != nullptr) {
            total++;
            R = R->next;
        }
        cout << P->info.id << " (" << P->info.nama << "): " << total << " jenis suku cadang\n";
        P = P->next;
    }
}

// q. Count relation yang dimiliki oleh child tertentu
int countRelasiOfChild(ListParent LP, ListChild LC, string idChild) {
    if (findChild(LC, idChild) == nullptr) {
        return -1;
    }
    int total = 0;
    ElmPaketServis* P = LP.first;
    while (P != nullptr) {
        if (findRelasi(P, idChild) != nullptr) total++;
        P = P->next;
    }
    return total;
}

// r. Count element child yang tidak memiliki relasi
int countChildWithoutRelasi(ListParent LP, ListChild LC) {
    int total = 0;
    ElmSukuCadang* C = LC.first;
    while (C != nullptr) {
        if (countRelasiOfChild(LP, LC, C->info.id) == 0) total++;
        C = C->next;
    }
    return total;
}

// ==================== EDIT RELASI (s) ====================
// s. Edit relasi / mengganti child dari parent tertentu
bool editRelasiGantiChild(ListParent &LP, ListChild LC, string idParent, string idChildLama, string idChildBaru, int jumlahBaru, string ketBaru, bool ubahDetail) {
    ElmPaketServis* P = findParent(LP, idParent);
    if (P == nullptr) {
        cout << "[GAGAL] Paket Servis '" << idParent << "' tidak ditemukan.\n";
        return false;
    }
    ElmRelasi* R = findRelasi(P, idChildLama);
    if (R == nullptr) {
        cout << "[GAGAL] Relasi " << idParent << " - " << idChildLama << " tidak ditemukan.\n";
        return false;
    }
    ElmSukuCadang* CBaru = findChild(LC, idChildBaru);
    if (CBaru == nullptr) {
        cout << "[GAGAL] Suku Cadang baru '" << idChildBaru << "' tidak ditemukan.\n";
        return false;
    }
    if (idChildBaru != idChildLama && findRelasi(P, idChildBaru) != nullptr) {
        cout << "[GAGAL] Relasi " << idParent << " - " << idChildBaru << " sudah ada.\n";
        return false;
    }

    R->child = CBaru;
    if (ubahDetail) {
        R->jumlahUnit = jumlahBaru;
        R->keterangan = ketBaru;
    }
    R->biayaSubtotal = R->jumlahUnit * CBaru->info.harga;

    cout << "[SUKSES] Relasi pada " << idParent << " berhasil diubah dari "
         << idChildLama << " ke " << idChildBaru
         << " (" << R->jumlahUnit << " unit | " << R->keterangan
         << " | Subtotal: Rp" << R->biayaSubtotal << ").\n";
    return true;
}

// ==================== DATA CONTOH (MENU 99) ====================
void loadDataContoh(ListParent &LP, ListChild &LC) {
    while (LP.first != nullptr) deleteParent(LP, LP.first->info.id);
    while (LC.first != nullptr) deleteChild(LP, LC, LC.first->info.id);

    insertParent(LP, {"PS01", "Servis Ringan Matic", "Matic", 85000});
    insertParent(LP, {"PS02", "Tune Up", "Reguler", 120000});
    insertParent(LP, {"PS03", "Servis Besar", "Reguler", 350000});
    insertParent(LP, {"PS04", "Cek Kelistrikan", "Semua", 60000});

    insertChild(LC, {"SC01", "Oli Mesin MPX2", "Pelumas", 55000});
    insertChild(LC, {"SC02", "Busi", "Pengapian", 25000});
    insertChild(LC, {"SC03", "Kampas Rem", "Pengereman", 45000});
    insertChild(LC, {"SC04", "Filter Udara", "Filter", 50000});

    insertRelasi(LP, LC, "PS01", "SC01", 1, "Wajib Diganti");
    insertRelasi(LP, LC, "PS01", "SC02", 1, "Cek Kondisi");
    insertRelasi(LP, LC, "PS02", "SC01", 1, "Wajib Diganti");
    insertRelasi(LP, LC, "PS02", "SC02", 1, "Wajib Diganti");
    insertRelasi(LP, LC, "PS03", "SC01", 2, "Wajib Diganti");
    insertRelasi(LP, LC, "PS03", "SC03", 1, "Opsional");

    cout << "\n[INFO] Data contoh berhasil dimuat!\n";
}

// ==================== MENU UTAMA ====================
int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    do {
        cout << "\n=============================================\n";
        cout << "  SISTEM PAKET SERVIS BENGKEL (MLL TIPE A)\n";
        cout << "=============================================\n";
        cout << " 1. Insert Paket Servis (a)\n";
        cout << " 2. Insert Suku Cadang (b)\n";
        cout << " 3. Insert Relasi (c)\n";
        cout << " 4. Delete Paket Servis (d)\n";
        cout << " 5. Delete Suku Cadang (e)\n";
        cout << " 6. Delete Relasi (f)\n";
        cout << " 7. Find Paket Servis (g)\n";
        cout << " 8. Find Suku Cadang (h)\n";
        cout << " 9. Find Relasi (i)\n";
        cout << "10. Show All Paket Servis (j)\n";
        cout << "11. Show All Suku Cadang (k)\n";
        cout << "12. Show Suku Cadang dari Paket Tertentu (l)\n";
        cout << "13. Show Gabungan Paket -> Suku Cadang (m)\n";
        cout << "14. Show Gabungan Suku Cadang -> Paket (n)\n";
        cout << "15. Show Paket dari Suku Cadang Tertentu (o)\n";
        cout << "16. Count Relasi Setiap Paket Servis (p)\n";
        cout << "17. Count Relasi Suku Cadang Tertentu (q)\n";
        cout << "18. Count Suku Cadang Tanpa Relasi (r)\n";
        cout << "19. Edit Relasi: Ganti Suku Cadang (s)\n";
        cout << "99. Load Data Contoh (Dummy Data)\n";
        cout << " 0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        string idP, idC, idCBaru, ket;
        int qty;

        switch (pilihan) {
            case 1: {
                PaketServis ps;
                cout << "ID Paket Servis  : "; getline(cin, ps.id);
                cout << "Nama Paket       : "; getline(cin, ps.nama);
                cout << "Kategori         : "; getline(cin, ps.kategori);
                cout << "Estimasi Harga   : "; cin >> ps.estimasiHarga;
                insertParent(LP, ps);
                break;
            }
            case 2: {
                SukuCadang sc;
                cout << "ID Suku Cadang   : "; getline(cin, sc.id);
                cout << "Nama Suku Cadang : "; getline(cin, sc.nama);
                cout << "Kategori         : "; getline(cin, sc.kategori);
                cout << "Harga            : "; cin >> sc.harga;
                insertChild(LC, sc);
                break;
            }
            case 3:
                cout << "ID Paket Servis  : "; getline(cin, idP);
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                cout << "Jumlah Unit      : "; cin >> qty;
                cin.ignore();
                cout << "Keterangan       : "; getline(cin, ket);
                insertRelasi(LP, LC, idP, idC, qty, ket);
                break;
            case 4:
                cout << "ID Paket Servis yang dihapus: "; getline(cin, idP);
                deleteParent(LP, idP);
                break;
            case 5:
                cout << "ID Suku Cadang yang dihapus : "; getline(cin, idC);
                deleteChild(LP, LC, idC);
                break;
            case 6:
                cout << "ID Paket Servis  : "; getline(cin, idP);
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                deleteRelasi(LP, idP, idC);
                break;
            case 7: {
                cout << "ID Paket Servis  : "; getline(cin, idP);
                ElmPaketServis* P = findParent(LP, idP);
                if (P != nullptr)
                    cout << "Ditemukan: " << P->info.id << " | " << P->info.nama
                         << " | " << P->info.kategori << " | Rp" << P->info.estimasiHarga << "\n";
                else
                    cout << "Paket Servis tidak ditemukan.\n";
                break;
            }
            case 8: {
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                ElmSukuCadang* C = findChild(LC, idC);
                if (C != nullptr)
                    cout << "Ditemukan: " << C->info.id << " | " << C->info.nama
                         << " | " << C->info.kategori << " | Rp" << C->info.harga << "\n";
                else
                    cout << "Suku Cadang tidak ditemukan.\n";
                break;
            }
            case 9: {
                cout << "ID Paket Servis  : "; getline(cin, idP);
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                ElmPaketServis* P = findParent(LP, idP);
                ElmRelasi* R = findRelasi(P, idC);
                if (R != nullptr)
                    cout << "Berelasi! " << R->jumlahUnit << " unit | "
                         << R->keterangan << " | Subtotal: Rp" << R->biayaSubtotal << "\n";
                else
                    cout << "Tidak berelasi / data tidak ditemukan.\n";
                break;
            }
            case 10: showAllParent(LP); break;
            case 11: showAllChild(LC); break;
            case 12:
                cout << "ID Paket Servis  : "; getline(cin, idP);
                showChildOfParent(LP, idP);
                break;
            case 13: showAllParentWithChild(LP); break;
            case 14: showAllChildWithParent(LP, LC); break;
            case 15:
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                showParentOfChild(LP, LC, idC);
                break;
            case 16: countRelasiEveryParent(LP); break;
            case 17: {
                cout << "ID Suku Cadang   : "; getline(cin, idC);
                int jml = countRelasiOfChild(LP, LC, idC);
                if (jml == -1) cout << "Suku Cadang tidak ditemukan.\n";
                else cout << "Suku Cadang '" << idC << "' dipakai pada " << jml << " paket servis.\n";
                break;
            }
            case 18:
                cout << "Jumlah Suku Cadang tanpa relasi: " << countChildWithoutRelasi(LP, LC) << "\n";
                break;
            case 19: {
                char ubah;
                cout << "ID Paket Servis           : "; getline(cin, idP);
                cout << "ID Suku Cadang Lama       : "; getline(cin, idC);
                cout << "ID Suku Cadang Baru       : "; getline(cin, idCBaru);
                cout << "Ubah jumlah & keterangan? (y/n): "; cin >> ubah;
                bool isUbah = (ubah == 'y' || ubah == 'Y');
                if (isUbah) {
                    cout << "Jumlah Unit Baru          : "; cin >> qty;
                    cin.ignore();
                    cout << "Keterangan Baru           : "; getline(cin, ket);
                }
                editRelasiGantiChild(LP, LC, idP, idC, idCBaru, qty, ket, isUbah);
                break;
            }
            case 99: loadDataContoh(LP, LC); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
