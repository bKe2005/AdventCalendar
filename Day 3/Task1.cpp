#include <iostream>
#include <vector>
#include <fstream>
#include <string>


//First idea after some reading(keep in mind its around 3 am) is to check the first collumn and keep the 
//points and distance from the next point and then go right to check if the first point has another in the
//same row if not no square if yes check if there is a point the same distance from the first collomn

/*
for example first collumn we go down until we find two trees
then we remember the distance and go right until we see a tree that matches the first point
we check if the same distance down is a tree if not we do not increase the square count
and we continue till the end of the row, then we have to continue until the end of the column to see if 
there is a bigger distance that matches a square
after checking out all the distances we move to the next point and check all the points below
and then we switch to the next collumn until no collumns left


#.#
#.#
#.#

*/

void squareCounting(const std::vector<std::vector<char>> &toCheck) {
    int numberOfSquares = 0;
    int rows = toCheck.size();
    int columns = toCheck[0].size();

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(toCheck[i][j] != '#') continue;

            for(int k = j + 1; k < columns; k++ ){
                if(toCheck[i][k] != '#') continue;
                int distance = k - j;
                if(i + distance < rows && toCheck[i + distance][j] == '#' && toCheck[i + distance][k] == '#'){
                    numberOfSquares++;
                }
            }

        }
    }
    std::cout << "The number of squares on the map is: "<< numberOfSquares << std::endl;
}

int main() {
    std::ifstream input("Data.txt");
    if(!input){
        std::cout<<"Data file does not exist!";
        return 1;
    }

    std::vector<std::vector<char>> matrix = {};
    std::string line1;

    while(std::getline(input, line1)){
        std::vector<char> temp = {};
        for (int l = 0; l < line1.length(); l++) {
            if (line1[l] != '\n') {
                temp.push_back(line1[l]);
            }
        }
        matrix.push_back(temp);
    }

    squareCounting(matrix);
    
    /* To write out the matrix
    
    for(auto niz : matrix){
        for(auto el : niz){
            std::cout<< el << ' ';
        }
        std::cout<<std::endl;
    }*/
}