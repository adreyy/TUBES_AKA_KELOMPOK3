#include <iostream>
#include <chrono>

using namespace std;

int faktorial_iteratif(int n) {
    int hasil = 1;
    for (int i = 1; i <= n; i++) {
        hasil = (hasil * i) % 100000; // cegah overflow
    }
    return hasil;
}

int faktorial_rekursif(int n) {
    if (n <= 1) {
        return 1;
    }
    return (n * faktorial_rekursif(n - 1)) % 100000;
}

int main() {
    int dataN[] = {5, 10, 15, 20, 25, 30};
    int jumlahData = 6;
    int ulang = 500000;

    volatile int dummy = 0; // cegah optimisasi compiler

    cout << "n,iteratif_ns,rekursif_ns\n";

    for (int i = 0; i < jumlahData; i++) {
        int n = dataN[i];

        auto start1 = chrono::high_resolution_clock::now();
        for (int k = 0; k < ulang; k++) {
            dummy += faktorial_iteratif(n);
        }
        auto end1 = chrono::high_resolution_clock::now();

        auto start2 = chrono::high_resolution_clock::now();
        for (int k = 0; k < ulang; k++) {
            dummy += faktorial_rekursif(n);
        }
        auto end2 = chrono::high_resolution_clock::now();

        long long tIter = chrono::duration_cast<chrono::nanoseconds>(end1 - start1).count();
        long long tRek  = chrono::duration_cast<chrono::nanoseconds>(end2 - start2).count();

        cout << n << "," << (tIter / ulang) << "," << (tRek / ulang) << "\n";
    }

    return 0;
}
