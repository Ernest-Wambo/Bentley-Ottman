#include "geometry.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "rational.h"
#include "util.h"
int exit_erreur_geometrie = 1;
struct Point * new_point(struct Rational x, struct Rational y) {
	// TODO
	struct Point * p = malloc(sizeof(struct Point));
	if(p == NULL) {
		ShowMessage("L'allocation de la memoire à échoue pour la creation d'un nouveau point", exit_erreur_geometrie);
	}
	p->x = x;
	p->y = y;

	return p;
}

struct Rational get_x(const struct Point * p) {
	assert(p);
	// TODO
	return p->x;
}

struct Rational get_y(const struct Point * p) {
	assert(p);
	// TODO
	return p->y;
}

void set_x(struct Point * p, struct Rational new_x) {
	assert(p);
	// TODO
	p->x = new_x;
}

void set_y(struct Point * p, struct Rational new_y) {
	assert(p);
	// TODO
	p->y = new_y;
}

void print_point(const void * p) {
	assert(p);
	// TODO
	struct Point * pt = (struct Point *)p;

	printf("(");
	print_rational(pt->x);
	printf(", ");

	print_rational(pt->y);
	printf(")");


}

struct Segment * new_segment(struct Point * endpoint1, struct Point * endpoint2) {
	// TODO
	struct Segment * s = malloc(sizeof(struct Segment));
	if(s == NULL) {
		ShowMessage("L'allocation de la memoire pour le nouveau segment à échouer", exit_erreur_geometrie);
	}
	s->endpoint1 = endpoint1;
	s->endpoint2 = endpoint2;

	return s;
}

void free_segment(void * s) {
	assert(s);
	// TODO
	free(((struct Segment *)s)->endpoint1);
	free(((struct Segment *)s)->endpoint2);
	free(s);
}

struct Point * get_endpoint1(const struct Segment * s) {
	assert(s);
	// TODO
	return s->endpoint1;
}

struct Point * get_endpoint2(const struct Segment * s) {
	assert(s);
	// TODO
	return s->endpoint2;
}

void set_endpoint1(struct Segment * s, struct Point * new_endpoint) {
	assert(s);
	assert(new_endpoint);
	// TODO
	s->endpoint1 = new_endpoint;
}

void set_endpoint2(struct Segment * s, struct Point * new_endpoint) {
	assert(s);
	assert(new_endpoint);
	// TODO
	s->endpoint2 = new_endpoint;
}

void print_segment(const void * s) {
	assert(s);
	// TODO
	struct Segment * seg = (struct Segment *)s;

	printf("{");
	print_point(seg->endpoint1);
	printf(", ");
	print_point(seg->endpoint2);
	printf("}\n");

}

int point_precedes(const void * p1, const void * p2) {
	assert(p1);
	assert(p2);
	// TODO
	struct Point * p1p = (struct Point *)p1;

	struct Point * p2p = (struct Point *)p2;

	if(lt(p1p->x, p2p->x) == 1)
		return 1;
	if(eq(p1p->x, p2p->x) == 1 && gt(p1p->y, p2p->y) == 1)
		return 1;
	return 0;

}

