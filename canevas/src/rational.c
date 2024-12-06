#include "rational.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"
#include<stdbool.h>

int exit_erreur_rational = 1;
long long get_numerator(struct Rational r) {
	// TODO
	return r.numerator;
}

long long get_denominator(struct Rational r) {
	// TODO
	return r.denominator;

}

void set_numerator(struct Rational * r, long long new_numerator) {
	assert(r);
	// TODO
		r->numerator = new_numerator;
}

void set_denominator(struct Rational * r, long long new_denominator) {
	assert(r);
	// TODO
	if(new_denominator<0)
		ShowMessage("Le denominateur est nécessairement positive et non null", exit_erreur_rational);
	else
		r->denominator = new_denominator;
}

/**
 * Restitue le Plus Grand Diviseur Commun de \p a et \p b .
 *
 * @param[in] a
 * @param[in] b
 * @return PGCD(a,b)
 */
static long long gcd(long long a, long long b) {
	// TODO
	if (a<0)
          a=a*-1;
    if (a == 0)
		return b;
	if (b == 0)
		return a;

	// cas de base
	if (a == b)
		return a;
	// cas de base
	if (a > b)
		return gcd(a-b, b);
	return gcd(a, b-a);
}

void simplify(struct Rational * r) {
	assert(r);
	// TODO
	const long long divisor = gcd(r->numerator, r->denominator);
	if (divisor == 0) {
		r->numerator = 0;
		r->denominator = 1;
	}
	else {
		r->numerator = r->numerator / divisor;
		r->denominator = r->denominator / divisor;
	}
}

int gt(struct Rational a, struct Rational b) {
	// TODO
	if((a.numerator * b.denominator) > (a.denominator * b.numerator) ){
		return 1;
	}
	return 0;
}

int lt(struct Rational a, struct Rational b) {
	// TODO
	if((a.numerator * b.denominator) < (a.denominator * b.numerator)){
		return 1;
	}
	return 0;
}

int gte(struct Rational a, struct Rational b) {
	// TODO
	simplify(&a);
	simplify(&b);
	// equals
	const bool equal = ((a.numerator == b.numerator) && (a.denominator == b.denominator));
	// test d'égalité ou sup de fxn
	if ( gt(a,b) == 1 || equal) {
		return 1;
	}
	return 0;
}

int lte(struct Rational a, struct Rational b) {
	// TODO
	simplify(&a);
	simplify(&b);
	// equals
	const bool equal = ((a.numerator == b.numerator) && (a.denominator == b.denominator));
	// test d'égalité ou sup de fxn
	if ( lt(a,b) == 1 || equal) {
		return 1;
	}
	return 0;
}

int eq(struct Rational a, struct Rational b) {
	// TODO

	if ((a.numerator * b.denominator) == (a.denominator * b.numerator))
		return 1;
	return 0;

}

int neq(struct Rational a, struct Rational b) {
	// TODO

	if((a.numerator * b.denominator) == (a.denominator * b.numerator)) {
		return 0;
	}
	return 1;
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	// TODO
	struct Rational Sum;

	long long part_1 = a.numerator * b.denominator;
	long long part_2 = b.numerator * a.denominator;
	long long sumNum = part_1 + part_2;

	long long deNum = a.denominator * b.denominator;

	// construire la nouvelle somme appartir des deux sumNum et deNum

	set_numerator(&Sum,sumNum);
	set_denominator(&Sum,deNum);

	// simplifies la soln obtenu aprés la somme des partie
	simplify(&Sum);

	return Sum;


}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	// TODO
	struct Rational Sub;

	long long part_1 = a.numerator * b.denominator;
	long long part_2 = b.numerator * a.denominator;
	long long sumNum = part_1 - part_2;

	long long deNum = a.denominator * b.denominator;



	set_numerator(&Sub,sumNum);
	set_denominator(&Sub,deNum);
	simplify(&Sub);
	return Sub;

}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
	// TODO
	struct Rational Prod;

	long long numMul = a.numerator * b.numerator;
	long long denumMul = b.denominator * a.denominator;


	set_numerator(&Prod,numMul);
	set_denominator(&Prod,denumMul);
	simplify(&Prod);
	return Prod;
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	// TODO

	struct Rational Div;

	if(b.numerator == 0) {
		ShowMessage("Division impossible par 0", exit_erreur_rational);
	}
	else {
		struct Rational inter;
        if(b.numerator<0){
          inter.numerator=b.denominator*-1;
          inter.denominator=b.numerator*-1;
        }
        else{
		inter.numerator = b.denominator;
		inter.denominator = b.numerator;
		}

		Div = rmul(a,inter);
	}
	simplify(&Div);
	return Div;
}

struct Rational rmax(struct Rational a, struct Rational b) {
	// TODO
	if(gt(a,b) == 1) {
		return a;
	}
	return b;
}

struct Rational rmin(struct Rational a, struct Rational b) {
	// TODO
	if(lt(a,b) == 1) {
		return a;
	}
	return b;
}

void print_rational(struct Rational r) {
	// TODO
	printf("%lld/%lld", r.numerator, r.denominator);
}