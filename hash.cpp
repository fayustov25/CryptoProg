#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/files.h>
#include <cryptopp/hex.h>

using namespace std;
using namespace CryptoPP;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }

    string filename = argv[1];
    string result;

    try {
        SHA256 hash;
        FileSource fs(
            filename.c_str(),
            true,
            new HashFilter(hash, new HexEncoder(new StringSink(result)))
        );
        cout << "SHA-256: " << result << endl;
    } catch (const Exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
