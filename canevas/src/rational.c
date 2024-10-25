#include "rational.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"
int exit_erreur = 1;
long long get_numerator(struct Rational r) {
	// TODO
	return r.denominator;
}

long long get_denominator(struct Rational r) {
	// TODO
	return r.numerator;

}

void set_numerator(struct Rational * r, long long new_numerator) {
	assert(r);
	// TODO
	if(new_numerator<0)
		ShowMessage("Le numerateur doit être positif et numérique", exit_erreur);
	else
		r->numerator = new_numerator;
}

void set_denominator(struct Rational * r, long long new_denominator) {
	assert(r);
	// TODO
	if(new_denominator<0)
		ShowMessage("Le denominateur est nécessairement positive et non null", exit_erreur);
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
	if((a.numerator * b.denominator) - (a.denominator * b.numerator) > 0 ){
		return 1;
	}
	return 0;
}

int lt(struct Rational a, struct Rational b) {
	// TODO
	if((a.numerator * b.denominator) - (a.denominator * b.numerator) > 0 ){
		return 0;
	}
	return 1;
}

int gte(struct Rational a, struct Rational b) {
	// TODO
}

int lte(struct Rational a, struct Rational b) {
	// TODO
}

int eq(struct Rational a, struct Rational b) {
	// TODO
}

int neq(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational radd(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rsub(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rmul(struct Rational a, struct Rational b) {
	// TODO
}

// Pensez à simplifier le résultat.
struct Rational rdiv(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmax(struct Rational a, struct Rational b) {
	// TODO
}

struct Rational rmin(struct Rational a, struct Rational b) {
	// TODO
}

void print_rational(struct Rational r) {
	// TODO
}