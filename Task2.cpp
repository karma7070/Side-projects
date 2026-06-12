/**
 * CEF350 - Mini Project
 * Task 2: AES Implementation using OpenSSL
 *
 * Description:
 *   Simulates a secure Client-Server communication where:
 *   - A random 256-bit AES key and IV are generated (key generation)
 *   - Key exchange is simulated (printed as hex, representing out-of-band transfer)
 *   - Client encrypts a message using AES-256-CBC
 *   - Server decrypts the received ciphertext
 *
 * Compile: g++ task2_aes_openssl.cpp -o task2_aes -lssl -lcrypto
 */

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>

#include <openssl/aes.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>

using namespace std;

// ─────────────────────────────────────────────
//  Utility: Convert bytes to hex string
// ─────────────────────────────────────────────
string bytesToHex(const unsigned char* data, size_t len) {
    ostringstream oss;
    for (size_t i = 0; i < len; i++)
        oss << hex << setw(2) << setfill('0') << (int)data[i];
    return oss.str();
}

// ─────────────────────────────────────────────
//  AES-256-CBC Encryption
// ─────────────────────────────────────────────
vector<unsigned char> aesEncrypt(const string& plaintext,
                                  const unsigned char* key,
                                  const unsigned char* iv) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    vector<unsigned char> ciphertext(plaintext.size() + AES_BLOCK_SIZE);
    int len = 0, cipherLen = 0;

    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv);
    EVP_EncryptUpdate(ctx, ciphertext.data(), &len,
                      reinterpret_cast<const unsigned char*>(plaintext.c_str()),
                      (int)plaintext.size());
    cipherLen = len;
    EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len);
    cipherLen += len;

    EVP_CIPHER_CTX_free(ctx);
    ciphertext.resize(cipherLen);
    return ciphertext;
}

// ─────────────────────────────────────────────
//  AES-256-CBC Decryption
// ─────────────────────────────────────────────
string aesDecrypt(const vector<unsigned char>& ciphertext,
                  const unsigned char* key,
                  const unsigned char* iv) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    vector<unsigned char> plaintext(ciphertext.size());
    int len = 0, plainLen = 0;

    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv);
    EVP_DecryptUpdate(ctx, plaintext.data(), &len, ciphertext.data(), (int)ciphertext.size());
    plainLen = len;
    EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len);
    plainLen += len;

    EVP_CIPHER_CTX_free(ctx);
    return string(reinterpret_cast<char*>(plaintext.data()), plainLen);
}

// ─────────────────────────────────────────────
//  Main – Simulates Client/Server AES exchange
// ─────────────────────────────────────────────
int main() {
    cout << "========================================" << endl;
    cout << "   CEF350 - AES Secure Communication   " << endl;
    cout << "     Client Encrypts | Server Decrypts  " << endl;
    cout << "========================================" << endl;

    // ── Key Generation ──────────────────────
    unsigned char key[32]; // AES-256: 256-bit key
    unsigned char iv[16];  // AES block size: 128-bit IV

    if (!RAND_bytes(key, sizeof(key)) || !RAND_bytes(iv, sizeof(iv))) {
        cerr << "Error: Random key/IV generation failed." << endl;
        return 1;
    }

    cout << "\n[KEY GENERATION]" << endl;
    cout << "  AES-256 Key (hex) : " << bytesToHex(key, sizeof(key)) << endl;
    cout << "  IV          (hex) : " << bytesToHex(iv,  sizeof(iv))  << endl;

    // ── Key Exchange Simulation ──────────────
    cout << "\n[KEY EXCHANGE SIMULATION]" << endl;
    cout << "  >> Client securely shares key and IV with Server" << endl;
    cout << "     (In production: exchanged via Diffie-Hellman or RSA)" << endl;

    // ── Client: Encrypt ──────────────────────
    string message;
    cout << "\n[CLIENT] Enter message to send: ";
    getline(cin, message);

    vector<unsigned char> ciphertext = aesEncrypt(message, key, iv);

    cout << "\n[CLIENT - ENCRYPTION]" << endl;
    cout << "  Plaintext  : " << message << endl;
    cout << "  Ciphertext : " << bytesToHex(ciphertext.data(), ciphertext.size()) << endl;
    cout << "\n  [...] Encrypted message transmitted to server..." << endl;

    // ── Server: Decrypt ──────────────────────
    string decrypted = aesDecrypt(ciphertext, key, iv);

    cout << "\n[SERVER - DECRYPTION]" << endl;
    cout << "  Decrypted  : " << decrypted << endl;

    if (decrypted == message) {
        cout << "  Status     : SUCCESS - Message received and verified." << endl;
    } else {
        cout << "  Status     : FAILED - Decryption mismatch." << endl;
    }

    cout << "========================================" << endl;
    return 0;
}