/**
 * CEF350 - Mini Project
 * Task 1: Secure Messaging System (XOR Encryption)
 * 
 * Description:
 *   Simulates a simple secure messaging system where:
 *   - Sender encrypts a plaintext message using XOR with a key
 *   - Encrypted ciphertext is "transmitted"
 *   - Receiver decrypts using the same key (XOR is symmetric)
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

// ─────────────────────────────────────────────
//  XOR Encryption / Decryption
//  XOR is its own inverse: E(E(m, k), k) = m
// ─────────────────────────────────────────────
string xorCipher(const string& text, const string& key) {
    string result = text;
    size_t keyLen = key.length();

    for (size_t i = 0; i < text.length(); i++) {
        result[i] = text[i] ^ key[i % keyLen];
    }
    return result;
}

// Convert raw bytes to hex string for display
string toHex(const string& data) {
    ostringstream oss;
    for (unsigned char c : data) {
        oss << hex << setw(2) << setfill('0') << (int)c << " ";
    }
    return oss.str();
}

// ─────────────────────────────────────────────
//  Main – Simulates Sender/Receiver exchange
// ─────────────────────────────────────────────
int main() {
    cout << "========================================" << endl;
    cout << "   CEF350 - Secure Messaging System     " << endl;
    cout << "     Encryption: XOR Cipher             " << endl;
    cout << "========================================" << endl;

    // Step 1: Input message
    string plaintext, key;

    cout << "\n[SENDER] Enter message: ";
    getline(cin, plaintext);

    cout << "[SENDER] Enter encryption key: ";
    getline(cin, key);

    if (key.empty()) {
        cerr << "Error: Key cannot be empty." << endl;
        return 1;
    }

    // Step 2: Encrypt
    string ciphertext = xorCipher(plaintext, key);

    // Step 3: Display ciphertext
    cout << "\n--- Transmission ---" << endl;
    cout << "[SENDER]   Plaintext  : " << plaintext << endl;
    cout << "[SENDER]   Key        : " << key << endl;
    cout << "[SENDER]   Ciphertext (hex): " << toHex(ciphertext) << endl;
    cout << "\n[...] Message sent over channel..." << endl;

    // Step 4: Decrypt and verify
    string decrypted = xorCipher(ciphertext, key);

    cout << "\n--- Reception ---" << endl;
    cout << "[RECEIVER] Decrypted  : " << decrypted << endl;

    if (decrypted == plaintext) {
        cout << "[RECEIVER] Verification: SUCCESS - Message integrity confirmed." << endl;
    } else {
        cout << "[RECEIVER] Verification: FAILED - Message may be corrupted." << endl;
    }

    cout << "========================================" << endl;
    return 0;
}