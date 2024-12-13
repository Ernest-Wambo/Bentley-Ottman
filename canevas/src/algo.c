#include "algo.h"

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"
#include "rational.h"
#include "list.h"
#include "tree.h"
#include "geometry.h"

// ATTENTION : Pour simplifier vos algorithmes, pensez à comparer les deux points
// de chaque segment à l'aide de la fonction point_precedes et enregistrer le point
// qui précède sur le membre endpoint1 de la struct Segment, tandis que l'autre
// point sur le membre endpoint2 de la struct Segment.
struct list_t * load_segments(const char * input_filename) {
	// TODO
	struct list_t * L = new_list();
	char fichier[100];
	snprintf(fichier, 100, "data/%s", input_filename);

	FILE * ptr = fopen(fichier, "r");

	if(ptr == NULL) {
		fprintf(stderr, "Fichier non ouvert");
		return NULL;
	}
	char line[256];
	const unsigned int maxRationalparLigne = 8;

		while(fgets(line,sizeof(line), ptr)) {

			long long x1_Num, x1_Den, y1_Num, y1_Den;
			long long x2_Num, x2_Den, y2_Num, y2_Den;

			if(sscanf(line, "%lld/%lld,%lld/%lld %lld/%lld,%lld/%lld", &x1_Num, &x1_Den, &y1_Num, &y1_Den, &x2_Num, &x2_Den, &y2_Num, &y2_Den) != maxRationalparLigne ) {
				fprintf(stderr, "Erreur : format incorrect dans le fichier\n");
				continue;
			}

				// Créer les points
				struct Point * point1 = malloc(sizeof(struct Point));
				struct Point * point2 = malloc(sizeof(struct Point));

				set_numerator(&(point1->x), x1_Num);
				set_denominator(&(point1->x), x1_Den);
				set_numerator(&(point1->y), y1_Num);
				set_denominator(&(point1->y), y1_Den);

				set_numerator(&(point2->x), x2_Num);
				set_denominator(&(point2->x), x2_Den);
				set_numerator(&(point2->y), y2_Num);
				set_denominator(&(point2->y), y2_Den);

				// Comparer les deux points et organiser endpoint1/endpoint2
				struct Point * endpoint1 = point1;
				struct Point * endpoint2 = point2;

				if (point_precedes(point2, point1) == 1) {
					endpoint1 = point2;
					endpoint2 = point1;
				}

				// Créer le segment avec les points triés
				struct Segment * segment = malloc(sizeof(struct Segment));
				segment->endpoint1 = endpoint1;
				segment->endpoint2 = endpoint2;

				// Ajouter le segment à la liste
				list_insert_last(L, segment);
			}
			fclose(ptr);
		return L;
	}


void save_intersections(const char * output_filename, const struct list_t * intersections) {
	// TODO

}

struct list_t * all_pairs(const struct list_t * segments) {
	assert(segments);
	// TODO
}

///////////////////////////////////////////////////////////////////////////////
//////////////////// ALGORITHME DE Bentley-Ottmann ///////////////////////////
///////////////////////////////////////////////////////////////////////////////

struct Event * new_event(int type, struct Point * event_point, struct Segment * s1, struct Segment * s2) {
	// TODO
}

int get_event_type(const struct Event * event) {
	assert(event);
	// TODO
}

struct Point * get_event_point(const struct Event * event) {
	assert(event);
	// TODO
}

struct Segment * get_event_segment1(const struct Event * event) {
	assert(event);
	// TODO
}

struct Segment * get_event_segment2(const struct Event * event) {
	assert(event);
	// TODO
}

/**
 * Initialise la structure des événements (arbre binaire de recherche) avec les
 * événements connus d'avance (début et fin des segments de la liste
 * \p segments ).
 * Pour rappel, l'arbre est ordonné selon l'ordre impliqué par la fonction
 * point_precedes.
 *
 * @param[in] segments
 * @return l'arbre des événements connus d'avance
 */
static struct tree_t * initialize_events(const struct list_t * segments) {
	assert(segments);
	// TODO
}

/**
 * Vérifie si les segments \p s1 et \p s2 s'intersectent après la position de
 * l'événement \p event . Si oui et si cette intersection n'est pas détectée
 * auparavant, elle sera ajoutée dans la structure des événements (\p events ),
 * ainsi que dans la liste des intersections (\p intersections ).
 *
 * @param[in] s1
 * @param[in] s2
 * @param[in] event
 * @param[in,out] events
 * @param[in,out] intersections
 */
static void test_and_set_intersection(struct Segment * s1, struct Segment * s2, struct Event * event, struct tree_t * events, struct list_t * intersections) {
	assert(s1);
	assert(s2);
	assert(event);
	assert(events);
	assert(intersections);
	// TODO
}

/**
 * Gestion de l'événement \p event de type intersection.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
static void handle_intersection_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}

/**
 * Gestion de l'événement \p event de type begin.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
static void handle_begin_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}

/**
 * Gestion de l'événement \p event de type end.
 * L'état de la ligne de balayage décrite par la liste \p status doit être mis
 * à jour. La structure des événements (\p events ) ainsi que la liste des
 * intersections (\p intersections ) seront éventuellement mises à jour si une
 * nouvelle intersection sera détectée (utilisez la procedure
 * test_and_set_intersection).
 *
 * @param[in] event
 * @param[in,out] status
 * @param[in,out] events
 * @param[in,out] intersections
 */
static void handle_end_event(struct Event * event, struct list_t * status, struct tree_t * events, struct list_t * intersections) {
	assert(event);
	assert(status);
	assert(events);
	assert(intersections);
	// TODO
}

struct list_t * BentleyOttmann(const struct list_t * segments) {
	assert(segments);
	// TODO
}
