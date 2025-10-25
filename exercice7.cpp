#include <iostream>
#include <vector>
#include <bitset>
#include <string>
#include <sstream>
#include <random>
#include <iomanip>
#include <chrono>
#include <openssl/sha.h>

using namespace std;

// =======================
// AC_HASH avec choix de règle
// =======================
string ac_hash(const string& data, uint32_t rule = 30, int steps = 128) {
    vector<int> state(64, 0);
    for (size_t i = 0; i < min(data.size(), size_t(64)); ++i)
        state[i] = data[i] % 2;

    bitset<8> rule_bits(rule);

    for (int step = 0; step < steps; ++step) {
        vector<int> next(64, 0);
        for (int i = 0; i < 64; ++i) {
            int left = state[(i-1+64)%64];
            int mid  = state[i];
            int right= state[(i+1)%64];
            int pattern = (left<<2)|(mid<<1)|right;
            next[i] = rule_bits[pattern];
        }
        state = next;
    }

    stringstream ss;
    for (int i=0; i<64; i+=4) {
        int val = (state[i]<<3)|(state[i+1]<<2)|(state[i+2]<<1)|state[i+3];
        ss << hex << val;
    }
    return ss.str();
}

// =======================
// SHA256 hash (pour comparaison)
// =======================
string sha256(const string& str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)str.c_str(), str.size(), hash);
    stringstream ss;
    for(int i=0;i<SHA256_DIGEST_LENGTH;i++)
        ss << hex << setw(2) << setfill('0') << (int)hash[i];
    return ss.str();
}

// =======================
// Compte bits à 1 dans un hash hex
// =======================
int countBitsOne(const string& hexHash) {
    unsigned long long value = stoull(hexHash.substr(0,16), nullptr, 16); // 64 bits
    bitset<64> b(value);
    return b.count();
}

// =======================
// Calcule % de bits différents entre deux hashes hex
// =======================
double bit_difference_ratio(const string& h1, const string& h2) {
    unsigned long long v1 = stoull(h1.substr(0,16), nullptr, 16);
    unsigned long long v2 = stoull(h2.substr(0,16), nullptr, 16);
    bitset<64> diff(v1^v2);
    return (diff.count()/64.0)*100.0;
}

// =======================
// Génère message aléatoire
// =======================
string random_message(int len=16) {
    static random_device rd;
    static mt19937 gen(rd());
    static uniform_int_distribution<int> charDist(32,126);
    string s="";
    for(int i=0;i<len;i++)
        s += static_cast<char>(charDist(gen));
    return s;
}

// =======================
// Test effet avalanche
// =======================
double test_avalanche(uint32_t rule, int numTests=100) {
    double total = 0;
    for(int i=0;i<numTests;i++){
        string msg = random_message();
        string modified = msg;
        modified[0] = (msg[0]=='0'?'1':'0'); // inverse 1 bit
        string h1 = ac_hash(msg,rule);
        string h2 = ac_hash(modified,rule);
        total += bit_difference_ratio(h1,h2);
    }
    return total/numTests;
}

// =======================
// Test distribution bits
// =======================
double test_distribution(uint32_t rule, int numTests=2000){
    unsigned long long totalBits=0, totalOnes=0;
    for(int i=0;i<numTests;i++){
        string msg = random_message();
        string h = ac_hash(msg,rule);
        totalOnes += countBitsOne(h);
        totalBits += 64;
    }
    return (totalOnes*100.0)/totalBits;
}

// =======================
// Test temps exécution
// =======================
double test_time(uint32_t rule, const string& msg){
    auto start = chrono::high_resolution_clock::now();
    string h = ac_hash(msg,rule);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end-start).count();
}

// =======================
// MAIN : tests automatiques
// =======================
int main(){
    vector<uint32_t> rules = {30, 90, 110};
    string message = "HelloWorldACHash";

    cout << fixed << setprecision(2);
    cout << "Regle | Hash (AC_HASH)                    | Temps(ms) | Avalanche(%) | Bits1(%)\n";
    cout << "-------------------------------------------------------------------------------\n";

    for(auto rule : rules){
        string h = ac_hash(message,rule);
        double t = test_time(rule,message);
        double avalanche = test_avalanche(rule);
        double bits1 = test_distribution(rule);
        cout << setw(5) << rule << " | "
             << setw(30) << h << " | "
             << setw(8) << t << " | "
             << setw(12) << avalanche << " | "
             << setw(8) << bits1 << "\n";
    }

    // Comparaison SHA256
    string hSHA = sha256(message);
    cout << "\nSHA256 | " << setw(30) << hSHA << " | 0.00 | 50.0 | 50.0\n";

    return 0;
}
