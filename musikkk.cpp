#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>

using namespace std;

struct NodePTB {
    string judul;
    string penyanyi;
    double durasi;
    int tahun;
    NodePTB* kiri;
    NodePTB* kanan;
};

struct NodeQueue {
    string judul;
    string penyanyi;
    double durasi;
    int tahun;
    NodeQueue* next;
};

struct NodeStack {
    string judul;
    string penyanyi;
    double durasi;
    int tahun;
    NodeStack* next;
};

NodeQueue* headQueue = nullptr;
NodeQueue* tailQueue = nullptr;
NodeStack* topStack = nullptr;

string huruf(string s) {
    for (size_t i = 0; i < s.length(); i++) { 
        s[i] = tolower(s[i]);
    }
    return s;
}

NodePTB* buatNodePTB(string j, string p, double d, int t) {
    NodePTB* baru = new NodePTB;
    baru->judul = j;
    baru->penyanyi = p;
    baru->durasi = d;
    baru->tahun = t;
    baru->kiri = nullptr;
    baru->kanan = nullptr;
    return baru;
}

NodePTB* tambahKePTB(NodePTB* akar, string j, string p, double d, int t) {
    if (akar == nullptr) {
        return buatNodePTB(j, p, d, t);
    }
    
    string judulBaru = huruf(j);
    string judulAkar = huruf(akar->judul);

    if (judulBaru < judulAkar) {
        akar->kiri = tambahKePTB(akar->kiri, j, p, d, t);
    } 
    else if (judulBaru > judulAkar) {
        akar->kanan = tambahKePTB(akar->kanan, j, p, d, t);
    } 
    else {
        cout << "Lagu '" << j << "' sudah ada di dalam database utama!\n";
    }
    
    return akar;
}

void cetakPreorder(NodePTB* akar) {
    if (akar != nullptr) {
        cout << left << setw(30) << akar->judul << " | " 
             << setw(20) << akar->penyanyi << " | " 
             << setw(10) << fixed << setprecision(2) << akar->durasi << " | " 
             << setw(12) << akar->tahun << "\n";
        cetakPreorder(akar->kiri);
        cetakPreorder(akar->kanan);
    }
}

void cetakInorder(NodePTB* akar) {
    if (akar != nullptr) {
        cetakInorder(akar->kiri);
        cout << left << setw(30) << akar->judul << " | " 
             << setw(20) << akar->penyanyi << " | " 
             << setw(10) << fixed << setprecision(2) << akar->durasi << " | " 
             << setw(12) << akar->tahun << "\n";
        cetakInorder(akar->kanan);
    }
}

void cetakPostorder(NodePTB* akar) {
    if (akar != nullptr) {
        cetakPostorder(akar->kiri);
        cetakPostorder(akar->kanan);
        cout << left << setw(30) << akar->judul << " | " 
             << setw(20) << akar->penyanyi << " | " 
             << setw(10) << fixed << setprecision(2) << akar->durasi << " | " 
             << setw(12) << akar->tahun << "\n";
    }
}

NodePTB* cariDiPTB(NodePTB* akar, string j) {
    if (akar == nullptr) return nullptr;
    
    if (huruf(akar->judul) == huruf(j)) {
        return akar;
    }
    if (huruf(j) < huruf(akar->judul)) {
        return cariDiPTB(akar->kiri, j);
    }
    return cariDiPTB(akar->kanan, j);
}

NodePTB* cariNilaiTerkecil(NodePTB* node) {
    NodePTB* sekarang = node;
    while (sekarang && sekarang->kiri != nullptr) {
        sekarang = sekarang->kiri;
    }
    return sekarang;
}