int segment_precedes(const struct Segment * s1, const struct Segment * s2, struct Rational x0) {
	assert(s1);
	assert(s2);
	assert(lte(rmin(get_x(get_endpoint1(s1)), get_x(get_endpoint2(s1))), x0) &&
		   lte(x0, rmax(get_x(get_endpoint1(s1)), get_x(get_endpoint2(s1)))));
	assert(lte(rmin(get_x(get_endpoint1(s2)), get_x(get_endpoint2(s2))), x0) &&
		   lte(x0, rmax(get_x(get_endpoint1(s2)), get_x(get_endpoint2(s2)))));

	// TODO


	struct Rational eps ={1, 100000000000LL};
	// je garde tout les point de chaque segment dans des espace de stockage pour une meilleur manip
	struct Rational zero = {0, 1};
	struct Point * s1Endpoint1 = s1->endpoint1;
	struct Point * s1Endpoint2 = s1->endpoint2;

	struct Point * s2Endpoint1 = s2->endpoint1;
	struct Point * s2Endpoint2 = s2->endpoint2;

	struct Rational Gradient1;

	// i calculate the gradient of the slop dy/dx(m) = (y2-y1)/(x2-x1) hoping to use it in y = mx + c where x = x0 and the y is to be calculated.

	struct Rational dx1 = rsub(s1Endpoint2->x, s1Endpoint1->x);
	struct Rational dy1 = rsub(s1Endpoint2->y, s1Endpoint1->y);

	if(eq(dx1, zero) || eq(dy1, zero)) {
		set_numerator(&Gradient1, 0);
		set_denominator(&Gradient1, 1);
	}
	else {
		Gradient1 = rdiv(dx1, dy1);
	}

	// using the value of the gradient i calculate the coordinate of c for segment 1 and complete the point
	struct Rational c1 = rsub(s1Endpoint1->y, rmul(Gradient1, s1Endpoint1->x));
	struct Rational y1 = radd(rmul(Gradient1, x0), c1);



	// same for the second segment....
	struct Rational dx2 = rsub(s2Endpoint2->x, s2Endpoint1->x);
	struct Rational dy2 = rsub(s2Endpoint2->y, s2Endpoint1->y);

	struct Rational Gradient2;

	if(eq(dx2, zero) || eq(dy2, zero)) {
		set_numerator(&Gradient2, 0);
		set_denominator(&Gradient2, 1);
	}
	else {
		Gradient2 = rdiv(dx2, dy2);
	}


	struct Rational c2 = rsub(s2Endpoint1->y, rmul(Gradient2, s2Endpoint1->x));
	struct Rational y2 = radd(rmul(Gradient2, x0), c2);


	// compare both to see which one precede the other
	if(gt(y1, y2)) return 1;
	if(eq(y1, y2)) {
		return segment_precedes(s1, s2, radd(eps,x0));
	}
	return 0;
}

/**
 * Vérifie l'orientation du point \p q par rapport au segment défini par les points \p p et \p r .
 *
 * @param[in] p
 * @param[in] q
 * @param[in] r
 * @return
 * 0 si les trois points sont colinéaires,
 * 1 si \p q se trouve dans le sens horaire (clockwise) par rapport au segment [\p p, \p r ],
 * -1 si \p q se trouve dans le sens anti-horaire (counterclockwise) par rapport au segment [\p p, \p r ].
 */
static int get_orientation(const struct Point * p, const struct Point * q, const struct Point * r) {
	assert(p);
	assert(q);
	assert(r);
	struct Rational val =
				rsub(
					rmul(
						rsub(get_y(q), get_y(p)),
						rsub(get_x(r), get_x(q))
						),
					rmul(
						rsub(get_x(q), get_x(p)),
						rsub(get_y(r), get_y(q))
						)
					);
	if (eq(val, (struct Rational) {0,1}))
		return 0;
	else if (gt(val, (struct Rational) {0,1}))
		return 1;
	else
		return -1;
}

/**
 * Vérifie si le point \p q est inclus dans le carré défini par les points \p p et \p r .
 * Si \p p , \p q , \p r sont colinéaires, alors \p q se trouve dans le segment [\p p, \p r ].
 *
 * Remarque : Si le point \p q se trouve dans le bord du carré défini par les points \p p et \p r ,
 * alors on considère que \p q est inclus dans le carré.
 *
 * @param[in] p
 * @param[in] q
 * @param[in] r
 * @return 1 si \p q est inclus dans le carré définit par les points \p p et \p r , sinon 0.
 */
