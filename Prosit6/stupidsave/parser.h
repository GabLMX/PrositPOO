#include <iostream>
#include <stack>
#pragma once

#include "lexer.h"

using namespace std;

//Forward declaration pour pouvoir créer stack<Expression *> operators; avant la classe.
class Expression;

extern stack<Expression *> operators;
extern stack<int> operands;

class Expression{
public:
  virtual void interpret() = 0;
  virtual ~Expression(){}
};

class OpenExpression : public Expression {
  void interpret(){ ; }
};

class UnaryOp : public Expression {
public:
  virtual int compute(int right) = 0;

  void interpret() override {
    int right = operands.top();
    operands.pop();
    operands.push(compute(right));
  }
};

class MinusUnaryOp : public UnaryOp {
public:
  int compute(int right) override {
    return -right;
  }
};

class PlusUnaryOp : public UnaryOp {
public:
  int compute(int right) override {
    return right;
  }
};

class BinaryOp : public Expression {
public:
  virtual int compute(int left, int right) = 0;

  void interpret() override {
    int right = operands.top();
    operands.pop();
    int left = operands.top();
    operands.pop();
    operands.push(compute(left, right));
  }
};

class MinusBinaryOp : public BinaryOp {
public:
  int compute(int left, int right) override {
    return left - right;
  }
};

class PlusBinaryOp : public BinaryOp {
public:
  int compute(int left, int right) override {
    return left + right;
  }
};

class StarBinaryOp : public BinaryOp {
public:
  int compute(int left, int right) override {
    return left * right;
  }
};

class DivBinaryOp : public BinaryOp {
public:
  int compute(int left, int right) override {
    if (right == 0) {
      throw runtime_error("Division by zero.");
    }
    return left / right;
  }
};


enum OperatorType{
  UNARY, BINARY, TERNARY
};

class OperatorFactory{
public:
  static Expression *build(TokenType tokenType, OperatorType operatorType){
    Expression *expr = nullptr;
    switch (operatorType){
    case OperatorType::UNARY:
      switch (tokenType){
      case TokenType::PLUSOPERATOR:
        expr = new PlusUnaryOp();
        break;
      case TokenType::MINUSOPERATOR:
        expr = new MinusUnaryOp();
        break;

      default:
        throw runtime_error("Unhandled unary operator.");
      }
      break;

    case OperatorType::BINARY:
      switch (tokenType) {
      case TokenType::PLUSOPERATOR:
        expr = new PlusBinaryOp();
        break;
      case TokenType::MINUSOPERATOR:
        expr = new MinusBinaryOp();
        break;
      case TokenType::STAROPERATOR:
        expr = new StarBinaryOp();
        break;
      case TokenType::SLASHOPERATOR:
        expr = new DivBinaryOp();
        break;

      default:
        throw runtime_error("Unhandled binary operator.");
      }
      break;

    default:
      throw runtime_error("Unhandled operator type.");
    }

    return expr;
  }
};


class ExtendedParser{
  vector<Token *> tokens;
  int idx;

public:
  ExtendedParser(vector<Token *> tokens){
    this->tokens = tokens;

    reset();
  }

  Token *next(){
    if(idx < tokens.size()){
      return tokens[idx++];
    }

    throw runtime_error("Syntax error.");
  }

  void rewind(){
    idx--;
  }

  void reset(){
    idx = 0;
  }

  int parse(){
    reset();

    consumeBaseExpression();

    return operands.top();
  }

  void consumeLeftParenthesis(){
    Token *curr = next();

    if (!curr->isType(TokenType::LPARENTHESIS)){
      throw runtime_error("Expected opening parenthesis.");
    }
  }

  void consumeRightParenthesis(){
    Token *curr = next();

    if (!curr->isType(TokenType::RPARENTHESIS)) {
      throw runtime_error("Expected closing parenthesis.");
    }
  }

  //Consommer un opérateur binaire.
  bool consumeBinop() {
    Token *curr = next();

    if(curr->isType(TokenType::MINUSOPERATOR) ||
        curr->isType(TokenType::PLUSOPERATOR) ||
        curr->isType(TokenType::STAROPERATOR) ||
        curr->isType(TokenType::SLASHOPERATOR))
      {
      Expression *expr = OperatorFactory::build(curr->getType(), OperatorType::BINARY);
      operators.push(expr);

      return true;
    }
    rewind();

    return false;
  }

  //Consommer un opérateur unitaire.
  bool consumeUnop() {
    Token *curr = next();

    if(curr->isType(TokenType::MINUSOPERATOR) ||
        curr->isType(TokenType::PLUSOPERATOR))
      {
      Expression *expr = OperatorFactory::build(curr->getType(), OperatorType::UNARY);
      operators.push(expr);

      return true;
    }
    rewind();

    return false;
  }

  //Consommer un entier.
  bool consumeLitteral() {
    Token *curr = next();

    if(curr->isType(TokenType::INTEGER)){
      operands.push(stoi(curr->getValue()));

      return true;
    }
    rewind();

    return false;
  }

  //Consommer une expression (calculer).
  void consumeBaseExpression(){
    if(!consumeLitteral()){
      consumeLeftParenthesis();
      consumeExpression();
      consumeRightParenthesis();

      solve();
    }
  }

  //Similaire mais pour les opérateurs binaires.
  void consumeExpression(){
    if(!consumeUnop()){
      consumeBaseExpression();
      consumeBinop();
    }

    consumeBaseExpression();
  }

  void solve() {
    Expression *expr;

    if (operators.size() >= 1) {
      expr = operators.top();
      operators.pop();

      expr->interpret();
      delete expr;
    } else
      throw runtime_error("Syntax error.");
  }
};