#include <iostream>
#include <string>



using namespace std;

struct Nilai {
    double mat, b_ind, b_inggris, ipa;
};

struct Siswa {
    string nisn, nama, kelas;
    Nilai nilai;
    double rata_rata;
};

void hitungRataRataSiswa(vector<Siswa>& siswa) {
    for (auto& s : 
   siswa) {
        s.rata_rata = (s.nilai.mat + s.nilai.b_ind + s.nilai.b_inggris + s.nilai.ipa) / 4.0;
    }
}

void tampilkanRataRataSiswa(const vector<Siswa>& siswa) {
    cout << "Rata-rata Nilai Siswa:" << endl;
    for (const auto& s : siswa) {
        cout << "NISN: " << s.nisn << ", Nama: " << s.nama << ", Kelas: " << s.kelas << ", Rata-rata: " << s.rata_rata << endl;
    }
}

void hitungRataRataKelas(const vector<Siswa>& siswa) {
    double sumMat[10] = {0}, sumBInd[10] = {0}, sumBInggris[10] = {0}, sumIpa[10] = {0};
    int count[10] = {0};
    string kelas[] = {"10A", "10B", "10C", "10D", "10E", "10F", "10G", "10H", "10I", "10J"};

    for (const auto& s : siswa) {
        for (int i = 0; i < 10; i++) {
            if (s.kelas == kelas[i]) {
                sumMat[i] += s.nilai.mat;
                sumBInd[i] += s.nilai.b_ind;
                sumBInggris[i] += s.nilai.b_inggris;
                sumIpa[i] += s.nilai.ipa;
                count[i]++;
            }
        }
    }

    cout << "\nRata-rata Nilai Kelas per Mapel:" << endl;
    for (int i = 0; i < 10; i++) {
        if (count[i] > 0) {
            cout << "Kelas: " << kelas[i] << endl;
            cout << "Matematika: " << sumMat[i] / count[i] << endl;
            cout << "B. Indonesia: " << sumBInd[i] / count[i] << endl;
            cout << "B. Inggris: " << sumBInggris[i] / count[i] << endl;
            cout << "IPA: " << sumIpa[i] / count[i] << endl;
        }
    }
}

Siswa peringkat1Paralel(const vector<Siswa>& siswa) {
    return *max_element(siswa.begin(), siswa.end(), [](const Siswa& a, const Siswa& b) {
        return a.rata_rata < b.rata_rata;
    });
}

void peringkat1Kelas(const vector<Siswa>& siswa) {
    vector<Siswa> kelas[10];
    string kelasName[] = {"10A", "10B", "10C", "10D", "10E", "10F", "10G", "10H", "10I", "10J"};

    for (const auto& s : siswa) {
        for (int i = 0; i < 10; i++) {
            if (s.kelas == kelasName[i]) {
                kelas[i].push_back(s);
            }
        }
    }

    cout << "\nPeringkat 1 di Kelas:" << endl;
    for (int i = 0; i < 10; i++) {
        if (!kelas[i].empty()) {
            auto peringkat = *max_element(kelas[i].begin(), kelas[i].end(), [](const Siswa& a, const Siswa& b) {
                return a.rata_rata < b.rata_rata;
            });
            cout << "Kelas: " << kelasName[i] << ", NISN: " << peringkat.nisn << ", Nama: " << peringkat.nama << ", Rata-rata: " << peringkat.rata_rata << endl;
        }
    }
}

void siswaLulus(const vector<Siswa>& siswa) {
    cout << "\nSiswa yang Lulus:" << endl;
    for (const auto& s : siswa) {
        if (s.rata_rata > 75) {
            cout << "NISN: " << s.nisn << ", Nama: " << s.nama << ", Kelas: " << s.kelas << endl;
        }
    }
}

void tampilPeringkat(const vector<Siswa>& siswa) {
    vector<Siswa> peringkat = siswa;
    sort(peringkat.begin(), peringkat.end(), [](const Siswa& a, const Siswa& b) {
        return a.rata_rata > b.rata_rata;
    });

    cout << "\nData Berdasarkan Peringkat:" << endl;
    for (const auto& s : peringkat) {
        cout << "NISN: " << s.nisn << ", Nama: " << s.nama << ", Kelas: " << s.kelas << ", Rata-rata: " << s.rata_rata << endl;
    }
}

int main() {
    vector<Siswa> siswa = {
        {"001", "arhan", "10A", {80, 70, 85, 90}, 0},
        {"002", "marselino", "10A", {70, 80, 75, 85}, 0},
        {"003", "witan", "10B", {90, 85, 80, 75}, 0},
        {"004", "dewangga", "10B", {85, 90, 85, 80}, 0},
        // Tambahkan data siswa lainnya...
    };

    hitungRataRataSiswa(siswa);
    tampilkanRataRataSiswa(siswa);
    hitungRataRataKelas(siswa);
    cout << "\nPeringkat 1 Paralel:" << endl;
    Siswa peringkat1 = peringkat1Paralel(siswa);
    cout << "NISN: " << peringkat1.nisn << ", Nama: " << peringkat1.nama << ", Kelas: " << peringkat1.kelas << ", Rata-rata: " << peringkat1.rata_rata << endl;
    peringkat1Kelas(siswa);
    siswaLulus(siswa);
    tampilPeringkat(siswa);

    return 0;
}
