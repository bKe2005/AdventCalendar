#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

void CheckingCountLeast(int &a, int &b, int &c, int &av, int &bv, int &cv, int temp, int tempv){
    if(temp < a){
        c = b;
        b = a;
        a = temp;
        cv = bv;
        bv = av;
        av = tempv;
    }
    else if(temp < b){
        c = b;
        b = temp;
        cv = bv;
        bv = tempv;
    }
    else if(temp < c){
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

    int leastRepeating = dataSet.size();
    int secondleastRepeating = dataSet.size();
    int thirdleastRepeating = dataSet.size();
    int leastRepeatingValue = 0;
    int secondleastRepeatingValue = 0;
    int thirdleastRepeatingValue = 0;
    int tempRepeating = 0;


    
    for(int i = 0; i < dataSet.size(); i++){
        if(i == 0){
            tempRepeating++;
            continue;
        }
        if(dataSet[i] != dataSet[i-1]){
            CheckingCountLeast(leastRepeating, secondleastRepeating, thirdleastRepeating, leastRepeatingValue, secondleastRepeatingValue,
            thirdleastRepeatingValue, tempRepeating, dataSet[i-1]);
            tempRepeating = 0;
        }
        tempRepeating++;
    }

    // to write all the numbers from the set
    //for(int i = 0; i < dataSet.size(); i++){
    //   std::cout<<dataSet[i]<<' ';
    //}

    std::cout<<std::endl;
    std::cout<<std::endl<<"Least repeating value is: "<<leastRepeatingValue<<", and it repeats "<<leastRepeating<<" times";
    std::cout<<std::endl<<"Second least repeating value is: "<<secondleastRepeatingValue<<", and it repeats "<<secondleastRepeating<<" times";
    std::cout<<std::endl<<"Third least repeating value is: "<<thirdleastRepeatingValue<<", and it repeats "<<thirdleastRepeating<< "times";

    std::cout<<std::endl<<std::endl<<"All three multiplied are: "<< leastRepeatingValue*secondleastRepeatingValue*thirdleastRepeatingValue<< '\n';
}