#include <iostream>
#include <string>
#include <bitset>
#include <random>
#include <iomanip>
using namespace std;

// =======================
// Exemple d’implémentation de ac_hash()
// =======================
string ac_hash(const string& data) {
    unsigned long long h = 0xABCDEF;
    for (unsigned char c : data) {
        h ^= ((h << 5) + (h >> 2) + c) & 0xFFFFFFFFFFFFULL;
    }
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << (h & 0xFFFFFFFFFFFFULL);
    return ss.str();
}

// =======================
// Fonction : différence en bits entre deux hash hexadécimaux
// =======================
double bit_difference_ratio(const string& h1, const string& h2) {
    unsigned long long v1 = stoull(h1, nullptr, 16);
    unsigned long long v2 = stoull(h2, nullptr, 16);
    unsigned long long diff = v1 ^ v2;

    bitset<64> bits(diff);
    return (bits.count() / 64.0) * 100.0; // % de bits différents
}

// =======================
// Fonction principale : test effet avalanche
// =======================
double test_avalanche_ac_hash(int numTests = 100) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> bitDist(0, 63);
    uniform_int_distribution<int> binDist(0, 1);

    double totalDiff = 0.0;

    for (int i = 0; i < numTests; ++i) {
        string msg = "";
        for (int j = 0; j < 64; ++j) {
            msg += (binDist(gen) ? '1' : '0');
        }

        // Choisir un bit aléatoire à inverser
        int bitPos = bitDist(gen);
        string modified = msg;
        modified[bitPos] = (msg[bitPos] == '0' ? '1' : '0');

        string h1 = ac_hash(msg);
        string h2 = ac_hash(modified);

        totalDiff += bit_difference_ratio(h1, h2);
    }

    return totalDiff / numTests;
}

// =======================
// Main
// =======================
int main() {
    int N = 100; // nombre de tests
    double avgDiff = test_avalanche_ac_hash(N);

    cout << fixed << setprecision(2);
    cout << "Pourcentage moyen de bits differents entre les hashes : " 
         << avgDiff << " %" << endl;

    if (avgDiff > 45.0 && avgDiff < 55.0)
        cout << " Bon effet avalanche (comportement proche d’un hash fort)." << endl;
    else
        cout << "Effet avalanche faible : le hash est trop previsible." << endl;

    return 0;
}
