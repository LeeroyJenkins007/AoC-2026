#include "fulminatingFarmland.hpp"

#include <array>
#include <unordered_map>
#include <vector>

using namespace std;

void fulminatingFarmland(string filename) {
    cout << "Day 2: Fulminating Farmland!" << endl;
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

    DBG(instructions);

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

    DBG("Frequencies: ");
    for (auto it = freqencies.begin(); it != freqencies.end(); it++){
        DBG("{" << it->first << ", " << it->second << "}");
    }

    std::vector<char> priority = {'r', 'v', 'b', 'g', 'y', 'o'};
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
        DBG("{step: " << maxSteps << ", mult: " << stepMult << "}, ");
    }

    cout << "Max possible steps: " << maxSteps << endl;
}