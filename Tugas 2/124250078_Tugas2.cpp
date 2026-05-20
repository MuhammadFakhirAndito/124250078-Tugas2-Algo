#include <iostream>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int bandingkanString(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(const unsigned char*)str1 - *(const unsigned char*)str2;
}

void salinString(char* dest, const char* src) {
    while (*src) {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
}

void cetakKolom(const char* teks, int lebar) {
    int panjang = 0;
    while (teks[panjang] != '\0') {
        panjang++;
    }
    cout << teks;
    for (int i = panjang; i < lebar; i++) {
        cout << " ";
    }
}

struct Lagu {
    char judul[100];
    char penyanyi[100];
    float durasi;
    int tahun;
};

struct PtbNode {
    Lagu data;
    PtbNode* left;
    PtbNode* right;

    PtbNode(Lagu lagu) {
        data = lagu;
        left = right = NULL;
    }
};

struct QueueNode {
    Lagu data;
    QueueNode* next;
};

struct CustomQueue {
    QueueNode* frontNode;
    QueueNode* rearNode;

    CustomQueue() { frontNode = rearNode = NULL; }
    bool empty() { return frontNode == NULL; }

    void push(Lagu lagu) {
        QueueNode* temp = new QueueNode();
        temp->data = lagu;
        temp->next = NULL;
        if (rearNode == NULL) {
            frontNode = rearNode = temp;
            return;
        }
        rearNode->next = temp;
        rearNode = temp;
    }

    void pop() {
        if (empty()) return;
        QueueNode* temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == NULL) rearNode = NULL;
        delete temp;
    }

    Lagu front() { return frontNode->data; }
};

struct StackNode {
    Lagu data;
    StackNode* next;
};

struct CustomStack {
    StackNode* topNode;

    CustomStack() { topNode = NULL; }
    bool empty() { return topNode == NULL; }

    void push(Lagu lagu) {
        StackNode* temp = new StackNode();
        temp->data = lagu;
        temp->next = topNode;
        topNode = temp;
    }

    void pop() {
        if (empty()) return;
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }

    Lagu top() { return topNode->data; }
};

PtbNode* root = NULL;
CustomQueue playlist;
CustomStack riwayat;

PtbNode* tambahNode(PtbNode* root, Lagu lagu) {
    if (root == NULL) {
        return new PtbNode(lagu);
    }
    if (bandingkanString(lagu.judul, root->data.judul) < 0) {
        root->left = tambahNode(root->left, lagu);
    } else if (bandingkanString(lagu.judul, root->data.judul) > 0) {
        root->right = tambahNode(root->right, lagu);
    }
    return root;
}

PtbNode* cariLagu(PtbNode* root, const char* judul) {
    if (root == NULL || bandingkanString(root->data.judul, judul) == 0) {
        return root;
    }
    if (bandingkanString(judul, root->data.judul) < 0) {
        return cariLagu(root->left, judul);
    }
    return cariLagu(root->right, judul);
}

