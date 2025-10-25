#include <iostream>
#include <vector>
#include <string>
#include <bitset>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <algorithm>

// -------------------------------------------------------------
// Fonction de hachage améliorée par automate cellulaire
// -------------------------------------------------------------
std::string ac_hash(const std::string& input, uint32_t rule, size_t steps) {
    // Conversion du texte en bits (ASCII → binaire)
    std::vector<int> bits;
    for (char c : input) {
        std::bitset<8> b(static_cast<unsigned char>(c));
        for (int i = 7; i >= 0; --i)
            bits.push_back(b[i]);
    }

    // Taille fixe à 256 bits minimum
    while (bits.size() < 256)
        bits.push_back(1); // on remplit par 1 pour plus de mélange

    // Préparer la règle de l’automate
    std::bitset<8> ruleBits(rule);

    //  Évolution principale (automate + mélange)
    for (size_t step = 0; step < steps; ++step) {
        std::vector<int> next(bits.size());

        for (size_t i = 0; i < bits.size(); ++i) {
            int left  = bits[(i + bits.size() - 1) % bits.size()];
            int mid   = bits[i];
            int right = bits[(i + 1) % bits.size()];

            // Application de la règle de transition
            int pattern = (left << 2) | (mid << 1) | right;
            next[i] = ruleBits[pattern];

            // Mélange non linéaire : on ajoute un XOR avec une position dépendante
            if (i % 7 == 0) next[i] ^= bits[(i * 13 + step) % bits.size()];
        }

        bits = next;

        // Mélange global à chaque étape
        std::rotate(bits.begin(), bits.begin() + (step % bits.size()), bits.end());
    }

    // Création du hash (256 bits → 64 caractères hex)
    std::ostringstream oss;
    for (size_t i = 0; i < 256; i += 8) {
        std::bitset<8> byte;
        for (int j = 0; j < 8; ++j)
            byte[j] = bits[(i + j) % bits.size()];

        oss << std::hex << std::setw(2) << std::setfill('0') << byte.to_ulong();
    }

    return oss.str();
}

// -------------------------------------------------------------
// Test de sensibilité
// -------------------------------------------------------------
int main() {
    std::string text1 = "hello";
    std::string text2 = "hello!";

    std::string hash1 = ac_hash(text1, 90, 40);  // règle 90 + plus d’étapes
    std::string hash2 = ac_hash(text2, 90, 40);

    std::cout << "Texte 1 : " << text1 << "\nHash 1 : " << hash1 << "\n\n";
    std::cout << "Texte 2 : " << text2 << "\nHash 2 : " << hash2 << "\n\n";

    if (hash1 != hash2)
        std::cout << " Differents : bonne sensibilite !\n";
    else
        std::cout << " Identiques : encore trop simples.\n";

    return 0;
}
