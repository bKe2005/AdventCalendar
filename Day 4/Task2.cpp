#include <iostream>
#include <string>
#include <vector>
#include <fstream>

/*
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
rgbrgbrgbr


red, orange, yellow, green, blue, violet

the idea:
    go thru the line, and keep them in a separate vector, untill ve get to a value that matches the first?
    if it does, we check the next values, if they all match the vector, the vector is the shortest route
    what about the ??, we could go with each value and find the shortest with each, we could also try to change
    the ?? with 
*/

int fixTheBarcodes(std::string line) {
    std::vector<char> values = {'r', 'o', 'y', 'g', 'b', 'v'};
    if (line.empty()) return 1;

    for(int i = 1; i <= line.size(); i++){
        std::vector<char> repeating(line.begin(), line.begin() + i);
        bool matched = true;

        for(int j = i; j < line.size(); j++){
            int pos = j % i;
            if(line[j] == '?')continue;
            if(repeating[pos] == '?') repeating[pos] = line[j];
            else if(repeating[pos] != line[j]){
                matched = false;
                break;
            } 
        }
        if(matched){
            return repeating.size();
        }

    }
    return 0;
}

int main() {
    std::ifstream input("Data.txt");
    if(!input){
        std::cout<<"Data file does not exist!";
        return 1;
    }

    std::string line1, oneLine;
    int sumOfMoves = 0;

    while(std::getline(input, line1)){
        oneLine += line1;
        //std::cout<<line1<<std::endl;
    }
    sumOfMoves += fixTheBarcodes(oneLine);


    std::cout<<"Moves it takes to fix the barcodes are: "<< sumOfMoves << '\n';
}