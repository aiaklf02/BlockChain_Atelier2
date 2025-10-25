#include <iostream>
#include <sstream>
#include <string>
#include <ctime>
#include <vector>
#include <iomanip>
#include <openssl/sha.h> 
#include <bitset>
#include <algorithm>

// =============================================================
// SECTION 1 : AC_HASH (Automate Cellulaire Hash)
// =============================================================

std::string ac_hash(const std::string& input, uint32_t rule, size_t steps) {
    std::vector<int> bits;
    for (char c : input) {
        std::bitset<8> b(static_cast<unsigned char>(c));
        for (int i = 7; i >= 0; --i)
            bits.push_back(b[i]);
    }

    while (bits.size() < 256)
        bits.push_back(1);

    std::bitset<8> ruleBits(rule);

    for (size_t step = 0; step < steps; ++step) {
        std::vector<int> next(bits.size());
        for (size_t i = 0; i < bits.size(); ++i) {
            int left  = bits[(i + bits.size() - 1) % bits.size()];
            int mid   = bits[i];
            int right = bits[(i + 1) % bits.size()];

            int pattern = (left << 2) | (mid << 1) | right;
            next[i] = ruleBits[pattern];

            if (i % 7 == 0) next[i] ^= bits[(i * 13 + step) % bits.size()];
        }
        bits = next;
        std::rotate(bits.begin(), bits.begin() + (step % bits.size()), bits.end());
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

// =============================================================
// SECTION 2 : SHA256 (standard hash)
// =============================================================

std::string sha256(const std::string &str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(str.c_str()), str.size(), hash);

    std::stringstream ss;
    for (unsigned char c : hash)
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)c;

    return ss.str();
}

// =============================================================
// SECTION 3 : Définition d’un bloc
// =============================================================

struct Block {
    int index;
    std::string timestamp;
    std::string data;
    std::string prevHash;
    std::string hash;
    int nonce = 0;

    Block(int i, std::string d, std::string prev)
        : index(i), data(d), prevHash(prev) {
        time_t now = time(nullptr);
        timestamp = ctime(&now);
        timestamp.pop_back(); // remove newline
    }
};

// =============================================================
// SECTION 4 : Blockchain + choix de hash
// =============================================================

class Blockchain {
public:
    Blockchain(std::string mode = "SHA256") : hashMode(mode) {
        chain.push_back(createGenesisBlock());
    }

    void mineBlock(const std::string& data) {
        Block newBlock(chain.size(), data, chain.back().hash);
        std::cout << "\n Minage du bloc " << newBlock.index << " en cours...\n";

        while (true) {
            std::string toHash = std::to_string(newBlock.index) + newBlock.timestamp +
                                 newBlock.data + newBlock.prevHash + std::to_string(newBlock.nonce);

            if (hashMode == "AC_HASH")
                newBlock.hash = ac_hash(toHash, 90, 40);
            else
                newBlock.hash = sha256(toHash);

            if (newBlock.hash.substr(0, 4) == "0000")
                break;
            newBlock.nonce++;
        }

        chain.push_back(newBlock);
        std::cout << " Bloc mine avec succes ! Hash : " << newBlock.hash << "\n";
    }

    bool isValid() const {
        for (size_t i = 1; i < chain.size(); ++i) {
            const Block& prev = chain[i - 1];
            const Block& curr = chain[i];

            std::string toHash = std::to_string(curr.index) + curr.timestamp +
                                 curr.data + curr.prevHash + std::to_string(curr.nonce);

            std::string recalculated = (hashMode == "AC_HASH")
                ? ac_hash(toHash, 90, 40)
                : sha256(toHash);

            if (curr.hash != recalculated || curr.prevHash != prev.hash)
                return false;
        }
        return true;
    }

private:
    std::vector<Block> chain;
    std::string hashMode;

    Block createGenesisBlock() {
        Block genesis(0, "Genesis Block", "0");
        genesis.hash = (hashMode == "AC_HASH")
            ? ac_hash("Genesis Block", 90, 40)
            : sha256("Genesis Block");
        return genesis;
    }
};

// =============================================================
// SECTION 5 : MAIN
// =============================================================

int main() {
    std::cout << "Choisir le mode de hachage (1 = SHA256, 2 = AC_HASH): ";
    int choice;
    std::cin >> choice;

    std::string mode = (choice == 2) ? "AC_HASH" : "SHA256";
    Blockchain myChain(mode);

    myChain.mineBlock("Aya -> Bob : 5 coins");
    myChain.mineBlock("Bob -> Lina : 2 coins");

    std::cout << "\nVerification de la validite de la blockchain...\n";
    if (myChain.isValid())
        std::cout << " Blockchain valide (" << mode << ")\n";
    else
        std::cout << " Erreur : Blockchain invalide\n";

    return 0;
}
