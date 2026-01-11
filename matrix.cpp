#include <iostream>
#include <vector>
#include <cstdlib> 
#include <cmath>

#include "matrix.hpp"

float MyMatrix::sigmoid(float input){
    return 1 / (1 + exp(-input));
} 

float MyMatrix::deSigmoid(float input){
    //return pow(2.718281828,-input) * (1 - pow(2.718281828,-input));
    return input * (1-input);
} 

MyMatrix::MyMatrix(int rows, int cols){
    this->rows = rows;
    this->cols = cols;
    mat.resize(rows, vector<double>(cols, 0));
}


void MyMatrix::setRandValues(/*vector<vector<int>> values*/){
    srand(time(0));

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            mat[i][j] = (rand() % 3) -1;
            //mat[i][j] = values[i][j];
        }
    }
}


void MyMatrix::setToMatrix(vector<vector<float>> values){
    if(values.size() != mat.size()){
        std::cout << "ERROR WHEN DEFINING MATRIX" << std::endl;
        return;
    }
    for(int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            mat[i][j] = values[i][j];
        }
    }
}

void MyMatrix::showMatrix(){
    for(auto &row : mat){
        std::cout << "[ ";
        for(auto &num : row){
            std::cout << num << " ";
        }
        std::cout << "]"<< std::endl;
    }
    std::cout << std::endl;
}
    /////////Scalar functions/////////////////////////////////////////////////////////////////
MyMatrix MyMatrix::scalarAdd(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(auto &num : row){
            num += scalar;
        }
    }
    return matri;
} 
MyMatrix MyMatrix::scalarSubtract(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(double &num : row){
            num = num - scalar;
        }
    }
    return matri;
} 
MyMatrix MyMatrix::scalarMult(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(auto &num : row){
            num *= scalar;
        }
    }

    return matri;
} 

MyMatrix MyMatrix::scalarDiv(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(auto &num : row){
            num /= scalar;
        }
    }

    return matri;
} 

MyMatrix MyMatrix::scalarGetAdd(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(double &num : row){
            num = scalar + num;
        }
    }
    return matri;
} 
MyMatrix MyMatrix::scalarGetSubtract(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(double &num : row){
            num = scalar - num;
        }
    }
    return matri;
} 
MyMatrix MyMatrix::scalarGetMult(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(double &num : row){
            num = scalar * num;
        }
    }
    return matri;
} 
MyMatrix MyMatrix::scalarGetDiv(MyMatrix matri, float scalar){
    for(auto &row : matri.mat){
        for(double &num : row){
            num = scalar / num;
        }
    }
    return matri;
} 
    /////////Element-wise functions///////////////////////////////////////////////////////////
MyMatrix MyMatrix::elementAdd(MyMatrix matri,MyMatrix &other){
    if(matri.rows == other.rows && matri.cols == other.cols){
        for(int i = 0; i < matri.rows; i++){
            for(int j = 0; j < matri.cols; j++){
                matri.mat[i][j] += other.mat[i][j];
            }
        }
    }
    else{
        std::cout << "(El Add)Matrices must be of the same size." << endl;
    }
    return matri;
}
MyMatrix MyMatrix::elementSubtract(MyMatrix matri, MyMatrix &other){
    if(matri.rows == other.rows && matri.cols == other.cols){
        for(int i = 0; i < matri.rows; i++){
            for(int j = 0; j < matri.cols; j++){
                matri.mat[i][j] -= other.mat[i][j];
            }
        }
    }
    else{
        std::cout << "(El Sub)Matrices must be of the same size." << endl;
    }
    return matri;
}
MyMatrix MyMatrix::elementMult(MyMatrix matri,MyMatrix &other){
    if(matri.rows == other.rows && matri.cols == other.cols){
        for(int i = 0; i < matri.rows; i++){
            for(int j = 0; j < matri.cols; j++){
                matri.mat[i][j] *= other.mat[i][j];
            }
        }
    }else{
        std::cout << "(El Mult)Matrices must be of the same size." << endl;
    }
    return matri;
}

MyMatrix MyMatrix::elementDiv(MyMatrix matri,MyMatrix &other){
    if(matri.rows == other.rows && matri.cols == other.cols){
        for(int i = 0; i < matri.rows; i++){
            for(int j = 0; j < matri.cols; j++){
                matri.mat[i][j] /= other.mat[i][j];
            }
        }
    }else{
        std::cout << "(El Div)Matrices must be of the same size." << endl;
    }
    return matri;
}
    /////////Matrix operations////////////////////////////////////////////////////////////////
MyMatrix MyMatrix::product(MyMatrix &other){
    if(cols == other.rows){
        MyMatrix result(rows, other.cols);
        for(int i = 0; i < rows; i++){
            for(int j = 0; j < other.cols; j++){
                for(int k = 0; k < cols; k++){
                    result.mat[i][j] += mat[i][k] * other.mat[k][j];
                }
            }
        }
        return result;
    }
    std::cout << "(Product)Matrices must have compatible dimensions." << std::endl;
    return MyMatrix(0,0);
}


MyMatrix MyMatrix::map(){
    MyMatrix sigmoided(rows, cols);
    for(int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            sigmoided.mat[i][j] = sigmoid(mat[i][j]);
        }
    }
    return sigmoided;
}

MyMatrix MyMatrix::demap(){
    MyMatrix sigmoided(rows, cols);
    for(int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            sigmoided.mat[i][j] = deSigmoid(mat[i][j]);
        }
    }
    return sigmoided;
}

float MyMatrix::get(int row, int col){
    return mat[row][col];
}

MyMatrix MyMatrix::transpose(){
    MyMatrix flipped(cols, rows);
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            flipped.mat[j][i] = mat[i][j];
        }
    }
    return flipped;
}

