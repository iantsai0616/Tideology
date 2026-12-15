/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-17
 * License: CC0
 * Source: Numeriska algoritmer med matlab, Gerd Eriksson, NADA, KTH
 * Description: Minimizes strictly unimodal f on $[a,b]$. For max flip <. Stops at eps or machine precision.
 * Usage: double func(double x){ return 4+x+.3*x*x; }
 *  double xmin = gss(-1000, 1000, func); // -1.667
 * Time: O(\log((b-a) / \epsilon))
 * Status: tested
 */
#pragma once

/// It is important for r to be precise, otherwise we don't necessarily maintain the inequality a < x1 < x2 < b.
template<class F> double gss(double a, double b, F f){
  double r = (sqrt(5)-1)/2, eps = 1e-7;
  double x1 = b - r*(b-a), x2 = a + r*(b-a);
  double f1 = f(x1), f2 = f(x2);
  while(b-a > eps && a < x1 && x1 < x2 && x2 < b)
    if(f1 < f2){ //change to > to find maximum
      b = x2; x2 = x1; f2 = f1;
      x1 = b - r*(b-a); f1 = f(x1);
    }else{
      a = x1; x1 = x2; f1 = f2;
      x2 = a + r*(b-a); f2 = f(x2);
    }
  return (a+b)/2;
}
