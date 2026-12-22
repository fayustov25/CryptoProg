#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/files.h>
#include <cryptopp/hex.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>\n";
        return 1;
    }

    std::string result;
    try {
        CryptoPP::SHA256 hash;
        CryptoPP::FileSource(
            argv[1],
            true,
            new CryptoPP::HashFilter(
                hash,
                new CryptoPP::HexEncoder(new CryptoPP::StringSink(result))
            )
        );
        std::cout << "SHA-256: " << result << "\n";
    } catch (const CryptoPP::Exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