PtbNode* cariMin(PtbNode* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

PtbNode* hapusLagu(PtbNode* root, const char* judul) {
    if (root == NULL) return root;

    int comp = bandingkanString(judul, root->data.judul);
    if (comp < 0) {
        root->left = hapusLagu(root->left, judul);
    } else if (comp > 0) {
        root->right = hapusLagu(root->right, judul);
    } else {
        if (root->left == NULL) {
            PtbNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            PtbNode* temp = root->left;
            delete root;
            return temp;
        }
        PtbNode* temp = cariMin(root->right);
        root->data = temp->data;
        root->right = hapusLagu(root->right, temp->data.judul);
    }
    return root;
}

void cetakHeaderTabel() {
    cout << "-------------------------------------------------------------------\n";
    cetakKolom("Judul", 25);
    cout << " | ";
    cetakKolom("Penyanyi", 15);
    cout << " | ";
    cetakKolom("Durasi", 8);
    cout << " | Tahun Terbit\n";
    cout << "-------------------------------------------------------------------\n";
}

void cetakBarisLagu(Lagu lagu) {
    cetakKolom(lagu.judul, 25);
    cout << " | ";
    cetakKolom(lagu.penyanyi, 15);
    cout << " | " << lagu.durasi << "    | " << lagu.tahun << "\n";
}

void preorder(PtbNode* root) {
    if (root != NULL) {
        cetakBarisLagu(root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(PtbNode* root) {
    if (root != NULL) {
        inorder(root->left);
        cetakBarisLagu(root->data);
        inorder(root->right);
    }
}

void postorder(PtbNode* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        cetakBarisLagu(root->data);
    }
}

void TambahLagu() {
    Lagu lagu;
    cout << "Judul Lagu   : ";
    cin.getline(lagu.judul, 100);
    cout << "Penyanyi     : ";
    cin.getline(lagu.penyanyi, 100);
    cout << "Tahun Terbit : ";
    cin >> lagu.tahun;
    cout << "Durasi Lagu  : ";
    cin >> lagu.durasi;

    root = tambahNode(root, lagu);
    cout << "Lagu berhasil ditambahkan!\n";
}

void tambahKePlaylist() {
    char judul[100];
    cout << "Masukkan judul lagu: ";
    cin.getline(judul, 100);

    PtbNode* hasil = cariLagu(root, judul);
    if (hasil != NULL) {
        playlist.push(hasil->data);
        cout << "Lagu berhasil ditambahkan ke playlist!\n";
    } else {
        cout << "Lagu tidak ditemukan!\n";
    }
}

void tampilPlaylist() {
    if (playlist.empty()) {
        cout << "Playlist kosong!\n";
        return;
    }
    cout << "\n=== PLAYLIST AKTIF ===\n";
    cetakHeaderTabel();
    QueueNode* curr = playlist.frontNode;
    while (curr != NULL) {
        cetakBarisLagu(curr->data);
        curr = curr->next;
    }
}

void putarLagu() {
    if (playlist.empty()) {
        cout << "Playlist kosong!\n";
        return;
    }

    int subPilih;
    do {
        if (playlist.empty()) {
            cout << "Semua lagu di playlist telah selesai diputar.\n";
            break;
        }

        Lagu lagu = playlist.front();
        playlist.pop();
        riwayat.push(lagu);

        cout << "\nSedang memutar:\n" << lagu.judul << " - " << lagu.penyanyi << "\n";
        cout << "1. Lagu Berikutnya\n";
        cout << "2. Stop Playlist\n";
        cout << "Pilih: ";
        cin >> subPilih;
        while (cin.get() != '\n');

    } while (subPilih == 1);
}

void replayLagu() {
    char judul[100];
    cout << "Masukkan judul lagu: ";
    cin.getline(judul, 100);

    PtbNode* hasil = cariLagu(root, judul);
    if (hasil != NULL) {
        cout << "\n=== MODE REPLAY ===\n";
        cout << "1. Replay berdasarkan jumlah\n";
        cout << "2. Replay berdasarkan menit\n";
        cout << "Pilih: ";
        int mode;
        cin >> mode;

        int totalPutar = 0;
        if (mode == 1) {
            cout << "Berapa kali replay: ";
            cin >> totalPutar;
        } else if (mode == 2) {
            float menit;
            cout << "Putar selama berapa menit: ";
            cin >> menit;
            totalPutar = (int)(menit / hasil->data.durasi);
            cout << "Lagu diputar sebanyak " << totalPutar << " kali\n";
        }

        cout << "\nMemutar lagu...\n";
        for (int i = 1; i <= totalPutar; i++) {
            cout << i << ". " << hasil->data.judul << " - " << hasil->data.penyanyi << "\n";
        }
    } else {
        cout << "Lagu tidak ditemukan!\n";
    }
}

void tampilRiwayat() {
    if (riwayat.empty()) {
        cout << "Riwayat kosong!\n";
        return;
    }
    cout << "\n=== RIWAYAT LAGU ===\n";
    cetakHeaderTabel();
    StackNode* curr = riwayat.topNode;
    while (curr != NULL) {
        cetakBarisLagu(curr->data);
        curr = curr->next;
    }
}

int main() {
    int pilihan;

    do {
        cout << "\n===== 2PLAY =====" << endl;
        cout << "1. Tambah Lagu" << endl;
        cout << "2. Tampilkan Lagu" << endl;
        cout << "3. Cari Lagu" << endl;
        cout << "4. Tambah Lagu ke Playlist" << endl;
        cout << "5. Tampilkan Playlist" << endl;
        cout << "6. Putar Lagu" << endl;
        cout << "7. Replay Lagu" << endl;
        cout << "8. Riwayat Lagu" << endl;
        cout << "9. Hapus Lagu" << endl;
        cout << "10. Keluar" << endl;
        cout << "Pilih Menu : ";
        cin >> pilihan;

        while (cin.get() != '\n') continue;

        if (pilihan == 1) {
            TambahLagu();
        } 
        else if (pilihan == 2) {
            if (root == NULL) {
                cout << "Pohon data lagu masih kosong!\n";
            } else {
                cout << "\nPilih metode penampilan:\n";
                cout << "1. Preorder\n2. Inorder\n3. Postorder\nPilih: ";
                int traversal;
                cin >> traversal;
                cout << "\n";
                cetakHeaderTabel();
                if (traversal == 1) preorder(root);
                else if (traversal == 2) inorder(root);
                else if (traversal == 3) postorder(root);
            }
        } 
        else if (pilihan == 3) {
            char judul[100];
            cout << "Masukkan judul lagu: ";
            cin.getline(judul, 100);

            PtbNode* hasil = cariLagu(root, judul);
            if (hasil != NULL) {
                cout << "\n=== DATA LAGU ===\n";
                cout << "Judul   : " << hasil->data.judul << "\n";
                cout << "Penyanyi: " << hasil->data.penyanyi << "\n";
                cout << "Tahun   : " << hasil->data.tahun << "\n";
                cout << "Durasi  : " << hasil->data.durasi << " menit\n";
            } else {
                cout << "Lagu tidak ditemukan!\n";
            }
        } 
        else if (pilihan == 4) {
            tambahKePlaylist();
        } 
        else if (pilihan == 5) {
            tampilPlaylist();
        } 
        else if (pilihan == 6) {
            putarLagu();
        } 
        else if (pilihan == 7) {
            replayLagu();
        } 
        else if (pilihan == 8) {
            tampilRiwayat();
        } 
        else if (pilihan == 9) {
            char judul[100];
            cout << "Masukkan judul lagu yang ingin dihapus: ";
            cin.getline(judul, 100);

            PtbNode* hasil = cariLagu(root, judul);
            if (hasil != NULL) {
                root = hapusLagu(root, judul);
                cout << "Lagu berhasil dihapus!\n";
            } else {
                cout << "Lagu tidak ditemukan!\n";
            }
        } 
        else if (pilihan == 10) {
            cout << "Terimakasih Telah Menggunakan Program Kami!!!!" << endl;
        } 
        else {
            cout << "Pilihan tidak tersedia!\n";
        }
    } while (pilihan != 10);

    return 0;
}
