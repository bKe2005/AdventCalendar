#include <iostream>
#include <fstream>
#include <vector>

int main() {
    std::ifstream input("Data.txt");
    if(!input){
        std::cout<<"Data file does not exist!";
        return 1;
    }

    std::vector<char> checkList = {'r', 'o', 'y', 'g', 'b', 'v'};
    long long int totalMoves = 0;
    auto startingPosition = 0;
    char value;
    
    while(input>>value){
        if(value == checkList[startingPosition]) {
            totalMoves+=6;
            continue;
        }
        //we will put the checking of the number of the moves
        while(value != checkList[startingPosition]){
            totalMoves++;
            startingPosition = (startingPosition+1) % 6;
        }

        /*
        Some testing I had to do
        std::cout<<value<<'\n';
        std::cout<<totalMoves<<'\n';
        std::cout<<startingPosition<<'\n';
        std::cout<<"-----------------\n";*/

    }
    if(!input.eof()) {
        std::cout << "Issues accessing the dataSet.txt!" << std::endl;
        return 1;
    }

    std::cout<<"Total moves for the given data are: "<< totalMoves<<std::endl;

}