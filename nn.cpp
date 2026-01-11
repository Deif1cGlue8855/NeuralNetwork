#include <iostream>
#include <cstdlib> 
#include <cmath>
#include <vector>


#include "nn.hpp"

//////////////////////////////////////////////////////////////////////////////////////
/*
first initiated with:
neuralNetwork <name> (input nodes <int>, midddle nodes<int>, output nodes<int>, learining rate <float> (less than 1))

To get a result:
<name>.feedforward(input<MyMatrix>)

To actually train it:
<name>.train(input<MyMatrix>, desiredOutput)
*/
////////////////////////////////////////////////////////////////////////////////////

neuralNetwork::neuralNetwork(int NumI, int NumH, int NumO, float learningRate):

      numI(NumI), numH(NumH), numO(NumO),
      weightsIH(numH, numI),  // Initialize weightsIH here
      weightsHO(numO, numH),  // Initialize weightsHO here
      bias_h(NumH,1),        // Initialize bias_h here
      bias_o(NumO,1),  // Initialize bias_o here
      learningRate(learningRate),
      OUTPUTS(0,0)         
    {
    srand(time(0));

    bias_h.setRandValues();  // Set values for the bias
    bias_o.setRandValues();  // Set values for the bias

    weightsHO.setRandValues();  // Set values for the weights
    weightsIH.setRandValues();
}   


MyMatrix neuralNetwork::feedforward(MyMatrix inputs){
    MyMatrix hidden(numI,1);
    /////////////////Calculate hidden layer
    hidden = weightsIH.product(inputs);
    hidden = MyMatrix::elementAdd(hidden, bias_h);
    //Activation function
    hidden = hidden.map();
    ////////////////////////////
    MyMatrix output(numO,1);
    ////////////////Calculate output layer
    output = weightsHO.product(hidden);
    output = MyMatrix::elementAdd(output,bias_o);
    //activation function
    output = output.map();

    //output.showMatrix();

    return output;

}

void neuralNetwork::train(MyMatrix inputs, int target){
    //A BIT OF DEBUGGING
    //cout << "I -> H weights:" << endl;
    //weightsIH.showMatrix();
    //cout << "H -> O weights:" << endl;
    //weightsHO.showMatrix();

    MyMatrix hidden(numI,1);
    /////////////////Calculate hidden layer
    hidden = weightsIH.product(inputs);
    hidden = MyMatrix::elementAdd(hidden, bias_h);
    //Activation function
    hidden = hidden.map();
    ////////////////////////////
    MyMatrix output(numO,1);
    ////////////////Calculate output layer
    output = weightsHO.product(hidden);
    output = MyMatrix::elementAdd(output,bias_o);
    //cout << "OUTPUT:";
    //output.showMatrix();

    //activation function
    output = output.map();
    OUTPUTS = output;
    //inputs.showMatrix();
    //cout << "MAPPED: ";
//output.showMatrix();

////////////BACK PROPOGATION...

// THE ERROR LIES WITH TEH FINDING OF THE ERRORS
    MyMatrix outputMod = output;
    //calculate error
    outputMod = MyMatrix::scalarGetSubtract(outputMod, target);
    //outputMod.scalarGetSubtract(target);

    MyMatrix outputError = outputMod; 

    MyMatrix hiddenErrors = weightsHO.transpose();
    hiddenErrors = hiddenErrors.product(outputError);

    //find gradients
    MyMatrix gradients = output.demap();
    gradients = MyMatrix::elementMult(gradients,outputError);
    gradients = MyMatrix::scalarMult(gradients,learningRate);


    

    //calculate deltas
    MyMatrix hidden_T= hidden.transpose();
    MyMatrix weightsHO_delta = gradients.product(hidden_T);

    //cout << "Delta H->O weights:" << endl;
    //weightsHO_delta.showMatrix();
    //adjusting the weights
    weightsHO = MyMatrix::elementAdd(weightsHO,weightsHO_delta);
    bias_o = MyMatrix::elementAdd(bias_o,gradients);


    //Calculate hidden gradients
    MyMatrix hiddenGradient = hidden.demap();

    hiddenGradient = MyMatrix::elementMult(hiddenGradient,hiddenErrors);
    hiddenGradient = MyMatrix::scalarMult(hiddenGradient, learningRate);

    //calculate input -> hidden deltas
    MyMatrix input_T = inputs.transpose();
    MyMatrix weightsIH_delta = hiddenGradient.product(input_T);


    //cout << "Delta I->H weights:" << endl;
    //weightsIH_delta.showMatrix();
    //adjusting weights
    weightsIH = MyMatrix::elementAdd(weightsIH,weightsIH_delta);
    bias_h = MyMatrix::elementAdd(bias_h,hiddenGradient);

}

MyMatrix neuralNetwork::getOutput(){
    return OUTPUTS;
}

