#include "Lz78.h"
#include <sstream>
#include <iostream>

using namespace std;

string compressLZSS(const string& input) {
   stringstream compressedStream;
    int windowSize = 1024;  
    int maxLength = 18;     

    int i = 0;
    while (i < input.size()) {
        int bestOffset = 0, bestLength = 0;

       
        for (int j = max(0, i - windowSize); j < i; ++j) {
            int length = 0;
            while (length < maxLength && i + length < input.size() && input[j + length] == input[i + length]) {
                ++length;
            }

            if (length > bestLength) {
                bestOffset = i - j;
                bestLength = length;
            }
        }


        int tupleSize = 2 + to_string(bestOffset).size() + to_string(bestLength).size(); 
        if (bestLength >= 3 && tupleSize < bestLength) {
            compressedStream << "(" << bestOffset << "," << bestLength << ")";
            i += bestLength;
        }
        else {
            compressedStream << input[i];
            ++i;
        }
    }

    return compressedStream.str();
}

    string decompressLZSS(const string& compressed) {
       stringstream decompressedStream;
       int i = 0;

    while (i < compressed.size()) {
        if (compressed[i] == '(') {
            int offset = 0, length = 0;
            ++i;
            while (compressed[i] != ',') {
                offset = offset * 10 + (compressed[i] - '0');
                ++i;
            }
            ++i; 
            while (compressed[i] != ')') {
                length = length * 10 + (compressed[i] - '0');
                ++i;
            }
            ++i;

            int start = decompressedStream.str().size() - offset;
            for (int j = 0; j < length; ++j) {
                decompressedStream << decompressedStream.str()[start + j];
            }
        }
        else {
            decompressedStream << compressed[i];
            ++i;
        }
    }

    return decompressedStream.str();
}