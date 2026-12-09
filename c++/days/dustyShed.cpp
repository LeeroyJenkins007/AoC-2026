#include "dustyShed.hpp"

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

#include "debug.hpp"
#include "sort.hpp"

using namespace std;

void dustyShed(string filename) {
    string id;

    cout << "Day 1: Dusty Shed!" << endl;
    ifstream file(filename);

    unordered_map<int, int> freq;

    while (file >> id){
        freq[std::stoi(id)]++;
    }
    
    DBG("Read string: " << id << ":" << freq[std::stoi(id)]);

    using MapIt = decltype(freq)::const_iterator;

    vector<MapIt> sorted;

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
        DBG("{" << sorted[idx]->first << ", " << sorted[idx]->second << "}");
        total *= sorted[idx]->first;
    }
    cout << "Total: " << total << endl;

    cout << "Bottom 3: " << endl;
    total = 1;
    for (int idx = 0; idx < 3; idx++){
        DBG("{" << sorted[sortedLen - idx]->first << ", " << sorted[sortedLen - idx]->second << "}");
        total *= sorted[sortedLen - idx]->first;
    }
    cout << "Total: " << total << endl;
};