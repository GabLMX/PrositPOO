#include <iostream>
#include <stack>
#include <string>
#pragma once

using namespace std;

class Calculation{
public:
    static int compute(stack<char> &operateurs, stack<int> &operandes);
};