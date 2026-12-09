#include <iostream>
#include <string>
#include <array>
#include <fstream>
#include <map>
#include <tuple>
#include <unordered_map>

#include "sort.hpp"
#include "debug.hpp"
//day 1
#include "dustyShed.hpp"
//day 2
#include "fulminatingFarmland.hpp"
//day 3
#include "foggyForest.hpp"
//day 4
#include "perilousPier.hpp"
//day 5
#include "rhythmicFactory.hpp"

using namespace std;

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
            case '5':
                //rhythmicFactory("../data/microwaveButtons.txt");
                rhythmicFactory("../data/test/testMicrowaveButtons.txt");
                break;
        }

    std::cout << "Please select another day, or select Q to quit.\n";
    std::cin >> day;

    }

    return 0;
}