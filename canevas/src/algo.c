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


	FILE * ptr = fopen(input_filename, "r");

	if(ptr == NULL) {
		fprintf(stderr, "Fichier non ouvert -\n");
		return NULL;
	}
	char line[256];
	const int maxRationalparLigne = 8;

		while(fgets(line,sizeof(line), ptr)) {

			long long x1_Num, x1_Den, y1_Num, y1_Den;
			long long x2_Num, x2_Den, y2_Num, y2_Den;

			if(sscanf(line, "%lld/%lld,%lld/%lld %lld/%lld,%lld/%lld", &x1_Num, &x1_Den, &y1_Num, &y1_Den, &x2_Num, &x2_Den, &y2_Num, &y2_Den) != maxRationalparLigne ) {
				ShowMessage( "Erreur : format incorrect dans le fichier\n", 1);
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

	FILE * ptr = fopen(output_filename, "w");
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

		struct Point * intersection = get_list_node_data(current);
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

		struct Segment * segment1 = get_list_node_data(current1);

		struct list_node_t * current2 = get_successor(current1);

		while (current2 != NULL) {


			struct Segment * segment2 = get_list_node_data(current2);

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
	struct Event * event = malloc(sizeof(struct Event));
	event->type = type;
	event->event_point = event_point;
	event->s1 = s1;
	event->s2 = s2;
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

	struct tree_t * events = new_tree();
	if (events == NULL) {
		ShowMessage("echec : allocation failed ", 1);
	}

	struct list_node_t * current = get_list_head(segments);

	int i = 0;
	while (current != NULL) {

		struct Segment * seg = get_list_node_data(current);

		struct Point * deb = get_endpoint1(seg);

		struct Point * fin = get_endpoint2(seg);


		// debut de l'evenement
		struct Event * debEvent = new_event(1, deb, seg, NULL);

		if (!debEvent) {
			ShowMessage("Struct event failed ", 1);
		}

		// fin de l'evenment
		struct Event * finEvent = new_event(2, fin, seg, NULL);

		//insertion dans l'arbre
		tree_insert(events, deb, debEvent, point_precedes);
		tree_insert(events, fin, finEvent, point_precedes);

		current = get_successor(current);
		free_segment(seg);

	}

	return events;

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
	struct Point * intersectPt = get_intersection_point(s1, s2);

	if (intersectPt != NULL) {
		// verifie si l'intersection est apres l'evenement courant
		if (point_precedes(get_event_point(event), intersectPt) == 1) {
			struct Event * intersectionEvent = new_event(0, intersectPt, s1, s2);

			// verifie si l'intersection n'a pas encore été detecté
			if (list_find_node(intersections, intersectPt) == NULL) {
				tree_insert(events,intersectPt, intersectionEvent, point_precedes);
				list_insert_last(intersections, intersectPt);

			}
		}
	}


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

	// Récupération des segments associés à l'événement d'intersection
	struct Segment * s1 = get_event_segment1(event);
	struct Segment * s2 = get_event_segment2(event);

	// Rechercher les nœuds correspondants dans la liste status
	struct list_node_t * node1 = list_find_node(status, s1);
	struct list_node_t * node2 = list_find_node(status, s2);

	if (!node1 || !node2) {
		ShowMessage("Erreur segment non trouvé dans le status", 1);
		return;
	}

	// Obtenir le prédécesseur de s1 et le successeur de s2
	struct list_node_t * prec = get_predecessor(node1);
	struct list_node_t * suiv = get_successor(node2);

/* A enleve dans end event seulement	// Supprimer les nœuds s1 et s2 de la liste status
	list_remove_node(status, node1);
	list_remove_node(status, node2);
*/

	// Réinsérer les segments dans l’ordre inversé : s2 avant s1

	/*if (prec != NULL) {
		list_insert_after(status, s2, prec);
	} else {
		list_insert_first(status, s2);
	}
	list_insert_after(status, s1, list_find_node(status, s2));
	*/
	list_swap_nodes_data(node1, node2);

	// Vérifier les nouvelles intersections avec le prédécesseur et le successeur
	if (prec != NULL) {

		test_and_set_intersection(get_list_node_data(prec), s2, event, events, intersections);
	}
	if (suiv != NULL) {

		test_and_set_intersection(s1, get_list_node_data(suiv), event, events, intersections);
	}
}
/**
 *FOnction auxiliare d'insertion a la bonne position dans la liste
 *de segment
 * @param[in, out] status
 * @param[in] new_segment
 ** /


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

	struct Segment * segment = get_event_segment1(event);
	//TODO ceate a function to insert in the correct position in the list of status
	list_insert_last(status, segment);

	// Find the node for the newly added segment in the status list
	struct list_node_t * segment_node = list_find_node(status, segment);
	struct list_node_t * prev_node = get_predecessor(segment_node);
	struct list_node_t * next_node = get_successor(segment_node);

	// Retrieve the neighboring segments
	/*struct Segment *	prev_segment ;
	struct Segment * next_segment;

	if ( prev_node != NULL) {
		prev_segment = get_list_node_data(prev_node);
	}
	if (next_node != NULL) {
		next_segment = get_list_node_data(next_node);
	}
	*/
	 /*struct Segment * prev_segment = prev_node ? get_list_node_data(prev_node) : NULL;
	struct Segment * next_segment = next_node ? get_list_node_data(next_node) : NULL;*/

	// Check for intersections with the previous segment
	if ((!prev_node)) {
		test_and_set_intersection( get_list_node_data(prev_node), segment, event, events, intersections);
	}
	if (!next_node) {
		test_and_set_intersection(segment, get_list_node_data(next_node), event, events, intersections);
	}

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
	struct Segment * segment = get_event_segment1(event);

	struct list_node_t * noeud = list_find_node(status, segment);

	if (noeud != NULL) {
		struct list_node_t * seg_prec = get_predecessor(noeud);
		struct list_node_t * seg_suiv = get_successor(noeud);

		list_remove_node(status, noeud);

	//	struct Segment * prev_seg = get_list_node_data(seg_prec);
	//	struct Segment * next_seg = get_list_node_data(seg_suiv);

		if (seg_prec  && seg_suiv) {
			test_and_set_intersection(get_list_node_data(seg_prec), get_list_node_data(seg_suiv), event, events, intersections);
		}
	}


}

struct list_t * BentleyOttmann(const struct list_t * segments) {
	assert(segments);
	// TODO

	struct list_t * intersection = new_list();
	if (!intersection) {
		ShowMessage("probleme", 1);
	}
	printf("yo \n\n");
	struct tree_t * events = initialize_events(segments);
	printf("yo \n\n");

	struct tree_node_t * test = get_tree_node_key(events->root);
	printf("Ultimate \n\n\n");
	print_point(test);

	if (!events) {
		delete_list(intersection, free);
		ShowMessage("Error: Could not initialize events.\n", 1);
		return NULL;
	}

	struct list_t * status = new_list();
	printf("%d", events->size);

	/*if (!status) {
		delete_list(intersection, free);
		delete_tree(events, free_segment, free);
		ShowMessage("Error: Could not create status list.\n", 1);
		return NULL;
	}*/


	while (tree_is_empty(events) != 1) {

		const struct tree_node_t * min = tree_find_min(events->root);
		struct Event * event = get_tree_node_data(min);
		/*if (!event) {
			ShowMessage("Error: Could not initialize events.\n", 1);
			break;
		}*/

		switch (get_event_type(event)) {
			case 1:
				handle_begin_event(event, status, events, intersection);
				break;
			case 2:
				handle_end_event(event, status, events, intersection);
				break;
			case 0:
				handle_intersection_event(event, status, events, intersection);
				break;
			default:
				printf("Unexpected event type \n");
			break;
		}
		tree_remove(events, get_event_point(event), point_precedes );
		 free(event);

	}


	delete_tree(events,free, free);
	delete_list(status, free_segment);

	return intersection;
}