static int is_included(const struct Point * p, const struct Point * q, const struct Point * r) {
	assert(p);
	assert(q);
	assert(r);
	if (lte(rmin(get_x(p), get_x(r)), get_x(q)) && lte(get_x(q), rmax(get_x(p), get_x(r))) &&
		lte(rmin(get_y(p), get_y(r)), get_y(q)) && lte(get_y(q), rmax(get_y(p), get_y(r))))
			return 1;
	return 0;
}

int do_intersect(const struct Segment * s1, const struct Segment * s2) {
	assert(s1);
	assert(s2);

	// Find the four orientations needed for general and special cases
	int o1 = get_orientation(get_endpoint1(s1), get_endpoint2(s1), get_endpoint1(s2));
	int o2 = get_orientation(get_endpoint1(s1), get_endpoint2(s1), get_endpoint2(s2));
	int o3 = get_orientation(get_endpoint1(s2), get_endpoint2(s2), get_endpoint1(s1));
	int o4 = get_orientation(get_endpoint1(s2), get_endpoint2(s2), get_endpoint2(s1));

	// General case
	if ((min(o1, o2) == -1 && max(o1, o2) == 1) && (min(o3, o4) == -1 && max(o3, o4) == 1)) return 1;

	// Special Cases
	// p1, q1 and p2 are co-linear and p2 lies on segment p1q1
	if (o1 == 0 && is_included(get_endpoint1(s1), get_endpoint1(s2), get_endpoint2(s1))) {
		return 2;
	}

	// p1, q1 and q2 are co-linear and q2 lies on segment p1q1
	if (o2 == 0 && is_included(get_endpoint1(s1), get_endpoint2(s2), get_endpoint2(s1))) {
		return 2;
	}

	// p2, q2 and p1 are co-linear and p1 lies on segment p2q2
	if (o3 == 0 && is_included(get_endpoint1(s2), get_endpoint1(s1), get_endpoint2(s2))) {
		return 2;
	}

	// p2, q2 and q1 are co-linear and q1 lies on segment p2q2
	if (o4 == 0 && is_included(get_endpoint1(s2), get_endpoint2(s1), get_endpoint2(s2))) {
		return 2;
	}

	return 0; // Doesn't fall in any of the above cases
}

struct Point * get_intersection_point(const struct Segment * s1, const struct Segment * s2) {
	assert(s1);
	assert(s2);

	// TODO
	int aux = do_intersect(s1, s2);
	if (aux == 0) return NULL;
	if (aux == 2)
		ShowMessage("violation de l'hypothèse de notre algorithme : pas plus qu'un événement sur un seul point.", exit_erreur_geometrie);
	if (aux == 1) {

		const struct Point * A = get_endpoint1(s1);
		const struct Point * B = get_endpoint2(s1);
		const struct Point * C = get_endpoint1(s2);
		const struct Point * D = get_endpoint2(s2);

		struct Rational det = rsub(rmul(rsub(B->x, A->x), rsub(D->y, C->y)),
								   rmul(rsub(B->y, A->y), rsub(D->x, C->x)));

		struct Rational t = rdiv(rsub(rmul(rsub(C->x, A->x), rsub(D->y, C->y)),
									 rmul(rsub(C->y, A->y), rsub(D->x, C->x))), det);

		struct Rational u = rdiv(rsub(rmul(rsub(C->x, A->x), rsub(B->y, A->y)),
									  rmul(rsub(C->y, A->y), rsub(B->x, A->x))), det);

		simplify(&t); simplify(&u);

		struct Rational zero = {0,1}, one = {1, 1}; ;

		if (gte(t, zero ) && lte(t, one) &&
		   gte(u, zero) && lte(u, one)) {

			// Calcul du point d'intersection
			struct Point * intersection = malloc(sizeof(struct Point));
			intersection->x = radd(A->x, rmul(t, rsub(B->x, A->x)));
			intersection->y = radd(A->y, rmul(t, rsub(B->y, A->y)));
			return intersection;
		   }
	}

	return NULL;
}
