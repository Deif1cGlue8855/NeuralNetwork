#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <iostream>
#include <vector>
#include <cstdlib> 
#include <cmath>

using namespace std;

class MyMatrix{
    int rows, cols = 0;
    vector<vector<double>> mat;
    
    public:

        float sigmoid(float input); 
        float deSigmoid(float input);
        MyMatrix(int rows, int cols);

        void setRandValues(/*vector<vector<int>> values*/);

        void setToMatrix(vector<vector<float>> values);

        void showMatrix();
    /////////Scalar functions/////////////////////////////////////////////////////////////////
        static MyMatrix scalarAdd(MyMatrix matri, float scalar); 
        static MyMatrix scalarSubtract(MyMatrix matri, float scalar);
        static MyMatrix scalarMult(MyMatrix matri, float scalar);
        static MyMatrix scalarDiv(MyMatrix matri, float scalar);

        static MyMatrix scalarGetSubtract(MyMatrix matri, float scalar);
        static MyMatrix scalarGetAdd(MyMatrix matri, float scalar);
        static MyMatrix scalarGetMult(MyMatrix matri, float scalar);
        static MyMatrix scalarGetDiv(MyMatrix matri, float scalar);
    /////////Element-wise functions///////////////////////////////////////////////////////////
        static MyMatrix elementAdd(MyMatrix matri, MyMatrix &other);
        static MyMatrix elementSubtract(MyMatrix matri, MyMatrix &other);
        static MyMatrix elementMult(MyMatrix matri,MyMatrix &other);
        static MyMatrix elementDiv(MyMatrix matri,MyMatrix &other);
    /////////Matrix operations////////////////////////////////////////////////////////////////
        MyMatrix product(MyMatrix &other);


        MyMatrix map();
        MyMatrix demap();

        float get(int row, int col);

        MyMatrix transpose();

}; 

#endif // MATRIX_HPP

