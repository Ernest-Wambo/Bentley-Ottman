#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"

/********************************************************************
 * list_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'une liste doublement chaînée.
 * Le paramètre \p data correspond à la donnée à affecter au nouveau nœud.
 * 
 * @param[in] data
 * @return le nouveau nœud créé
 */
static struct list_node_t * new_list_node(void * data) {
	// TODO
	struct list_node_t * node = (struct list_node_t *)malloc(sizeof(struct list_node_t));
	node->data = data;
	node->predecessor = NULL;
	node->successor = NULL;
	return node;
}

void * get_list_node_data(const struct list_node_t * node) {
	assert(node);
	// TODO
	return node->data;
}

struct list_node_t * get_successor(const struct list_node_t* node) {
	assert(node);
	// TODO
	return node->successor;
}

struct list_node_t * get_predecessor(const struct list_node_t * node) {
	assert(node);
	// TODO
	return node->predecessor;
}

void set_list_node_data(struct list_node_t * node, void * new_data) {
	assert(node);
	// TODO
	node->data = new_data;
}

void set_successor(struct list_node_t * node, struct list_node_t * new_successor) {
	assert(node);
	// TODO
	node->successor = new_successor;
}

void set_predecessor(struct list_node_t * node, struct list_node_t * new_predecessor) {
	assert(node);
	// TODO

	node->predecessor = new_predecessor;
}

/********************************************************************
 * list_t (Double-Linked List)
 ********************************************************************/

struct list_t * new_list() {
	// TODO
	struct list_t * vide = malloc(sizeof(struct list_t ));
	vide->head = NULL;
	vide->tail = NULL;
	vide->size = 0;
	return vide;
}

int list_is_empty(const struct list_t * L) {
	assert(L);
	// TODO
	//verifie que le pointeur sur size est egal a zero
	if (L->size == 0)
		return 1;
	return 0;
}

unsigned int get_list_size(const struct list_t * L) {
	assert(L);
	// TODO
	return L->size;
}

struct list_node_t * get_list_head(const struct list_t * L) {
	assert(L);
	// TODO
	return L->head;
}

struct list_node_t * get_list_tail(const struct list_t * L) {
	assert(L);
	// TODO
	return L->tail;
}

void increase_list_size(struct list_t * L) {
	assert(L);
	// TODO
	L->size+=1;
}

void decrease_list_size(struct list_t * L) {
	assert(L);
	// TODO
	if(L->size>0)
		L->size-=1;
}

void set_list_size(struct list_t * L, unsigned int new_size) {
	assert(L);
	// TODO

		L->size = new_size;
}

void set_list_head(struct list_t * L, struct list_node_t * new_head) {
	assert(L);
	// TODO
	L->head = new_head;
}

void set_list_tail(struct list_t * L, struct list_node_t * new_tail) {
	assert(L);
	// TODO
	L->tail = new_tail;
}

void delete_list(struct list_t * L, void (*freeData)(void *)) {
	assert(L);
	// TODO
	//crée un ptr sur la tête de la list qui ce deplace sur tout les noeud de la liste tq !EstVide()
	// et a chaque niveau supprime le maillons d'access tout en ayant stocke le prochaine noeud...

		struct list_node_t * current = get_list_head(L);

	while(current !=NULL){
		struct list_node_t * next = get_successor(current);
		if(freeData != NULL) {
			freeData(get_list_node_data(current));
		}
		free(current);
		current = next;
	}
	set_list_head(L, NULL);
	set_list_tail(L, NULL);
	set_list_size(L, 0);
}

void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	assert(L);
	// TODO
	const struct list_node_t * current = get_list_head(L);

	while(current !=NULL){

		if(viewData != NULL) {
			viewData(get_list_node_data(current));
		}
		current = get_successor(current);
	}
}

void list_insert_first(struct list_t * L, void * data) {
	assert(L);
	// TODO
	struct  list_node_t * aux = new_list_node(data);
	if (aux == NULL) {
		return;
	}


	if(list_is_empty(L) == 1) {
		set_list_tail(L, aux);
		set_list_head(L, aux);
	}else {
		set_successor(aux,  get_list_head(L));
		set_predecessor(get_list_head(L), aux);
		set_list_head(L, aux);
	}

	increase_list_size(L);

}

