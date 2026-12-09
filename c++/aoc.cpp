#include <iostream>
#include <string>
#include <array>
#include <fstream>
#include <map>
#include <tuple>
#include <unordered_map>

#include "sort.hpp"
#include "debug.hpp"
#include "dustyShed.hpp"
#include "fulminatingFarmland.hpp"
#include "foggyForest.hpp"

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
    cout << "Here in day 4" << endl;

    unsigned int totalInstructions = 0, windowSize = 0, instructionCount = 0;
    size_t barcodeLen;
    char c;
    unordered_map<char, int> uniqueChars;
    vector<char> window;
    bool fail = true;

    string barcode;
    ifstream file(filename);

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
    cout << "Total Instructions: " << totalInstructions << endl;
}

int main() {
    unsigned char day;

    std::cout << "Hello, welcome to Advent of Code 2026!\n";
    std::cout << "Press Q to quit.\n";
    std::cout << "Please select which day...\n";

    std::cin >> day;
    
    std::cout << "You selected: " << day << std::endl;

    while(day != 'Q'){
    
        //turn into pointer table, or even a computed goto that would be cool
        switch(day) {
            case '1':
                dustyShed("../data/IDs.txt");
                break;
            case '2':
                fulminatingFarmland("../data/robotInstructions.txt");
                //fulminatingFarmland("../data/test/testDay2.txt");
                break;
            case '3':
                foggyForest("../data/forrest.txt");
                //foggyForest("../data/test/testForrest2.txt");
                //foggyForest("../data/test/testForrestRotated.txt");
                break;
            case '4':
                perilousPier("../data/barcodes.txt", true);
                //perilousPier("../data/test/testBarcode.txt");
                //perilousPier("../data/test/testSingleBarcode.txt", true);
                break;
        }

    std::cout << "Please select another day, or select Q to quit.\n";
    std::cin >> day;

    }

    return 0;
}