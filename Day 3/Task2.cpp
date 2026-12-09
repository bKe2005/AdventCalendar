#include <iostream>
#include <vector>
#include <fstream>
#include <string>

int squareCounting(const std::vector<std::vector<char>> &toCheck) {
    int numberOfSquares = 0;
    int rows = toCheck.size();
    int columns = toCheck[0].size();
    

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(toCheck[i][j] != '#') continue;

            int x1 = i;
            int y1 = j;
            for(int k = 0; k < rows; k++){
                for(int z = 0; z < columns; z++){
                    if((k == x1 &&  z == y1) || toCheck[k][z] != '#') continue;
                    int x2 = k;
                    int y2 = z;

                    int dx = 0, dy = 0;
                    if(x1 < x2 && y1 <= y2){
                        dx = x2 - x1;
                        dy = y2 - y1;
                    }else continue;

                    if(x2-dy < 0 || x2-dy >= rows || y2+dx < 0 || y2+dx >= columns || x1-dy < 0 || x1-dy >= rows || y1+dx < 0 || y1+dx >= columns) continue;
                    if(toCheck[x2-dy][y2+dx] == '#' && toCheck[x1-dy][y1+dx] == '#')numberOfSquares++;
                }
            }
        }
    }
    return numberOfSquares;
}

/*
First try, but rotating the matrix didnt work :(

void rotatingTheMatrixRight(std::vector<std::vector<char>> &toCheck) {
    if (toCheck.empty() || toCheck[0].empty()) return;

    int top = 0, left = 0, bottom = toCheck.size(), right = toCheck[0].size();

    while(top < bottom && left < right){
        if(top + 1 == bottom || left + 1 == right){
            break;
        }
        char prev = toCheck[top + 1][left];

        for(int i = left; i < right; i++){
            int curr = toCheck[top][i];
            toCheck[top][i] = prev;
            prev = curr; 
        }
        top++;
        for(int i = top; i < bottom; i++) {
            int curr = toCheck[i][right - 1];
            toCheck[i][right - 1] = prev;
            prev = curr;
        }
        right--;

        if(top < bottom){
            for(int j = right - 1; j >= left; j--){
                int curr = toCheck[bottom - 1][j];
                toCheck[bottom - 1][j] = prev;
                prev = curr;
            }
        }bottom--;

        if(left < right){
            for(int i = bottom - 1; i >= top; i--){
                int curr = toCheck[i][left];
                toCheck[i][left] = prev;
                prev = curr;
            }
        }left++;

    }
    
}*/

/*void rotatingTheMatrixLeft(std::vector<std::vector<char>> &toCheck) {
    if (toCheck.empty() || toCheck[0].empty()) return;

    int top = 0, left = 0, bottom = toCheck.size(), right = toCheck[0].size();

    while(top < bottom && left < right){
        if(top + 1 == bottom || left + 1 == right){
            break;
        }
        char prev = toCheck[top][left+1];

        for(int i = top; i < bottom; i++) {
        char curr = toCheck[i][left];
            toCheck[i][left] = prev;
            prev = curr;
        }left++;

        for(int i = left; i < right; i++){
            char curr = toCheck[bottom-1][i];
            toCheck[bottom-1][i] = prev;
            prev = curr; 
        }
        bottom--;
        
        if(left < right){
            for(int i = bottom - 1; i >= top; i--){
                char curr = toCheck[i][right-1];
                toCheck[i][right-1] = prev;
                prev = curr;
            }
        }right--;

        if(top < bottom){
            for(int j = right - 1; j >= left; j--){
                char curr = toCheck[top][j];
                toCheck[top][j] = prev;
                prev = curr;
            }
        }top++;

    }
    
}*/
/* 
void writeOutTheMatrix(const std::vector<std::vector<char>> &matrix){
    for(auto niz : matrix){
        for(auto el : niz){
            std::cout<< el << ' ';
        }
        std::cout<<std::endl;
    }
}
*/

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


    int sumOfTheSquares = squareCounting(matrix);

    std::cout<<"The sum of all the squares(including rotated ones) is: "<<sumOfTheSquares<<'\n';
}