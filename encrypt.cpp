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
//              MAIN PROGRAM
// ==========================================

int main() {
    string inputStr, keyStr;

    // ---------- HEADER ----------
    cout << endl;
    drawLine();
    cout << "|               ENCRYPTION TOOL               |" << endl;
    cout << "|               (16-BIT SYSTEM)               |" << endl;
    drawLine();
    cout << endl;

    // ---------- INPUT ----------
    cout << " [INPUT DATA]" << endl;
    cout << " > Enter 16-bit Binary : ";
    cin >> inputStr;

    if (inputStr.length() != 16) {
        cout << "\n [!] ERROR: Input must be exactly 16 digits!" << endl;
        return 1;
    }

    cout << " > Enter 8-bit Key     : ";
    cin >> keyStr;

    if (keyStr.length() != 8) {
        cout << "\n [!] ERROR: Key must be exactly 8 digits!" << endl;
        return 1;
    }

    // Convert binary strings to numbers
    unsigned short input = strtoul(inputStr.c_str(), nullptr, 2);
    unsigned char key    = strtoul(keyStr.c_str(), nullptr, 2);

    // ---------- PROCESSING ----------
    cout << "\n [PROCESSING LOG]" << endl;

    // STEP 1: Split input into Left & Right
    unsigned char left  = (input >> 8) & 0xFF;
    unsigned char right = input & 0xFF;

    drawLine();
    cout << "| STEP 1: SPLIT INPUT                         |" << endl;
    drawLine();
    printRow8("Left Side", left);
    printRow8("Right Side", right);
    drawLine();

    cout << "      |\n      v" << endl;

    // STEP 2: XOR Left with Key
    unsigned char step2 = left ^ key;

    drawLine();
    cout << "| STEP 2: XOR (Left ^ Key)                    |" << endl;
    drawLine();
    printRow8("Left Side", left);
    printRow8("Key", key);
    cout << "| " << string(43, '-') << " |" << endl;
    printRow8("Result", step2);
    drawLine();

    cout << "      |\n      v" << endl;

    // STEP 3: Shift Right by 4 bits
    unsigned char step3 = step2 >> 4;

    drawLine();
    cout << "| STEP 3: SHIFT RIGHT (>> 4)                  |" << endl;
    drawLine();
    printRow8("Previous", step2);
    printRow8("Shifted", step3, "(4 bits lost)");
    drawLine();

    cout << "      |\n      v" << endl;

    // STEP 4: XOR with original Right
    unsigned char processedRight = step3 ^ right;

    drawLine();
    cout << "| STEP 4: XOR (Shifted ^ Old Right)           |" << endl;
    drawLine();
    printRow8("Shifted", step3);
    printRow8("Old Right", right);
    cout << "| " << string(43, '-') << " |" << endl;
    printRow8("New Right", processedRight);
    drawLine();

    // ---------- FINAL COMPOSITION ----------
    unsigned short cipherText =
        (static_cast<unsigned short>(left) << 8) | processedRight;

    cout << endl;
    cout << " [FINAL COMPOSITION ANALYSIS]" << endl;
    drawLine();
    cout << "| CONCEPT: [Original Left] + [New Right]      |" << endl;
    cout << "| NOTE   : Left is padded (Shift << 8)        |" << endl;
    drawLine();

    printRow8("High 8-bit", left, "(From Original Left)");
    printRow8("Low 8-bit", processedRight, "(From Step 4)");

    cout << "| " << string(43, '=') << " |" << endl;
    printRow16("FULL CIPHER", cipherText);
    drawLine();
    cout << endl;

    return 0;
}
