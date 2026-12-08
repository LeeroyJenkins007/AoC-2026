#include <iostream>
#include <string>
#include <array>
#include <fstream>
#include <map>
#include <tuple>
#include <unordered_map>

#include "sort.hpp"

using namespace std;

void dustyShed(string filename) {
    string id;

    cout << "Here in day 1" << endl;
    ifstream file(filename);

    unordered_map<int, int> freq;

    while (file >> id){
        freq[std::stoi(id)]++;
    }
    
    cout << "Read string: " << id << ":" << freq[std::stoi(id)] << endl;

    using MapIt = decltype(freq)::const_iterator;

    std::vector<MapIt> sorted;

    for (auto it = freq.cbegin(); it != freq.cend(); ++it){
        sorted.push_back(it);
    }

    mergeSort(sorted.begin(), sorted.end(),
        [](const MapIt& a, const MapIt& b) {
            return a->second > b->second;
        }
    );

    cout << "Top 3: " << endl;
    int sortedLen = sorted.size() - 1;
    int total = 1;
    for (int idx = 0; idx < 3; idx++){
        cout << "{" << sorted[idx]->first << ", " << sorted[idx]->second << "}" << endl;
        total *= sorted[idx]->first;
    }
    cout << "Total: " << total << endl;

    cout << "Bottom 3: " << endl;
    total = 1;
    for (int idx = 0; idx < 3; idx++){
        cout << "{" << sorted[sortedLen - idx]->first << ", " << sorted[sortedLen - idx]->second << "}" << endl;
        total *= sorted[sortedLen - idx]->first;
    }
    cout << "Total: " << total << endl;
}

void fulminatingFarmland(string filename) {
    cout << "Here in day 2" << endl;
    constexpr int N = 6;

    constexpr array<int, 256> indices = []{
        array<int, 256> result{};

        result['r'] = 0;
        result['o'] = 1;
        result['y'] = 2;
        result['g'] = 3;
        result['b'] = 4;
        result['v'] = 5;
        
        return result;
    }();

    ifstream file(filename);

    string instructions;
    file >> instructions;
    file.close();

    cout << instructions << endl;

    char next;
    char current = 'r';

    unordered_map<char, int> freqencies; 

    int step = 0;
    for(int i = 0; i < instructions.length(); i++){

        next = instructions[i];
        freqencies[next]++;

        step += ((indices[next] - indices[current] - 1 + N) % N) + 1;

        current = next;
    }

    cout << "Total Steps: " << step << endl;

    int maxSteps = 0;

    cout << "Frequencies: " << endl;
    for (auto it = freqencies.begin(); it != freqencies.end(); it++){
        cout << "{" << it->first << ", " << it->second << "}" << endl;
    }

    std::vector<char> priority = {'r', 'v', 'b', 'g', 'y', 'o'};
    int newSteps = 0;
    int stepMult = 6;
    for(auto it = priority.begin(); it != priority.end(); it++){
        if(it == priority.begin() && freqencies[*it] > 0){
            maxSteps += 6 * freqencies[*it];
        }else if(freqencies[*it] > 0){
            --stepMult;
            maxSteps += stepMult + (6 * (freqencies[*it]-1));
            stepMult = 6;
        }else{
            --stepMult;
        }
        //cout << "{step: " << maxSteps << ", mult: " << stepMult << "}, ";
    }

    cout << "Max possible steps: " << maxSteps << endl;
}

unsigned int flatSquares(size_t row, size_t col, int n, int m, const vector<string>& forrest){
    unsigned int squares = 0;
    int dist = 0;
    if(forrest[row][col] == '#' && col != n-1){
        //cout << "Flat anchor at: [" << col << ", " << row << "]" << endl;
        for(size_t nextTree = 1; nextTree < n-col; nextTree++){
            if(forrest[row][col+nextTree] == '#'){
                dist = nextTree; //purely more readable
                if(row+dist < m && forrest[row+dist][col] == '#' && forrest[row+dist][col+dist] == '#'){
                    squares++;
                }
            }
        }
        //cout << "Found " << squares << " squares!" << endl;
    }
    return squares;
}

