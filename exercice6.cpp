#include <iostream>
#include <string>
#include <bitset>
#include <random>
#include <iomanip>
#include <sstream>
using namespace std;

string ac_hash(const string& data) {
    unsigned long long state = 0xDEADBEEFCAFEBABE; // graine de départ (juste pour le fun)
    for (char c : data) {
        state ^= ((state << 5) + (state >> 3) + c * 17);
    }
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << (state & 0xFFFFFFFFFFFFFFFFULL);
    return ss.str(); // hash en hexadécimal (64 bits représentés en 16 caractères)
}

// ====================================================
// Fonction pour compter le nombre de bits à 1 dans un hash
// ====================================================
int countBitsOne(const string& hexHash) {
    unsigned long long value = stoull(hexHash, nullptr, 16);
    bitset<64> bits(value);
    return bits.count(); // nombre de bits à 1
}

// ====================================================
// Test de distribution des bits sur un grand échantillon
// ====================================================
void analyse_distribution_bits(int numTests = 2000) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> charDist(32, 126); // caractères visibles ASCII

    unsigned long long totalBits = 0;
    unsigned long long totalOnes = 0;

    for (int i = 0; i < numTests; ++i) {
        string msg = "";
        for (int j = 0; j < 16; ++j) {
            msg += static_cast<char>(charDist(gen)); // message aléatoire lisible
        }

        string h = ac_hash(msg);
        totalOnes += countBitsOne(h);
        totalBits += 64; // notre hash fait 64 bits
    }

    double percentage = (totalOnes * 100.0) / totalBits;

    cout << fixed << setprecision(2);
    cout << " Analyse de distribution des bits du hash AC_HASH" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "Nombre total de bits analyses : " << totalBits << endl;
    cout << "Bits a : " << totalOnes << " (" << percentage << " %)" << endl;

    if (percentage > 45.0 && percentage < 55.0)
        cout << "Distribution equilibree (proche de 50%)." << endl;
    else
        cout << "  Distribution desequilibree : possible biais dans le hash." << endl;
}

// ====================================================
// MAIN
// ====================================================
int main() {
    analyse_distribution_bits(2000); // ≈ 2000 × 64 = 128 000 bits analysés
    return 0;
}
