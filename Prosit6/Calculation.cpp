#include <iostream>
#include <stack>
#include <string>

#include "Calculation.hpp"

using namespace std;


int Calculation::compute(stack<char> &operateurs, stack<int> &operandes){
    int resultat = 0;
    while(!operateurs.empty()){
        int operandeA = 0;
        int operandeB = 0;
        if(operateurs.top() == '+'){
            operandeA = operandes.top();
            operandes.pop();
            operandeB = operandes.top();
            operandes.pop();
            resultat = operandeB + operandeA;
            operandes.push(resultat);
        }

        if(operateurs.top() == '-'){
            operandeA = operandes.top();
            operandes.pop();
            operandeB = operandes.top();
            operandes.pop();
            resultat = operandeB - operandeA;
            operandes.push(resultat);
        }

        if(operateurs.top() == '*'){
            operandeA = operandes.top();
            operandes.pop();
            operandeB = operandes.top();
            operandes.pop();
            resultat = operandeB * operandeA;
            operandes.push(resultat);
        }

        if(operateurs.top() == '/'){
            operandeA = operandes.top();
            operandes.pop();
            operandeB = operandes.top();
            operandes.pop();
            resultat = operandeB / operandeA;
            operandes.push(resultat);
        }

        operateurs.pop();
    }

    //On réduit le stack temporary et on réduit en conséquence le stack operandes pour faire les opérations.
    return operandes.top();
}