#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

void CheckingCountMost(int &a, int &b, int &c, int &av, int &bv, int &cv, int temp, int tempv){
    if(temp > a){
        c = b;
        b = a;
        a = temp;
        cv = bv;
        bv = av;
        av = tempv;
    }
    else if(temp > b){
        c = b;
        b = temp;
        cv = bv;
        bv = tempv;
    }
    else if(temp > c){
        c = temp;
        cv = tempv;
    }
}


int main() {
    std::ifstream input("data.txt");
    if(!input){
        std::cout<<"Data file does not exist!";
        return 1;
    }

    std::vector<int> dataSet;
    int value;

    while(input>>value){
        input.ignore(10000, '\n');
        dataSet.push_back(value);
    }
    if(!input.eof()) {
        std::cout << "Issues accessing the dataSet.txt!" << std::endl;
        return 1;
    }

    std::sort(dataSet.begin(), dataSet.end());

    int mostRepeating = 0, mostRepeatingValue = 0;
    int secondMostRepeating = 0, secondMostRepeatingValue = 0;
    int thirdMostRepeating = 0, thirdMostRepeatingValue = 0;
    int tempRepeating = 0;


    
    for(int i = 0; i < dataSet.size(); i++){
        if(i == 0){
            tempRepeating++;
            continue;
        }
        if(dataSet[i] != dataSet[i-1]){
            CheckingCountMost(mostRepeating, secondMostRepeating, thirdMostRepeating, mostRepeatingValue,
            secondMostRepeatingValue, thirdMostRepeatingValue, tempRepeating, dataSet[i-1]);
            tempRepeating = 0;
        }
        tempRepeating++;
    }

    // to write all the numbers from the set
    //for(int i = 0; i < dataSet.size(); i++){
    //    std::cout<<dataSet[i]<<' ';
    //}

    std::cout<<std::endl;
    std::cout<<std::endl<<"Most repeating value is: "<<mostRepeatingValue<<", and it repeats "<<mostRepeating<<" times";
    std::cout<<std::endl<<"Second most repeating value is: "<<secondMostRepeatingValue<<", and it repeats "<<secondMostRepeating<<" times";
    std::cout<<std::endl<<"Third most repeating value is: "<<thirdMostRepeatingValue<<", and it repeats "<<thirdMostRepeating<< " times";

    std::cout<<std::endl<<std::endl<<"All three multiplied are: "<< mostRepeatingValue*secondMostRepeatingValue*thirdMostRepeatingValue<< '\n';
}