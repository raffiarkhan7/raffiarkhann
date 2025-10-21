#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;
struct nilai{
    float Mtk;
    float BIn;
    float BIng;
    float IPA;
};
struct siswa{
    string nama;
    string NISN;
    string jurusan;
    nilai Nilai; // struct in struct
    float total; // nilai akhir
};
void tambahDataSiswa(); //menambahkan data pada file siswa.txt
void tampilDataSiswa(); //membaca data dari file siswa.txt dan ditampilkan
void cariSiswa(); // berdasarkan NISN
float nilaiAkhir(); // nilai akhir = 40%matematika+30%IPA+20%B indonesia +20%B Inggris
void ranking(); // menampilkan data siswa berdasarkan peringkatnya

int main()
{
    int n;
    cout << "Masukan jumlah siswa: ";
    cin >> n;
    siswa s[n];

    for (int i = 0; i < n; i++) {
        cout << "--Siswa ke-" << i + 1 << "--" << endl;
        cout << "Masukan Nama: ";
        cin >> s[i].nama;
        cout << "Masukan NISN: ";
        cin >> s[i].NISN;
        cout << "Masukan Jurusan: ";
        cin >> s[i].jurusan;
    }

    for (int i = 0; i < n; i++) {
        cout << "--Nilai Siswa ke-" << i + 1 << "--" << endl;
        cout << "Masukan Nilai Mtk: ";
        cin >> s[i].Nilai.Mtk;
        cout << "Masukan Nilai BIn: ";
        cin >> s[i].Nilai.BIn;
        cout << "Masukan Nilai BIng: ";
        cin >> s[i].Nilai.BIng;
        cout << "Masukan Nilai IPA: ";
        cin >> s[i].Nilai.IPA;
    }

    // ✅ Tambahan: hitung nilai akhir
    for (int i = 0; i < n; i++) {
        s[i].total = (0.4 * s[i].Nilai.Mtk) + (0.3 * s[i].Nilai.IPA) + 
                     (0.2 * s[i].Nilai.BIn) + (0.1 * s[i].Nilai.BIng);
    }

    // ✅ Tambahan: urutkan berdasarkan nilai akhir
    sort(s, s + n, [](siswa a, siswa b) {
        return a.total > b.total;
    });

    // ✅ Tambahan: tampilkan hasil peringkat
    cout << "\n=== HASIL PERINGKAT SISWA ===\n";
    cout << left << setw(5) << "No"
         << setw(10) << "NISN"
         << setw(10) << "Nama"
         << setw(8) << "Jurusan"
         << setw(12) << "Nilai Akhir"
         << setw(10) << "Peringkat" << endl;
    cout << "---------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << i + 1
             << setw(10) << s[i].NISN
             << setw(10) << s[i].nama
             << setw(8) << s[i].jurusan
             << setw(12) << fixed << setprecision(2) << s[i].total
             << setw(10) << i + 1 << endl;
    }

    cout << "\n[Program finished]\n";
    return 0;
}