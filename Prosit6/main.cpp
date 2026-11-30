//Calculatrice qui utilise deux stacks.
//Mon implémentation va utiliser deux stacks et une table temporaire pour faire des opération entre les nombres.
#include <iostream>
#include <stack>

#include "Analyse.hpp"
#include "Calculation.hpp"

using namespace std;

stack<char> operation; // /, ), (, *, +, -.
stack<int> operandes; //55, 1, 159, etc.

//"g++ main.cpp Analyse.cpp Calculation.cpp -o main" puis "./main"


int resoudre(string expression){
    Analyse aResoudre(expression);
    aResoudre.parcourir();

    //Pour éviter les erreurs:
    if (operandes.empty()) {
        return 0;
    }

    return operandes.top();
}


void clean(){
    while(!operation.empty()){
        operation.pop();
    }
    while(!operandes.empty()){
        operandes.pop();
    }
}


int main(void){
    cout << "Première expression: " << resoudre( "(55/(7*2-3)-13)" ) << ".\n";
    clean();

    cout << "Deuxième expression: " << resoudre( "(2-(3+3))" ) << ".\n";
    clean();

    cout << "Troisième expression: " << resoudre( "(77-55)" ) << ".\n";
    clean();

    cout << "Quatrième expression: " << resoudre( "(77-(55*3)+2)" ) << ".\n";
    clean();
    //Si on inverse le sens du calcul dans Calculation.cpp (operandeA - operandeB) alors la quatrième expression devient correcte.
    //Mais alors la première et troisième cessent de fonctionner correctement.

    //Conclusion:
    /*
    Cette calculatrice fonctionne mais ne prend pas en compte la priorité des * ou des / (exemple: première expression),
    et notamment on ne peut pas avoir d'entiers négatifs dans le string initial.
    
    On n'est censé n'avoir que des expressions à deux termes (ex: (a+(b-(c*d))) ).
    */

    return 0;
}
