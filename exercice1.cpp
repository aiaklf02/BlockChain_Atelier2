#include <iostream>
#include <vector>
#include <bitset>
#include <thread>
#include <chrono>

// ------------------------------------------------------
// Générateur d’automate cellulaire 1D binaire
//  Inspiré de Rule 30, Rule 90, Rule 110…
// ------------------------------------------------------

// Initialise un état (tableau de 0/1)
std::vector<int> init_state(int size, int seed_pos = -1) {
    std::vector<int> state(size, 0);
    if (seed_pos < 0) seed_pos = size / 2; // par défaut : cellule vivante au centre
    state[seed_pos] = 1;
    return state;
}

// Fait évoluer l’état selon une règle donnée
std::vector<int> evolve(const std::vector<int>& state, unsigned int rule) {
    int n = state.size();
    std::vector<int> next(n, 0);
    std::bitset<8> rule_bits(rule); // convertit la règle (ex: 30 → 00011110)

    // Application de la règle cellule par cellule
    for (int i = 0; i < n; ++i) {
        int left  = state[(i - 1 + n) % n];
        int mid   = state[i];
        int right = state[(i + 1) % n];
        int pattern = (left << 2) | (mid << 1) | right;
        next[i] = rule_bits[pattern];
    }
    return next;
}

// Affiche joliment une ligne d’état
void print_state(const std::vector<int>& state) {
    for (int cell : state)
        std::cout << (cell ? "█" : " ");
    std::cout << std::endl;
}

// Exécute et visualise l’automate sur plusieurs générations
void run_automaton(unsigned int rule, int size = 61, int steps = 30, int delay_ms = 80) {
    auto state = init_state(size);

    std::cout << "\n Lancement de l'automate cellulaire (Rule " << rule << ")\n\n";

    for (int t = 0; t < steps; ++t) {
        print_state(state);
        state = evolve(state, rule);
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms)); // effet visuel progressif
    }

    std::cout << "\n Fin de l'evolution apres " << steps << " generations.\n";
}

// ------------------------------------------------------
//   Programme principal
// ------------------------------------------------------
int main() {
    std::cout << "=== Automate Cellulaire 1D ===\n";
    std::cout << "Choisis une regle (ex: 30, 90, 110) : ";

    unsigned int rule;
    std::cin >> rule;

    run_automaton(rule, 61, 30, 60);

    return 0;
}
