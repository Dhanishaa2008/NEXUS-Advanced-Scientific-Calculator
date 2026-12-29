#include "expressionevaluator.h"
#include <QStack>
#include <QtMath>
#include <cmath>
#include <stdexcept>

namespace {
struct Tok { enum Type { Number, Op, Func, LParen, RParen } type; QString s; double n=0; };
int prec(const QString &s) { if(s=="u-"||s=="u+") return 4; if(s=="^") return 3; if(s=="*"||s=="/"||s=="%") return 2; if(s=="+"||s=="-") return 1; return 0; }
bool func(const QString &s) { return QStringList{"sin","cos","tan","asin","acos","atan","sqrt","ln","log","abs"}.contains(s); }
QVector<Tok> lex(const QString &x) {
 QVector<Tok> v; int i=0;
 while(i<x.size()) { QChar c=x[i]; if(c.isSpace()){++i;continue;}
  if(c.isDigit()||c=='.'){int a=i++;while(i<x.size()&&(x[i].isDigit()||x[i]=='.'))++i;bool ok=false;double d=x.mid(a,i-a).toDouble(&ok);if(!ok)throw std::runtime_error("Invalid number");v.push_back({Tok::Number,{},d});continue;}
  if(c.isLetter()){int a=i++;while(i<x.size()&&x[i].isLetter())++i;QString w=x.mid(a,i-a).toLower();if(w=="pi")v.push_back({Tok::Number,{},M_PI});else if(w=="e")v.push_back({Tok::Number,{},M_E});else if(func(w))v.push_back({Tok::Func,w,0});else throw std::runtime_error("Unknown function or constant");continue;}
  if(c=='(')v.push_back({Tok::LParen,"(",0});else if(c==')')v.push_back({Tok::RParen,")",0});else if(QString("+-*/^%!").contains(c))v.push_back({Tok::Op,QString(c),0});else throw std::runtime_error("Unsupported character");++i;
 }
 return v;
}
QVector<Tok> postfix(const QVector<Tok>& in) {
 QVector<Tok> out; QStack<Tok> st; bool need=true;
 for(Tok t:in){ if(t.type==Tok::Number){out<<t;need=false;}
  else if(t.type==Tok::Func||t.type==Tok::LParen){st.push(t);need=true;}
  else if(t.type==Tok::RParen){while(!st.isEmpty()&&st.top().type!=Tok::LParen)out<<st.pop();if(st.isEmpty())throw std::runtime_error("Mismatched brackets");st.pop();if(!st.isEmpty()&&st.top().type==Tok::Func)out<<st.pop();need=false;}
  else {QString op=t.s;if((op=="+"||op=="-")&&need)op=(op=="-")?"u-":"u+";else if(op=="!"||op=="%"){if(need)throw std::runtime_error("Missing value");out.push_back({Tok::Op,op,0});continue;}else if(need)throw std::runtime_error("Missing operand");t.s=op;
   while(!st.isEmpty()&&st.top().type==Tok::Op&&(prec(st.top().s)>prec(op)||(prec(st.top().s)==prec(op)&&op!="^"&&op!="u-"&&op!="u+")))out<<st.pop();st.push(t);need=true;
  }}
 if(need&&!in.isEmpty())throw std::runtime_error("Incomplete expression");while(!st.isEmpty()){if(st.top().type==Tok::LParen)throw std::runtime_error("Mismatched brackets");out<<st.pop();}return out;
}
double fact(double x){if(x<0||x>170||std::floor(x)!=x)throw std::runtime_error("Factorial requires an integer from 0 to 170");double r=1;for(int i=2;i<=int(x);++i)r*=i;return r;}
}
double ExpressionEvaluator::evaluate(const QString &expression,bool deg){auto p=postfix(lex(expression));QStack<double>s;double k=M_PI/180.0;
 for(const Tok&t:p){if(t.type==Tok::Number){s.push(t.n);continue;}if(t.type==Tok::Func){if(s.isEmpty())throw std::runtime_error("Missing function input");double x=s.pop(),y=0;if(t.s=="sin")y=sin(deg?x*k:x);else if(t.s=="cos")y=cos(deg?x*k:x);else if(t.s=="tan")y=tan(deg?x*k:x);else if(t.s=="asin")y=asin(x)/(deg?k:1);else if(t.s=="acos")y=acos(x)/(deg?k:1);else if(t.s=="atan")y=atan(x)/(deg?k:1);else if(t.s=="sqrt"){if(x<0)throw std::runtime_error("Square root input cannot be negative");y=sqrt(x);}else if(t.s=="ln"){if(x<=0)throw std::runtime_error("ln input must be positive");y=log(x);}else if(t.s=="log"){if(x<=0)throw std::runtime_error("log input must be positive");y=log10(x);}else y=fabs(x);if(!std::isfinite(y))throw std::runtime_error("Math domain error");s.push(y);continue;}
  QString o=t.s;if(o=="u-"||o=="u+"){if(s.isEmpty())throw std::runtime_error("Missing value");double x=s.pop();s.push(o=="u-"?-x:x);continue;}if(o=="!"||o=="%"){if(s.isEmpty())throw std::runtime_error("Missing value");double x=s.pop();s.push(o=="!"?fact(x):x/100.0);continue;}if(s.size()<2)throw std::runtime_error("Missing operand");double b=s.pop(),a=s.pop(),r=0;if(o=="+")r=a+b;else if(o=="-")r=a-b;else if(o=="*")r=a*b;else if(o=="/"){if(b==0)throw std::runtime_error("Division by zero");r=a/b;}else if(o=="%")r=fmod(a,b);else if(o=="^")r=pow(a,b);if(!std::isfinite(r))throw std::runtime_error("Invalid mathematical result");s.push(r);
 }if(s.size()!=1)throw std::runtime_error("Invalid expression");return s.top();}
