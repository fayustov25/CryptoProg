#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>
#include <cryptopp/files.h>

using namespace std;
using namespace CryptoPP;

SecByteBlock getKey(const string& password) {
    SecByteBlock key(AES::MAX_KEYLENGTH);
    SHA256 hash;
    hash.CalculateDigest(key, reinterpret_cast<const byte*>(password.data()), password.size());
    return key;
}

void encryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key = getKey(password);
    AutoSeededRandomPool prng;
    SecByteBlock iv(AES::BLOCKSIZE);
    prng.GenerateBlock(iv, iv.size());

    ifstream fin(inFile, ios::binary);
    ofstream fout(outFile, ios::binary);
    if (!fin) throw runtime_error("Input file not found");

    fout.write(reinterpret_cast<const char*>(iv.BytePtr()), iv.size());

    CBC_Mode<AES>::Encryption e;
    e.SetKeyWithIV(key, key.size(), iv);

    FileSource fs(fin, true, new StreamTransformationFilter(e, new FileSink(fout)));
    cout << "Encrypted successfully -> " << outFile << endl;
}

void decryptFile(const string& inFile, const string& outFile, const string& password) {
    SecByteBlock key = getKey(password);
    SecByteBlock iv(AES::BLOCKSIZE);

    ifstream fin(inFile, ios::binary);
    ofstream fout(outFile, ios::binary);
    if (!fin) throw runtime_error("Input file not found");

    fin.read(reinterpret_cast<char*>(iv.BytePtr()), iv.size());
    if (fin.gcount() != static_cast<streamsize>(iv.size())) {
        throw runtime_error("Invalid encrypted file (missing IV)");
    }

    CBC_Mode<AES>::Decryption d;
    d.SetKeyWithIV(key, key.size(), iv);

    FileSource fs(fin, true, new StreamTransformationFilter(d, new FileSink(fout)));
    cout << "Decrypted successfully -> " << outFile << endl;
}

int main() {
    cout << "--- Программа шифрования AES-CBC ---\n";
    cout << "1. Зашифровать файл\n";
    cout << "2. Расшифровать файл\n";
    cout << "Выберите режим (1 или 2): ";

    int mode;
    if (!(cin >> mode)) return 1;
    cin.ignore();

    string inFile, outFile, password;
    cout << "Введите имя входного файла: ";
    getline(cin, inFile);
    cout << "Введите имя выходного файла: ";
    getline(cin, outFile);
    cout << "Введите пароль (ключ): ";
    getline(cin, password);

    try {
        if (mode == 1) {
            encryptFile(inFile, outFile, password);
        } else if (mode == 2) {
            decryptFile(inFile, outFile, password);
        } else {
            cerr << "Неверный режим\n";
            return 1;
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
