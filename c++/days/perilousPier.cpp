#include "perilousPier.hpp"

#include <unordered_map>
#include <chrono>

using namespace std;

bool scan(const string barcode, vector<char>& window, int offset){
    DBG("[SCAN] Begin...");
    char c, wc;
    bool passed = true;
    for(int idx = offset; idx < (int)barcode.length() && idx-offset < window.size(); idx++){
        c = barcode[idx];
        int wi = idx - offset;
        DBG("idx: " << idx << "\tbarcode.length(): " << barcode.length() << "\tidx-offset: " << idx-offset << "window.size(): " << window.size());
        wc = window[wi];
        DBG("[SCAN] c: " << c << "\twc: " << wc);
        if(wc != c){
            DBG("[SCAN] Not Maching");
            // if there is a free spot in the window to accomodate the char
            if(c != '?' && wc == '?'){
                DBG("Added: " << c << " to the window.");
                window[wi] = c;
            }else if(c != '?' && wc != '?'){
                DBG("[SCAN] Hard fail!");
                passed = false;
                break;
            }

        }else{
            DBG("[SCAN] Matched");
        }
    }

    return passed;
}

void perilousPier(string filename, bool part2) {
    cout << "Day 4: Perilous Pier" << endl;

    unsigned int totalInstructions = 0, windowSize = 0, instructionCount = 0;
    size_t barcodeLen;
    char c;
    unordered_map<char, int> uniqueChars;
    vector<char> window;
    bool fail = true;

    string barcode;
    ifstream file(filename);

    auto start = std::chrono::high_resolution_clock::now();

    while(file >> barcode){
        if(part2){
            string additional;
            while(file >> additional){
                barcode.append(additional);
            }
            DBG("Part 2: Full string = " << barcode);
        }
        //reset everything
        instructionCount = 0;
        fail = true;
        window.clear();
        uniqueChars.clear();
        barcodeLen = barcode.length();


        for(int idx = 0; idx <barcodeLen; idx++){
            c = barcode[idx];
            if(c != '?')
                uniqueChars[c]++;
        }
        windowSize = uniqueChars.size();
        DBG("Window Start: " << windowSize);
        if(windowSize == 0){
            instructionCount++;
            window.push_back('?');
        }else{
            instructionCount = windowSize;
            DBG("IC: " << instructionCount);
            window.insert(window.end(), instructionCount, '?');
            while(fail){

                for(int step = 0; step <= int(barcodeLen / instructionCount); step++){
                    DBG("Step: " << step << "\t Num steps: " << int(barcodeLen / instructionCount));
                    fail = !scan(barcode, window, step*instructionCount);
                    if(fail){
                        instructionCount++;
                        break;
                    }
                }

                
                DBG("IC: " << instructionCount);
                window.clear();
                window.insert(window.end(), instructionCount, '?');
                //window.push_back('?');
            }
        }

        DBG("Barcode: " << barcode << " needs a minimum of " << instructionCount << " instructions.");
        totalInstructions += instructionCount;
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    cout << "Completed in: " << ms.count() << " ms\n";
    cout << "Total Instructions: " << totalInstructions << endl;
}
