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
	// chemin du fichier
	char fichier[100];
	snprintf(fichier, 100, "data/%s", output_filename);


	FILE * ptr = fopen(fichier, "w");
	if (!ptr) {
		ShowMessage("Fichier non créé : pointeur NULL", 1);
	}

	// Cas liste vide
	if (list_is_empty(intersections) == 1) {
		fprintf(ptr, "Aucune intersection\n");
		fclose(ptr);
		return;
	}

	// Liste non vide
	struct list_node_t * current = get_list_head(intersections);
	while (current != NULL) {
		struct Point * intersection = (struct Point *)get_list_node_data(current);
		fprintf(ptr, "%lld/%lld, %lld/%lld\n",
			   get_numerator(intersection->x), get_denominator(intersection->x),
			   get_numerator(intersection->y), get_denominator(intersection->y));
		current = get_successor(current);
	}

	fclose(ptr);

}

struct list_t * all_pairs(const struct list_t * segments) {
	assert(segments);
	// TODO

	struct list_t * intersections = new_list();

	// Parcours de la liste de segments
	struct list_node_t * current1 = get_list_head(segments);

	while (current1 != NULL) {
		struct Segment * segment1 = (struct Segment *)get_list_node_data(current1);

		struct list_node_t * current2 = get_successor(current1);

		while (current2 != NULL) {

			struct Segment * segment2 = (struct Segment *)get_list_node_data(current2);

			// Vérifier s'il y a une intersection
			struct Point * intersection = get_intersection_point(segment1, segment2);

			if (intersection != NULL) {

				// Ajouter le point d'intersection à la liste
				struct Point * new_point = malloc(sizeof(struct Point));

				*new_point = * intersection;
				list_insert_last(intersections, new_point);
			}

			current2 = get_successor(current2);
		}

		current1 = get_successor(current1);
	}

	return intersections;
}

///////////////////////////////////////////////////////////////////////////////
//////////////////// ALGORITHME DE Bentley-Ottmann ///////////////////////////
///////////////////////////////////////////////////////////////////////////////

struct Event * new_event(int type, struct Point * event_point, struct Segment * s1, struct Segment * s2) {
	// TODO
	struct Event *event= malloc(sizeof(struct Event));
	event->type = type;
	event->event_point=event_point;
	event->s1=s1;
	event->s2=s2;
	return event;
}

int get_event_type(const struct Event * event) {
	assert(event);
	// TODO
	return event->type;
}

struct Point * get_event_point(const struct Event * event) {
	assert(event);
	// TODO
	return event->event_point;
}

struct Segment * get_event_segment1(const struct Event * event) {
	assert(event);
	// TODO
	return event->s1;
}

struct Segment * get_event_segment2(const struct Event * event) {
	assert(event);
	// TODO
	return event->s2;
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
	struct list_t *segments_mod=segments; // pour pouvoir diminuer la liste
	struct Event *event_to_add;
	struct tree_t *starting_events = new_tree();
	struct Point *point;
	while (!list_is_empty(segments_mod))
	{
		// les 3 lignes suivantes ajoutent le début du segment comme evenement dans l'arbre
		point=get_endpoint1(get_list_node_data(get_list_head(segments_mod)));
		event_to_add=new_event(1,point,get_list_node_data(get_list_head(segments)),NULL);
		tree_insert(starting_events,point,event_to_add,point_precedes);

		// les 3 lignes suivantes ajoutent la fin du segment comme evenement dans l'arbre
		point=get_endpoint2(get_list_node_data(get_list_head(segments)));
		event_to_add=new_event(2,point,get_list_node_data(get_list_head(segments)),NULL);
		tree_insert(starting_events,point,event_to_add,point_precedes);

		list_remove_first(segments_mod);
	}
	return starting_events;

	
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
	if(do_intersect(s1,s2)==1) // fast fail si pas d'intersection alors pas besoin de continuer
	{
		struct Point *intersection=get_intersection_point(s1,s2);
		if(0==point_precedes(intersection,event->event_point)) // si l'intersection est après l'evenement on continue
		{
			if(list_find_node(intersections,intersection)==NULL) // si l'intersection est pas dans la liste on l'ajoute a la liste et a l'arbre
			{
				struct Event *event_to_add=new_event(0,intersection,s1,s2);
				tree_insert(events,intersection,event_to_add,point_precedes);
				list_insert_last(intersections,intersection);
			}
		}
	}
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
