#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <ctime>
#include <chrono>
#include <sstream>
#include <bitset>
#include <openssl/sha.h>

// ==========================
// AC_HASH (Automate cellulaire)
// ==========================
std::string ac_hash(const std::string& input, uint32_t rule, size_t steps) {
    std::vector<int> bits;
    for (char c : input) {
        std::bitset<8> b(static_cast<unsigned char>(c));
        for (int i = 7; i >= 0; --i)
            bits.push_back(b[i]);
    }
    while (bits.size() < 256) bits.push_back(1);
    std::bitset<8> ruleBits(rule);

    for (size_t step = 0; step < steps; ++step) {
        std::vector<int> next(bits.size());
        for (size_t i = 0; i < bits.size(); ++i) {
            int left = bits[(i + bits.size() - 1) % bits.size()];
            int mid = bits[i];
            int right = bits[(i + 1) % bits.size()];
            int pattern = (left << 2) | (mid << 1) | right;
            next[i] = ruleBits[pattern];
            if (i % 5 == 0) next[i] ^= bits[(i * 13 + step) % bits.size()];
        }
        bits = next;
    }

    std::ostringstream oss;
    for (size_t i = 0; i < 256; i += 8) {
        std::bitset<8> byte;
        for (int j = 0; j < 8; ++j)
            byte[j] = bits[(i + j) % bits.size()];
        oss << std::hex << std::setw(2) << std::setfill('0') << byte.to_ulong();
    }
    return oss.str();
}

// ==========================
// SHA256 standard
// ==========================
std::string sha256(const std::string& str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(str.c_str()), str.size(), hash);
    std::stringstream ss;
    for (unsigned char c : hash)
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)c;
    return ss.str();
}

// ==========================
// Structure de bloc simplifiée
// ==========================
struct Block {
    int index;
    std::string data;
    std::string prevHash;
    std::string hash;
    int nonce = 0;
};

// ==========================
// Fonction de minage
// ==========================
std::pair<int, double> mineBlock(const std::string& data, const std::string& prevHash,
                                const std::string& mode, int difficulty) {
    Block b{0, data, prevHash, "", 0};
    auto start = std::chrono::high_resolution_clock::now();

    int iterations = 0;
    std::string target(difficulty, '0');

    while (true) {
        std::string toHash = b.data + b.prevHash + std::to_string(b.nonce);
        if (mode == "SHA256")
            b.hash = sha256(toHash);
        else
            b.hash = ac_hash(toHash, 90, 40);

        iterations++;
        if (b.hash.substr(0, difficulty) == target)
            break;
        b.nonce++;
    }

    auto end = std::chrono::high_resolution_clock::now();
    double time = std::chrono::duration<double>(end - start).count();
    return {iterations, time};
}

// ==========================
// MAIN : comparaison
// ==========================
int main() {
    int difficulty = 3; // petite difficulté pour le test
    int numBlocks = 10;

    double totalTimeSHA = 0, totalTimeAC = 0;
    long totalIterSHA = 0, totalIterAC = 0;

    std::cout << "\n Comparaison SHA256 vs AC_HASH sur " << numBlocks << " blocs...\n";
    std::cout << "-----------------------------------------------------------\n";

    for (int i = 1; i <= numBlocks; ++i) {
        auto [iterSHA, timeSHA] = mineBlock("Bloc_" + std::to_string(i), "prev", "SHA256", difficulty);
        auto [iterAC, timeAC]   = mineBlock("Bloc_" + std::to_string(i), "prev", "AC_HASH", difficulty);

        totalIterSHA += iterSHA;
        totalIterAC += iterAC;
        totalTimeSHA += timeSHA;
        totalTimeAC += timeAC;

        std::cout << "Bloc " << i << "  | SHA256: " << timeSHA << "s (" << iterSHA
                  << " iterations) | AC_HASH: " << timeAC << "s (" << iterAC << " iterations)\n";
    }

    std::cout << "-----------------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n RESULTATS MOYENS SUR " << numBlocks << " BLOCS :\n";
    std::cout << "+----------------+------------------+------------------+\n";
    std::cout << "| Méthode        | Temps moyen (s)  | Itérations moy.  |\n";
    std::cout << "+----------------+------------------+------------------+\n";
    std::cout << "| SHA256         | " << std::setw(16) << (totalTimeSHA / numBlocks)
              << " | " << std::setw(16) << (totalIterSHA / numBlocks) << " |\n";
    std::cout << "| AC_HASH        | " << std::setw(16) << (totalTimeAC / numBlocks)
              << " | " << std::setw(16) << (totalIterAC / numBlocks) << " |\n";
    std::cout << "+----------------+------------------+------------------+\n";

    return 0;
}
