#ifndef NEURAL_NETWORK_HPP
#define NEURAL_NETWORK_HPP

#include "matrix.hpp"

class neuralNetwork{   
    int numI, numH, numO;
    MyMatrix weightsIH;
    MyMatrix weightsHO;
    MyMatrix bias_h, bias_o;
    float learningRate; // learning rate for gradient descent
    MyMatrix OUTPUTS;

    public:
        neuralNetwork(int NumI, int NumH, int NumO,float learningRate);

        MyMatrix feedforward(MyMatrix inputs);
        void train(MyMatrix inputs, int answer);

        MyMatrix getOutput();

};

#endif // NEURAL_NETWORK_HPP
