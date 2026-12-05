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
    //I expect there to be every character in the data so i made the biggest step order(it works even if some characters are not there)
    std::vector<char> order = {'r', 'v', 'b', 'g', 'y', 'o'};
    int counts[6] = {0}; // all letters how many times repeat

    long long int totalMoves = 0;
    auto startingPosition = 0;
    char value;

    while(input>>value){
        if(value == 'r') counts[0]++;
        else if(value == 'v') counts[1]++;
        else if(value == 'b') counts[2]++;
        else if(value == 'g') counts[3]++;
        else if(value == 'y') counts[4]++;
        else if(value == 'o') counts[5]++;
    }

    if(!input.eof()) {
        std::cout << "Issues accessing the dataSet.txt!" << std::endl;
        return 1;
    }

    //sorting of the data is needed so we get the biggest amount of steps
    std::ofstream sorting("SortedData.txt", std::ios::out | std::ios::binary);
    if (!sorting) {
        std::cout << "Error: Could not open file for writing.\n";
        return 1;
    }
    for(int j = 0; j <= 5; j++){
        for(int i = 0; i < counts[j]; i++){
            sorting.put(order[j]);
        }
    }
    sorting.close();

    std::ifstream input2("SortedData.txt");
    if(!input2){
        std::cout<<"Data file does not exist!";
        return 1;
    }

    //checking the amount of steps taken -- from task 1
    while(input2>>value){
        if(value == checkList[startingPosition]) {
            totalMoves+=6;
            continue;
        }
        while(value != checkList[startingPosition]){
            totalMoves++;
            startingPosition = (startingPosition+1) % 6;
        }
        
        /*Some testing I had to do
        std::cout<<value<<'\n';
        std::cout<<totalMoves<<'\n';
        std::cout<<startingPosition<<'\n';
        std::cout<<"-----------------\n";*/
    }
    if(!input.eof()) {
        std::cout << "Issues accessing the dataSet.txt!" << std::endl;
        return 1;
    }
    

    std::cout<<"Total biggest amount of moves for the given data are: "<< totalMoves<<std::endl;
}