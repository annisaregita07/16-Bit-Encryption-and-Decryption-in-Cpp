#include <iostream>
#include <string>
#include <bitset>
#include <cstdlib>
#include <iomanip>

using namespace std;

// ==========================================
//           VISUALIZATION HELPERS
// ==========================================

void drawLine() {
    cout << "+---------------------------------------------+" << endl;
}

void printRow8(string label, unsigned char val, string note = "") {
    string s = bitset<8>(val).to_string();
    string binFormatted = s.substr(0, 4) + " " + s.substr(4, 4);

    cout << "| " << left << setw(12) << label
         << ": " << binFormatted << " "
         << left << setw(19) << note << " |" << endl;
}

void printRow16(string label, unsigned short val) {
    string s = bitset<16>(val).to_string();
    string binFormatted =
        s.substr(0, 4)  + " " +
        s.substr(4, 4)  + " " +
        s.substr(8, 4)  + " " +
        s.substr(12, 4);

    cout << "| " << left << setw(12) << label
         << ": " << binFormatted << "    |" << endl;
}

// ==========================================
//           MAIN DECRYPTION PROGRAM
// ==========================================

int main() {
    string cipherStr, keyStr;

    // ---------- HEADER ----------
    cout << endl;
    drawLine();
    cout << "|             DECRYPTION TOOL                 |" << endl;
    cout << "|          (UNLOCKING THE DATA)               |" << endl;
    drawLine();
    cout << endl;

    // ---------- INPUT ----------
    cout << " [INPUT ENCRYPTED DATA]" << endl;
    cout << " > Enter 16-bit Ciphertext : ";
    cin >> cipherStr;

    if (cipherStr.length() != 16) {
        cout << "\n [!] ERROR: Input must be exactly 16 digits!" << endl;
        return 1;
    }

    cout << " > Enter 8-bit Key         : ";
    cin >> keyStr;

    if (keyStr.length() != 8) {
        cout << "\n [!] ERROR: Key must be exactly 8 digits!" << endl;
        return 1;
    }

    // Convert binary strings to numbers
    unsigned short cipherInput = strtoul(cipherStr.c_str(), nullptr, 2);
    unsigned char  key         = strtoul(keyStr.c_str(), nullptr, 2);

    // ---------- DECRYPTION PROCESS ----------
    cout << "\n [DECRYPTION LOG]" << endl;

    // STEP 1: Split Ciphertext
    unsigned char leftOriginal   = (cipherInput >> 8) & 0xFF;
    unsigned char rightEncrypted = cipherInput & 0xFF;

    drawLine();
    cout << "| STEP 1: EXTRACT DATA                        |" << endl;
    drawLine();
    printRow8("Left (Raw)", leftOriginal, "(Saved Original)");
    printRow8("Right (Lock)", rightEncrypted, "(Encrypted)");
    drawLine();

    cout << "      |\n      v" << endl;

    // STEP 2: Regenerate XOR Mask
    unsigned char tempXor = leftOriginal ^ key;
    unsigned char mask    = tempXor >> 4;

    drawLine();
    cout << "| STEP 2: REGENERATE KEY MASK                 |" << endl;
    cout << "| (Left ^ Key) >> 4                           |" << endl;
    drawLine();
    printRow8("Left Side", leftOriginal);
    printRow8("Key", key);
    printRow8("Calc. Mask", mask, "(The Unlock Key)");
    drawLine();

    cout << "      |\n      v" << endl;

    // STEP 3: Unlock Right Side
    unsigned char rightDecrypted = rightEncrypted ^ mask;

    drawLine();
    cout << "| STEP 3: UNLOCKING RIGHT SIDE                |" << endl;
    cout << "| (Encrypted Right ^ Mask)                    |" << endl;
    drawLine();
    printRow8("Encrypted", rightEncrypted);
    printRow8("Mask", mask);
    cout << "| " << string(43, '-') << " |" << endl;
    printRow8("Decrypted", rightDecrypted, "(ORIGINAL FOUND!)");
    drawLine();

    // ---------- FINAL RESULT ----------
    unsigned short plainText =
        (static_cast<unsigned short>(leftOriginal) << 8) | rightDecrypted;

    cout << endl;
    cout << " [DECRYPTION SUCCESS]" << endl;
    drawLine();
    cout << "| FINAL RECOVERED PLAINTEXT                   |" << endl;
    drawLine();

    printRow8("Left Original", leftOriginal);
    printRow8("Right Recover", rightDecrypted);
    cout << "| " << string(43, '=') << " |" << endl;
    printRow16("FULL BINARY", plainText);
    drawLine();
    cout << endl;

    return 0;
}