void list_insert_last(struct list_t * L, void * data) {
	assert(L);
	// TODO
	struct list_node_t * aux = new_list_node(data);

	if (aux == NULL) {
		return;
	}

	if(!list_is_empty(L)) {
		set_predecessor(aux, get_list_tail(L));
		// aux->predecessor = L->tail;

		set_successor(get_list_tail(L), aux);
		//L->tail->successor = aux;

		set_list_tail(L, aux);
		//L->tail = aux;
		increase_list_size(L);
	}
	else {
		list_insert_first(L,data);
		free(aux);
	}

}

void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	assert(L);
	assert(node);
	// TODO
	struct list_node_t * aux = new_list_node(data);
	//cas ou le noeud apres le quel on doit rajoute ce trouve en fin de la list de element
	if(get_list_tail(L) == node) {
		list_insert_last(L, data);
	}
	else {
		set_successor(aux, get_successor(node));
			// aux->successor = node->successor;

		set_predecessor(aux, node);
			// aux->predecessor = node;
		if(get_successor(node)) {

			set_predecessor(get_successor(node), aux);
			// node->successor->predecessor = aux;
		}

		set_successor(node, aux);
		// node->successor = aux;
	increase_list_size(L);
	}
}

void * list_remove_first(struct list_t * L) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO

	void * data = get_list_node_data(get_list_head(L)); //L->head->data;
	struct list_node_t * aux = get_list_head(L);

	if(get_list_size(L) == 1) {
		//si la liste contient un seul element je le met a null
		set_list_head(L, NULL);
		set_list_tail(L, NULL);
		set_list_size(L, 0);

	}
	else {
		//sinon je change la tête pour quel soit sur le deuxieme element
		set_list_head(L, get_successor(get_list_head(L)));
		// L->head = L->head->successor;
		set_predecessor(get_list_head(L), NULL);
		// L->head->predecessor = NULL;
	}
	//liberasion de l'ancien noeud
	free(aux);

	// reduire la taille de la liste après suppression du noeud
	decrease_list_size(L);

	return data;
}

void * list_remove_last(struct list_t * L) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO

	// recuperation de la data de l'element a supprimer avant suppression
	void * data = get_list_node_data(get_list_tail(L));
	struct list_node_t * aux = get_list_tail(L);

	if(get_list_size(L) == 1) {
		//si la list contient un seul element je la transforme en liste vide
		set_list_head(L, NULL);
		set_list_tail(L, NULL);
		set_list_size(L, 0);
	}
	else {
		// sinon je change la tail pour quel soit sur l'avant dernier element


		set_list_tail(L, get_predecessor(get_list_tail(L)));
		// L->tail = L->tail->predecessor ;

		set_successor(get_list_tail(L), NULL);
		// L->tail->successor = NULL;

	}
	// libére la memoire occupé par le prècèdent derniere maillons
	free(aux);
	//reduire la taille de la liste
	decrease_list_size(L);
	//retourne la data
	return data;
}

void * list_remove_node(struct list_t * L, struct list_node_t * node) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO
	void * data = get_list_node_data(node);

	if(!get_predecessor(node)) {
		list_remove_first(L);
	}
	else if(!get_successor(node)) {
		list_remove_last(L);
	}
	else {
		struct list_node_t * before = get_predecessor(node);
		struct list_node_t * after = get_successor(node);
		free(node);
		set_successor(before, after);
		set_predecessor(after, before);
		decrease_list_size(L);
	}
	return data;
}

struct list_node_t * list_find_node(struct list_t * L, void * data) {
	assert(L);
	// TODO
	struct list_node_t * current = get_list_head(L);

	while (current != NULL) {
		if (get_list_node_data(current) == data) {
			return current;
		}
		current = get_successor(current);
	}
	return NULL;
}

void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	assert(node1);
	assert(node2);
	// TODO

	void * aux = get_list_node_data(node1);
	set_list_node_data(node1, get_list_node_data(node2));
	set_list_node_data(node2, aux);

}