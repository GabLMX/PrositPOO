#include <iostream>
#include <stack>
#include <string>
#pragma once

using namespace std;

class Analyse{
private:
    stack<char> temporary;
    string expression;
public:
    Analyse(string expression);
    void sendTemporary();
    int parcourir();
};