NodePTB* hapusDariPTB(NodePTB* akar, string j, bool &berhasil) {
    if (akar == nullptr) return akar;

    string jKecil = huruf(j);
    string akarKecil = huruf(akar->judul);

    if (jKecil < akarKecil) {
        akar->kiri = hapusDariPTB(akar->kiri, j, berhasil);
    } else if (jKecil > akarKecil) {
        akar->kanan = hapusDariPTB(akar->kanan, j, berhasil);
    } else {
        berhasil = true;
        if (akar->kiri == nullptr) {
            NodePTB* temp = akar->kanan;
            delete akar;
            return temp;
        } else if (akar->kanan == nullptr) {
            NodePTB* temp = akar->kiri;
            delete akar;
            return temp;
        }
        NodePTB* temp = cariNilaiTerkecil(akar->kanan);
        akar->judul = temp->judul;
        akar->penyanyi = temp->penyanyi;
        akar->durasi = temp->durasi;
        akar->tahun = temp->tahun;
        akar->kanan = hapusDariPTB(akar->kanan, temp->judul, berhasil);
    }
    return akar;
}

bool queueKosong() {
    return headQueue == nullptr;
}

void enqueuePlaylist(string j, string p, double d, int t) {
    NodeQueue* baru = new NodeQueue;
    baru->judul = j;
    baru->penyanyi = p;
    baru->durasi = d;
    baru->tahun = t;
    baru->next = nullptr;

    if (queueKosong()) {
        headQueue = tailQueue = baru;
    } else {
        tailQueue->next = baru;
        tailQueue = baru;
    }
}

void dequeuePlaylist() {
    if (queueKosong()) return;
    
    NodeQueue* temp = headQueue;
    headQueue = headQueue->next;
    if (headQueue == nullptr) {
        tailQueue = nullptr;
    }
    delete temp;
}

void cetakPlaylist() {
    if (queueKosong()) {
        cout << "Playlist aktif masih kosong.\n";
        return;
    }
    cout << "=================================== PLAYLIST AKTIF ===================================\n";
    cout << left << setw(30) << "Judul" << " | " 
         << setw(20) << "Penyanyi" << " | " 
         << setw(10) << "Durasi" << " | " 
         << setw(12) << "Tahun Terbit" << "\n";
    cout << "--------------------------------------------------------------------------------------\n";
    NodeQueue* sekarang = headQueue;
    while (sekarang != nullptr) {
        cout << left << setw(30) << sekarang->judul << " | " 
             << setw(20) << sekarang->penyanyi << " | " 
             << setw(10) << fixed << setprecision(2) << sekarang->durasi << " | " 
             << setw(12) << sekarang->tahun << "\n"; 
        sekarang = sekarang->next;
    }
}

void pushRiwayat(string j, string p, double d, int t) {
    NodeStack* baru = new NodeStack;
    baru->judul = j;
    baru->penyanyi = p;
    baru->durasi = d;
    baru->tahun = t;
    
    baru->next = topStack;
    topStack = baru;
}

void cetakRiwayat() {
    if (topStack == nullptr) {
        cout << "Belum ada riwayat lagu yang diputar.\n";
        return;
    }
    cout << "==================================== RIWAYAT LAGU ====================================\n";
    cout << left << setw(30) << "Judul" << " | " 
         << setw(20) << "Penyanyi" << " | " 
         << setw(10) << "Durasi" << " | " 
         << setw(12) << "Tahun Terbit" << "\n";
    cout << "--------------------------------------------------------------------------------------\n";
    NodeStack* sekarang = topStack;
    while (sekarang != nullptr) {
        cout << left << setw(30) << sekarang->judul << " | " 
             << setw(20) << sekarang->penyanyi << " | " 
             << setw(10) << fixed << setprecision(2) << sekarang->durasi << " | " 
             << setw(12) << sekarang->tahun << "\n";
        sekarang = sekarang->next;
    }
}