unsigned int geometricSquares(size_t row, size_t col, int n, int m, const vector<string>& forrest){
    unsigned int squares = 0;
    tuple<int, int> u, v;
    tuple<size_t, size_t> A, B, C, D;

    int b_x, b_y, c_x, c_y, d_x, d_y;

    if(forrest[row][col] == '#' && col != n-1){

        A = std::make_tuple(col, row);
        //cout << "Anchor at: [" << std::get<0>(A) << ", " << std::get<1>(A) << "]" << endl;

        for(size_t deltaY = 0; deltaY < m-row; deltaY++){
            for(size_t deltaX = 1; deltaX < n-col; deltaX++){
                if(forrest[row+deltaY][col+deltaX] == '#'){
                    //Found a B
                    u = std::make_tuple(deltaX, deltaY);
                    B = std::make_tuple(col + std::get<0>(u), row + std::get<1>(u));
                    b_x = std::get<0>(B);
                    b_y = std::get<1>(B);
                    //cout << "B at: [" << b_x << ", " << b_y << "]" << endl;
                    //cout << "Sanity Check, B is a " << forrest[b_y][b_x] << endl;

                    //derive C & D
                    v = std::make_tuple(-deltaY, deltaX);
                    C = std::make_tuple(col + std::get<0>(v), row + std::get<1>(v));
                    c_x = std::get<0>(C);
                    c_y = std::get<1>(C);
                    //cout << "c_y: " << c_y << " m: " << m << endl;
                    if(c_x < 0 || c_x > col || c_y >= m || c_y <= row || forrest[c_y][c_x] == '.')
                        continue;
                    //cout << "C at: [" << c_x << ", " << c_y << "]" << endl;
                    //cout << "Sanity Check, C is a " << forrest[c_y][c_x] << endl;

                    D = std::make_tuple(col + std::get<0>(u) + std::get<0>(v), row + std::get<1>(u) + std::get<1>(v));
                    d_x = std::get<0>(D);
                    d_y = std::get<1>(D);
                    if(d_x < 0 || d_x >= n || d_y < b_y || d_y >= m || forrest[d_y][d_x] == '.')
                        continue;
                    //cout << "D at: [" << d_x << ", " << d_y << "]" << endl;
                    //cout << "Sanity Check, D is a " << forrest[d_y][d_x] << endl;

                    squares++;
                }
            }
        }
        //cout << "Found " << squares << " squares!" << endl;
    }
    return squares;
}

void foggyForest(string filename) {
    std::vector<string> forrest;
    std::ifstream file(filename);

    int n = 0, m = 0;
    string treeRow;
    while (file >> treeRow){
        if(n == 0 && m == 0){
            n = treeRow.size();
        }
        forrest.push_back(treeRow);
        m++;
    }

    cout << "Size of Forrest: " << m << " x " << n << endl;

    size_t dist = 0;
    unsigned int treeSquares = 0;

    /*
    //For preservation sake, but not double running things, this was a part 1 only code
    for(size_t row = 0; row < m; row++){
        for(size_t col = 0; col < n; col++){
            if(forrest[row][col] == '#' && col != n-1){
                for(size_t nextTree = 1; nextTree < n-col; nextTree++){
                    if(forrest[row][col+nextTree] == '#'){
                        dist = nextTree; //purely more readable
                        if(row+dist < m && forrest[row+dist][col] == '#' && forrest[row+dist][col+dist] == '#'){
                            treeSquares++;
                        }
                    }
                }
            }
        }
    }
    */

    for(size_t row = 0; row < m-1; row++){
        for(size_t col = 0; col < n-1; col++){
            if(col == 0){
                treeSquares += flatSquares(row, col, n, m, forrest);
                continue;
            }
            treeSquares += geometricSquares(row, col, n, m, forrest);
        }
    }

    cout << "Number of Tree Squares: " << treeSquares << endl;
}

bool scan(const string barcode, vector<char>& window, int offset){
    //cout << "[SCAN] Begin..." << endl;
    char c, wc;
    bool passed = true;
    for(int idx = offset; idx < (int)barcode.length() && idx-offset < window.size(); idx++){
        c = barcode[idx];
        int wi = idx - offset;

        wc = window[wi];
        //cout << "[SCAN] c: " << c << "\twc: " << wc << endl;
        if(wc != c){
            //cout << "[SCAN] Not Maching" << endl;
            // if there is a free spot in the window to accomodate the char
            if(c != '?' && wc == '?'){
                //cout << "Added: " << c << " to the window." << endl;
                window[wi] = c;
            }else if(c != '?' && wc != '?'){
                //cout << "[SCAN] Hard fail!" << endl;
                passed = false;
                break;
            }

        }else{
            //cout << "[SCAN] Matched" << endl;
        }
    }

    return passed;
}

void perilousPier(string filename) {
    cout << "Here in day 4" << endl;

    unsigned int totalInstructions = 0, windowSize = 0, instructionCount = 0;
    size_t barcodeLen;
    char c;
    unordered_map<char, int> uniqueChars;
    vector<char> window;
    bool fail = true;

    string barcode;
    ifstream file(filename);
    ofstream outputFile("outBarcodes.txt");

    while(file >> barcode){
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
        //cout << "Window Start: " << windowSize << endl;
        if(windowSize == 0){
            instructionCount++;
            window.push_back('?');
        }else{
            instructionCount = windowSize;
            //cout << "IC: " << instructionCount << endl;
            window.insert(window.end(), 3, '?');
            while(fail){

                for(int step = 0; step <= int(barcodeLen / instructionCount); step++){
                    //cout << "Step: " << step << "\t Num steps: " << int(barcodeLen / instructionCount) << endl;
                    fail = !scan(barcode, window, step*instructionCount);
                    if(fail){
                        instructionCount++;
                        break;
                    }
                }

                
                //cout << "IC: " << instructionCount << endl;
                window.push_back('?');
            }
        }

        //cout << "Barcode: " << barcode << " needs a minimum of " << instructionCount << " instructions." << endl;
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
                perilousPier("../data/barcodes.txt");
                //perilousPier("../data/test/testBarcode.txt");
                break;
        }

    std::cout << "Please select another day, or select Q to quit.\n";
    std::cin >> day;

    }

    return 0;
}