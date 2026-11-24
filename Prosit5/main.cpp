#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

namespace polynome{

  typedef float term_t;
  typedef unsigned int exp_t;


  //Classe abstraite purement virtuelle.
  template <int N> class Expression{
  public:
    virtual term_t solve(term_t val[N]) = 0;
    virtual void differentiate(Expression<N> &exp, exp_t mask[N]) = 0;
    virtual string toString() = 0;
  };


  //Fonction pour appliquer un exponent à un terme (multiplication par soi-même exposant fois).
  term_t power(term_t base, exp_t exp){
    if (exp == 0)
      return 1.0f;

    for (exp_t i = 0; i < exp; ++i) {
      base *= base;
    }
    return base;
  }


  //La classe des monômes, qui utilise un template pour la valeur n des exponants.
  //Cette classe hérite les méthodes publiques de sa classe parente Expression;
  //elle permet la manipulation de monômes avec un ou plusieurs termes.
  template <int N> class Monomial : public Expression<N>{
  protected:
    term_t coeff;
    exp_t exps[N];
    constexpr static exp_t null_exps[N] = {0};

  public:
    Monomial(){nullify();}

    Monomial(term_t coeff) : coeff(coeff){
      setExponents(null_exps);
    }

    Monomial(term_t coeff, const exp_t exps[N]) : coeff(coeff){
      setExponents(exps);
    }

    term_t getCoeff(){
      return coeff;
    }

    void getExponents(exp_t exps[N]){
      for(int i = 0; i < N; ++i){
        exps[i] = this->exps[i];
      }
    }

    void nullify(){
      coeff = 0.0f;
      for(int i = 0; i < N; ++i){
        exps[i] = 0;
      }
    }

    void setExponents(const exp_t exps[N]){
      for(int i = 0; i < N; ++i){
        this->exps[i] = exps[i];
      }
    }

    void differentiate(Expression<N> &exp, exp_t mask[N]) override{
      differentiate(dynamic_cast<Monomial<N> &>(exp), mask);
    }

    void differentiate(Monomial<N> &deriv, exp_t mask[N]){
      bool isConstant = 1;

      deriv = *this;
      for(int i = 0; i < N; ++i){
        if(mask[i] * exps[i] != 0){
          deriv.coeff *= exps[i];
          deriv.exps[i] -= 1;

          isConstant &= 0;
        }
      }
      if(isConstant){
        deriv.nullify();
      }
    }

    term_t solve(term_t vals[N]) override{
      term_t result = coeff;

      for(int i = 0; i < N; ++i){
        result *= power(vals[i], exps[i]);
      }
      return result;
    };

    virtual string toString() override{
      string result = to_string(coeff);
      for(int i = 0; i < N; ++i){
        if(exps[i] != 0){
          result += "x_" + to_string(i + 1) + "^" + to_string(exps[i]);
        }
      }
      return result;
    }
  };


  //La classe des monômes 1D. Ce sont les monômes à une dimension et ainsi un "seul" terme (ex: 5, x, y^3).
  //Elle n'a que des constructeurs comme méthodes publiques.
  //Or, elle hérite de la classe Monomial (monôme) et possède donc les mêmes méthodes publiques.
  const int N = 1;
  class Monomial1D : public Monomial<N>{
  public:
    Monomial1D() : Monomial(){}
    //This could be a constant.
    Monomial1D(term_t coeff) : Monomial(coeff){}
    Monomial1D(term_t coeff, const exp_t exps[N]) : Monomial(coeff, exps){}
  };


  //La classe des polynômes, avec un template pour ne nombre de monômes et les monômes mêmes, N et M.
  //Cette classe hérite les méthodes publiques de sa classe parente Expression.
  //Elle contient les monômes comme attributs "privés" (protected; ils peuvent être manipulés) qu'elle prend
  //directement de la classe monômes, puis les méthodes publiques permettent de manipuler ces polynômes.
  template <int N, int M> class Polynomial : public Expression<N>{
  protected:
    Monomial<N> *terms[M];

  public:
    Polynomial(Monomial<N> *terms[M]){
      for(int i = 0; i < M; ++i){
        this->terms[i] = terms[i];
      }
    }

    term_t solve(term_t vals[N]) override{
      term_t result = 0.0f;

      for(int i = 0; i < M; i++){
        result += terms[i]->solve(vals);
      }
      return result;
    }

    void differentiate(Expression<N> &exp, exp_t mask[N]) override{
      differentiate(dynamic_cast<Polynomial<N, M> &>(exp), mask);
    }

    void differentiate(Polynomial<N, M> &deriv, exp_t mask[N]){
      for(int i = 0; i < M; ++i){
        terms[i]->differentiate(*deriv.terms[i], mask);
      }
    }

    string toString() override{
      string result = "";

      if(M > 0){
        for(int i = 0; i < (M - 1); ++i){
          result += terms[i]->toString();
          if(terms[i]->getCoeff() >= 0){
            result += "+";
          }
        }
        result += terms[M - 1]->toString();
      }
      return result;
    }
  };


  //La classe polynôme 1D qui utilise un template M (monômes, de type int). Elle n'a qu'une méthode publique, le constructeur.
  //Tout comme Monomial1D, elle hérite de son équivalent parent (Polynomial, ici) pour avoir ces méthodes publiques.
  template <int M> class Polynomial1D : public Polynomial<1, M> {
  public:
    Polynomial1D(Monomial1D *mons[M]) : Polynomial<1, M>((Monomial<1> **)mons) {}
  };

}


//Le main de notre code, là où les différentes classes sont instanciées et utilisées.
//On remarque qu'exécuter le code révèle 4 lignes de text; ce quelles renvoient et pourquoi sera précisé.
int main(){
  //L'utilisation du namespace polynome:: permet d'éviter des problèmes de noms.
  //On n'utilise ici qu'un seul namespace polynome, ce qui peut causer des problèmes pour différencier
  //Monômes et polynômes. Il y a donc une autre version du code.
  polynome::term_t vals[1] = {3.0f};
  const polynome::exp_t exps[1] = {2u};
  polynome::exp_t mask[1] = {1u};

  polynome::Monomial1D m1(12.4f, exps), m2(18.f, exps), dm3, *ms[2] = {&m1, &m2}, m4, m5;
  polynome::Monomial1D *ms1[2] = {&m4, &m5};
  
  m1.differentiate(dm3, mask);
  //Chaque toString() représente une des lignes de text.
  cout << dm3.toString() << endl; //dm3 est la dérivée de m4 qui est la dérivée de 12.4*x².
  //Soit, au départ on a dm3 = m4 (0), puis on associe dm3 à 12.4*x^2 et on dérive ça pour la valeur de dm3.

  polynome::Polynomial1D<2> p1(ms), p1p(ms1), p2p(ms1);
  p1.differentiate(p1p, mask);
  cout << p1.toString() << endl; //p1 est un polynôme; 12.4x² + 18x², c'est m1 + m2.
  cout << p1p.toString() << endl; //p1p est le polynôme créer en dérivant p1; 2*12.4*x^1 + 2*18*x^1.

  polynome::Expression<1> *exp = &p1;
  exp->differentiate(p2p, mask);
  cout << p2p.toString() << endl; //p2p est aussi un polynôme créée à partir d'une dérivée.
  //p2p est égal à p1p car on utilise l'adresse p1 (et donc le même tableau de pointeurs)
  //puis le même mask de dérivation que pour p1p.

  return 0;
}