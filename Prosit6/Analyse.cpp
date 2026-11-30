#include <iostream>
#include <stack>
#include <string>

#include "Analyse.hpp"
#include "Calculation.hpp"

using namespace std;

extern stack<char> operation;
extern stack<int> operandes;


Analyse::Analyse(string expression) : expression(expression){}

void Analyse::sendTemporary(){
    //On appelle ici la méthode de la classe Calculation. On envoie une copie.
    int resultat = Calculation::compute(temporary, operandes);

    while(!temporary.empty()){
        temporary.pop();
    }
    //On ne push pas ici; Calculation s'occupe du push.
}

int Analyse::parcourir(){
    for(int i = 0; i < expression.length(); i++){
        if(!isdigit(expression[i])){
            operation.push(expression[i]);
        }
        else{
            int terme = 0;
            //Il peut y avoir une erreur ici, c'est à vérifier.
            while(isdigit(expression[i]) && i < expression.length()){
                terme *= 10; //Pour avoir, par exemple, 71; si on a 7 et 1 on aurait 8 sans cette ligne.
                terme += expression[i] - '0'; //Transformer un caractère en entier.
                i += 1;
            }

            i -= 1;
            operandes.push(terme);
        }

        if(operation.top() == ')'){
            while(operation.top() != '('){
                temporary.push(operation.top());
                operation.pop();
            }

            temporary.push(operation.top());
            operation.pop();

            sendTemporary();
            //Ainsi, on a deux stack à manipuler;
            //Les opérateurs dans temporary (attribut de la classe), et les opérandes dans operandes.
        }
    }

    return operandes.top();
}
//CAS SPECIFIQUE A AJOUTER / EVITER; les valeurs négatives (-5).


//Itération du code incomplète qui devrait utiliser un stack avec des caractères et strings.
/*
int Analyse::parcourir(string expression){
    for(int i = 0; i < expression.length(); i++){
        int x = 1;
        string terme;
        while(isdigit(expression[i + x])){
            terme = expression[i] + expression[i + x];
        }
        
        if(x != 1){
            operation.push(expression[i]);
        }
        else{
            operation.push(terme);
        }

        x = 1;

        if(expression[i] == ')'){
            for(int j = 0; j < operation.size(); j++){
                if(operation.top() == '('){
                    temporary.push(operation.top());
                    operation.pop();
                    break;
                }
                temporary.push(operation.top());
                operation.pop();
            }
            int valeur_res = sendTemporary();
            operation.push(valeur_res); //Point qui peut poser problème; on push un int dans un stack d'entiers.
        }
    }

    while(!operation.empty()){
        operation.pop();
    }
}
*/