int main() {
    NodePTB* rootPTB = nullptr;
    int pilihanMenu;

    rootPTB = tambahKePTB(rootPTB, "Halley", "LUCY", 3.05, 2025);
    rootPTB = tambahKePTB(rootPTB, "Breath", "MINNIE", 4.07, 2024);
    rootPTB = tambahKePTB(rootPTB, "Endless Dream, Good Night", "AKMU", 3.33, 2019);
    rootPTB = tambahKePTB(rootPTB, "MY TREASURE", "Treasure", 3.47, 2021);

    do {
        system("cls"); 
        cout << "===== 2PLAY =====\n";
        cout << "1. Tambah Lagu\n";
        cout << "2. Tampil Daftar Lagu\n";
        cout << "3. Cari Lagu\n";
        cout << "4. Tambah Lagu Ke Playlist\n";
        cout << "5. Lihat Playlist\n";
        cout << "6. Putar Playlist\n";
        cout << "7. Replay Lagu\n";
        cout << "8. Riwayat Lagu\n";
        cout << "9. Hapus Lagu\n";
        cout << "10. Keluar\n";
        cout << "Pilih Menu: ";
        cin >> pilihanMenu;
        cin.ignore(); 

        switch (pilihanMenu) {
            case 1: {
                system("cls"); 
                string j, p;
                int t;
                double d;
                cout << "--- Tambah Lagu ---\n";
                cout << "Judul Lagu   : "; getline(cin, j);
                cout << "Penyanyi     : "; getline(cin, p);
                cout << "Tahun Terbit : "; cin >> t;
                cout << "Durasi Lagu  : "; cin >> d;
                
                rootPTB = tambahKePTB(rootPTB, j, p, d, t);
                cout << "Lagu berhasil diproses!\n";
                break;
            }
            case 2: {
                system("cls"); 
                int metode;
                cout << "Pilih metode penampilan:\n";
                cout << "1. Preorder\n";
                cout << "2. Inorder\n";
                cout << "3. Postorder\n";
                cout << "Pilih: "; cin >> metode;
                cout << "\n";
                
                if (metode == 1 || metode == 2 || metode == 3) {
                    cout << left << setw(30) << "Judul" << " | " 
                         << setw(20) << "Penyanyi" << " | " 
                         << setw(10) << "Durasi" << " | " 
                         << setw(12) << "Tahun Terbit" << "\n";
                    cout << "--------------------------------------------------------------------------------------\n";
                }

                if (metode == 1) cetakPreorder(rootPTB);
                else if (metode == 2) cetakInorder(rootPTB);
                else if (metode == 3) cetakPostorder(rootPTB);
                else cout << "Pilihan tidak valid.\n";
                break;
            }
            case 3: {
                system("cls");
                string j;
                cout << "Masukkan judul lagu yang dicari: "; getline(cin, j);
                NodePTB* hasil = cariDiPTB(rootPTB, j);
                if (hasil != nullptr) {
                    cout << "\n=== DATA Lagu ===\n";
                    cout << "Judul    : " << hasil->judul << "\n";
                    cout << "Penyanyi : " << hasil->penyanyi << "\n";
                    cout << "Tahun    : " << hasil->tahun << "\n";
                    cout << "Durasi   : " << hasil->durasi << " menit\n";
                } else {
                    cout << "Lagu tidak ditemukan.\n";
                }
                break;
            }
            case 4: {
                system("cls");
                string j;
                cout << "Masukkan judul lagu untuk dimasukkan ke playlist: "; getline(cin, j);
                NodePTB* hasil = cariDiPTB(rootPTB, j);
                if (hasil != nullptr) {
                    enqueuePlaylist(hasil->judul, hasil->penyanyi, hasil->durasi, hasil->tahun);
                    cout << "Lagu berhasil ditambahkan ke playlist!\n";
                } else {
                    cout << "Lagu gagal ditambahkan! (Judul tidak ada di database utama)\n";
                }
                break;
            }
            case 5: {
                system("cls");
                cetakPlaylist();
                break;
            }
            case 6: {
                system("cls");
                cout << "--- Memutar Playlist ---\n";
                if (queueKosong()) {
                    cout << "Playlist kosong! Isi playlist di menu 4 dulu.\n";
                } else {
                    while (!queueKosong()) {
                        string j = headQueue->judul;
                        string p = headQueue->penyanyi;
                        double d = headQueue->durasi;
                        int t = headQueue->tahun;
                        
                        cout << "Sedang memutar:\n" << j << " - " << p << "\n\n";
                        
                        pushRiwayat(j, p, d, t);
                        
                        dequeuePlaylist();
                        
                        int opsi;
                        cout << "1. Lagu Berikutnya\n";
                        cout << "2. Stop Playlist\n";
                        
                        while (true) {
                            cout << "Pilih: "; 
                            cin >> opsi;

                            if (cin.fail() || opsi < 1 || opsi > 2) {
                                  cout << "Input salah! Silakan masukkan angka 1 atau 2.\n";
                                  cin.clear();            
                                  cin.ignore(1000, '\n'); 
                            } else {
								cin.ignore(1000, '\n');
                                  break; 
                            }
                        }
                   
                        if (opsi == 2) {
                            cout << "Playlist dihentikan.\n";
                            break; 
                        }
                        
                        if (opsi == 1 && queueKosong()) {
                            cout << "\nSemua lagu di playlist telah selesai diputar!\n";
                            break; 
                        }

                        system("cls"); 
                    }
                }
                break;
            }
            case 7: {
                system("cls");
                string j;
                cout << "Masukkan judul lagu yang ingin direplay: "; getline(cin, j);
                NodePTB* hasil = cariDiPTB(rootPTB, j);
                if (hasil != nullptr) {
                    int jenis;
                    cout << "\n=== MODE REPLAY ===\n";
                    cout << "1. Replay berdasarkan jumlah\n";
                    cout << "2. Replay berdasarkan menit\n";
                    cout << "Pilih: "; cin >> jenis;
                    
                    if (jenis == 1) {
                        int kali;
                        cout << "Berapa kali replay: "; cin >> kali;
                        cout << "\nMemutar lagu...\n";
                        for (int i = 1; i <= kali; i++) {
                            cout << i << ". " << hasil->judul << " - " << hasil->penyanyi << "\n";
                            pushRiwayat(hasil->judul, hasil->penyanyi, hasil->durasi, hasil->tahun);
                        }
                    } else if (jenis == 2) {
                        double targetMenit;
                        cout << "Putar selama berapa menit: "; cin >> targetMenit;
                        int kali = floor(targetMenit / hasil->durasi);
                        cout << "\nLagu diputar sebanyak " << kali << " kali\n";
                        for (int i = 1; i <= kali; i++) {
                            cout << i << ". " << hasil->judul << " - " << hasil->penyanyi << "\n";
                            pushRiwayat(hasil->judul, hasil->penyanyi, hasil->durasi, hasil->tahun);
                        }
                    }
                } else {
                    cout << "Lagu tidak ditemukan di database utama.\n";
                }
                break;
            }
            case 8: {
                system("cls");
                cetakRiwayat();
                break;
            }
            case 9: {
                system("cls");
                string j;
                bool berhasil = false;
                cout << "Masukkan judul lagu yang ingin dihapus dari database: "; getline(cin, j);
                rootPTB = hapusDariPTB(rootPTB, j, berhasil);
                if (berhasil) {
                    cout << "Lagu berhasil dihapus dari database!\n";
                } else {
                    cout << "Lagu tidak ditemukan.\n";
                }
                break;
            }
            case 10: {
                system("cls");
                cout << "Terima kasih telah menggunakan program 2Play!\n";
                break;
            }
            default: {
                system("cls");
                cout << "Pilihan menu tidak valid!\n";
                break;
            }
        }

        if (pilihanMenu != 10) {
            cout << "\n---------------------------------------------\n";
            cout << "Kembali ke menu utama... (Tekan Enter)";
            cin.ignore();
            cin.get();
        }

    } while (pilihanMenu != 10);

    return 0;
}
