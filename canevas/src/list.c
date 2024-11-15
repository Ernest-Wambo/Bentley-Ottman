#include "list.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "util.h"
int exit_erreur = 1;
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
	struct list_t * vide = (struct list_t*)malloc(sizeof(struct list_t ));
	vide->head = NULL;
	vide->tail = NULL;
	vide->size = 0;
	return vide;
}

int list_is_empty(const struct list_t * L) {
	assert(L);
	// TODO
	return L->size == 0;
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
		struct list_node_t * current = L->head;

	while(current !=NULL){
		struct list_node_t * next = current ->successor;
		if(freeData != NULL) {
			freeData(current->data);
		}
		free(current);
		current = next;
	}
	L->size = 0;
}

void view_list(const struct list_t * L, void (*viewData)(const void *)) {
	assert(L);
	// TODO
	const struct list_node_t * current = L->head;

	while(current !=NULL){
		if(viewData != NULL) {
			viewData(current->data);
		}
		current = current->successor;
	}
}

void list_insert_first(struct list_t * L, void * data) {
	assert(L);
	// TODO
	struct  list_node_t * aux = malloc(sizeof(struct  list_node_t));
	if(!aux) {
		ShowMessage("fuite de memoire pour insertion", exit_erreur);
	}
	aux = new_list();
	aux->data = data;
	aux->successor = L->head;
	L->head = aux;



}

void list_insert_last(struct list_t * L, void * data) {
	assert(L);
	// TODO
}

void list_insert_after(struct list_t * L, void * data, struct list_node_t * node) {
	assert(L);
	assert(node);
	// TODO
}

void * list_remove_first(struct list_t * L) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO
}

void * list_remove_last(struct list_t * L) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO
}

void * list_remove_node(struct list_t * L, struct list_node_t * node) {
	assert(L);
	assert(get_list_head(L) && get_list_tail(L));
	// TODO
}

struct list_node_t * list_find_node(struct list_t * L, void * data) {
	assert(L);
	// TODO
}

void list_swap_nodes_data(struct list_node_t * node1, struct list_node_t * node2) {
	assert(node1);
	assert(node2);
	// TODO
}