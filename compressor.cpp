#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string text;
    cout << "=== C++ Text File Compression & Decompression Tool ===\n";
    cout << "Enter any sentence to compress: ";
    getline(cin, text);

    // Handle empty input safely
    if (text.empty()) {
        cout << "No text entered. Exiting program.\n";
        return 0;
    }

    // PART 1: Count frequency of each ASCII character (0 to 255)
    int count[256] = {0};
    for (int i = 0; i < text.length(); i++) {
        int asciiVal = (unsigned char)text[i];
        count[asciiVal] = count[asciiVal] + 1;
    }

    // PART 2: Collect unique characters and their frequencies
    char letters[256];
    int freq[256];
    int total = 0;

    for (int j = 0; j < 256; j++) {
        if (count[j] > 0) {
            letters[total] = (char)j;
            freq[total] = count[j];
            total++;
        }
    }

    // PART 3: Sort characters from highest frequency to lowest (Bubble Sort)
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (freq[j] < freq[j + 1]) {
                // Swap frequencies
                int tempFreq = freq[j];
                freq[j] = freq[j + 1];
                freq[j + 1] = tempFreq;

                // Swap corresponding characters
                char tempChar = letters[j];
                letters[j] = letters[j + 1];
                letters[j + 1] = tempChar;
            }
        }
    }

    // PART 4: Assign prefix-free binary codes (0, 10, 110, 1110...)
    string codeBox[256];
    string ones = "";

    if (total == 1) {
        // Special case if the user enters only one repeated character (e.g., "aaaa")
        codeBox[(unsigned char)letters[0]] = "0";
    } else {
        for (int i = 0; i < total; i++) {
            if (i == total - 1) {
                codeBox[(unsigned char)letters[i]] = ones;
            } else {
                codeBox[(unsigned char)letters[i]] = ones + "0";
            }
            ones = ones + "1";
        }
    }

    // PART 5: Compress text and save binary code to 'compressed.txt'
    string compressedText = "";
    for (int i = 0; i < text.length(); i++) {
        compressedText = compressedText + codeBox[(unsigned char)text[i]];
    }

    ofstream outFile("compressed.txt");
    outFile << compressedText;
    outFile.close();

    // Calculate compression statistics
    int originalBits = text.length() * 8;
    int compressedBits = compressedText.length();
    int savedPercent = ((originalBits - compressedBits) * 100) / originalBits;

    cout << "\n--- Compression Summary ---\n";
    cout << "Original Size   : " << originalBits << " bits\n";
    cout << "Compressed Size : " << compressedBits << " bits\n";
    cout << "Space Saved     : " << savedPercent << "%\n";
    cout << "Saved File      : compressed.txt\n";

    // PART 6: Read 'compressed.txt' and recover original message (Decompression)
    ifstream inFile("compressed.txt");
    string fileBits;
    inFile >> fileBits;
    inFile.close();

    string originalBack = "";
    int countOnes = 0;

    if (total == 1) {
        for (int i = 0; i < fileBits.length(); i++) {
            originalBack = originalBack + letters[0];
        }
    } else {
        for (int i = 0; i < fileBits.length(); i++) {
            if (fileBits[i] == '1') {
                countOnes++;
                if (countOnes == total - 1) {
                    originalBack = originalBack + letters[total - 1];
                    countOnes = 0;
                }
            } else {
                originalBack = originalBack + letters[countOnes];
                countOnes = 0;
            }
        }
    }

    cout << "\n--- Decompression Summary ---\n";
    cout << "Recovered Text  : " << originalBack << "\n";

    return 0;
}
