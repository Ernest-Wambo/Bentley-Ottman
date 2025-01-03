#include "tree.h"

#include <assert.h>
#include <list.h>
#include <stdio.h>
#include <stdlib.h>

#include "util.h"

/********************************************************************
 * tree_node_t
 ********************************************************************/

/**
 * Construit et initialise un nouveau nœud d'un arbre binaire de recherche.
 * Le facteur d'équilibre est initialisé à zero.
 * 
 * @param[in] key Clé du nouveau nœud.
 * @param[in] data Donnée à affecter au nouveau nœud.
 * @return le nouveau nœud créé
 */
static struct tree_node_t * new_tree_node(void * key, void * data) {
	// TODO
	struct tree_node_t * nwArbre = malloc(sizeof(struct tree_node_t));
	nwArbre->data = data;
	nwArbre->key = key;
	nwArbre->left = NULL;
	nwArbre->right = NULL;
	return nwArbre;
}

void * get_tree_node_key(const struct tree_node_t * node) {
	assert(node);
	// TODO
	return node->key;
}

void * get_tree_node_data(const struct tree_node_t * node) {
	assert(node);
	// TODO
	return node->data;
}

struct tree_node_t * get_left(const struct tree_node_t * node) {
	assert(node);
	// TODO
	return node->left;
}

struct tree_node_t * get_right(const struct tree_node_t * node) {
	assert(node);
	// TODO
	return node->right;
}

void set_tree_node_key(struct tree_node_t * node, void * new_key) {
	assert(node);
	// TODO
	node->key = new_key;
}

void set_tree_node_data(struct tree_node_t * node, void * new_data) {
	assert(node);
	// TODO
	node->data = new_data;
}

void set_left(struct tree_node_t * node, struct tree_node_t * new_left) {
	assert(node);
	// TODO
	node->left = new_left;
}

void set_right(struct tree_node_t * node, struct tree_node_t * new_right) {
	assert(node);
	// TODO
	node->right = new_right;
}

/*********************************************************************
 * tree_t
 *********************************************************************/

struct tree_t * new_tree() {
	// TODO
	struct tree_t * nw_tree = malloc(sizeof(struct tree_t));
	if( nw_tree == NULL) {
		ShowMessage("Echec allocation memoire", 1);
	}
	nw_tree->root = NULL;
	nw_tree->size = 0;

	return nw_tree;
}

int tree_is_empty(const struct tree_t * T) {
	assert(T);
	// TODO
	if(T->root == NULL) {
		return 1;
	}
	return 0;
}

unsigned int get_tree_size(const struct tree_t * T) {
	assert(T);
	// TODO
	return T->size;
}

struct tree_node_t * get_root(const struct tree_t * T) {
	assert(T);
	// TODO
	return T->root;
}

void increase_tree_size(struct tree_t * T) {
	assert(T);
	// TODO
	T->size += 1;
}

void decrease_tree_size(struct tree_t * T) {
	assert(T);
	// TODO
	if (T->size > 0) {
		T->size -=1;
	}

}

void set_root(struct tree_t * T, struct tree_node_t * new_root) {
	assert(T);
	// TODO
	T->root = new_root;
}

/**
 * Libérer récursivement le sous-arbre raciné au nœud \p curr .
 * Dans le cas où le pointeur de fonction \p freeKey (respectivement
 * \p freeData ) n'est pas NULL, la mémoire de la clé (respectivement de la
 * donnée) du nœud actuel est aussi libérée.
 * NB : procédure récursive.
 * 
 * @param[in] curr
 * @param[in] freeKey 
 * @param[in] freeData 
 */
static void delete_tree_node(struct tree_node_t * curr, void (*freeKey)(void *), void (*freeData)(void *)) {
	// TODO
	if(curr == NULL) {
		return;
	}

	delete_tree_node(curr->left, freeKey, freeData);

	delete_tree_node(curr->right, freeKey, freeData);

	if(freeKey != NULL && curr->key != NULL) {
		freeKey(curr->key);
	}

	if(freeData != NULL && curr->data != NULL) {
		freeData(curr->data);
	}

	free(curr);
}

// NB : Utiliser la procédure récursive delete_tree_node.
void delete_tree(struct tree_t * T, void (*freeKey)(void *), void (*freeData)(void *)) {
	assert(T);
	// TODO

	delete_tree_node(T->root, freeKey, freeData);

	T->root = NULL;
	T->size = 0;

	free(T);
}

/**
 * Afficher récursivement le sous-arbre raciné au nœud \p curr en utilisant un
 * ordre infixe.
 * NB : procédure récursive.
 *
 * @param[in] curr 
 * @param[in] viewKey 
 * @param[in] viewData 
 */
static void view_tree_inorder(struct tree_node_t * curr, void (*viewKey)(const void *), void (*viewData)(const void *)) {
	// TODO
	// cas de base : si le noeud est NULL
	if(curr == NULL) {
		printf("HERE");
		return;
	}
	view_tree_inorder(curr->left, viewKey, viewData);

	printf("Visiting node: ");
	if(curr->key != NULL) {
		viewKey(curr->key);
	}else {
		printf("NULL");
	}
	if(curr->data != NULL ) {
		viewData(curr->data);
	} else {
		printf("NULL data");
	}
	printf("\n");

	view_tree_inorder(curr->right, viewKey, viewData);
}

// NB : Utiliser la procédure récursive view_tree_inorder.
void view_tree(const struct tree_t * T, void (*viewKey)(const void * key), void (*viewData)(const void * data)) {
	assert(T);
	// TODO
	printf("Affichage de l'arbre en ordre infixe :\n");
	view_tree_inorder(T->root, viewKey, viewData);

}

/**
 * Insérer un nouveau nœud de clé \p key et de donnée \p data au sous-arbre
 * binaire de recherche raciné au nœud \p curr .
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes .
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key 
 * @param[in] data 
 * @param[in] precedes
 */
static void insert_tree_node(struct tree_node_t ** curr, void * key, void * data,
							int (*precedes)(const void *, const void *)) {
	// TODO
	if(*curr == NULL) {
		*curr = malloc(sizeof(struct tree_node_t));
		assert(*curr != NULL);

		(*curr)->key = key;
		(*curr)->data = data;
		(*curr)->left = NULL;
		(*curr)->right = NULL;

		return;
	}
	if(precedes(key, (*curr)->key) == 1) {
		insert_tree_node(&(*curr)->left, key, data, precedes);
	} else if (precedes(key, (*curr)->key) == 0) {
		insert_tree_node(&(*curr)->right, key, data, precedes);
	} else {
		(*curr)->data = data;
	}
}

// NB : Utiliser la fonction récursive insert_tree_node.
void tree_insert(struct tree_t * T, void * key, void * data, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	// TODO
	insert_tree_node(&(T->root), key, data, precedes);
	T->size++;
}

struct tree_node_t * tree_find_min(struct tree_node_t * curr) {
	assert(curr);
	// TODO
	while (curr->left != NULL) {
		curr = curr->left;
	}
	return curr;
}

struct tree_node_t * tree_find_max(struct tree_node_t * curr) {
	assert(curr);
	// TODO
	while (curr->right != NULL) {
		curr = curr->right;
	}
	return curr;
}

struct tree_node_t * tree_find_node(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	// TODO

	if (precedes(curr->key, key) == 0 && precedes(key, curr->key) == 0) {
		return curr;
	}

	if (precedes(key, curr->key) == 1) {
			return tree_find_node(curr->left, key, precedes);
	}
	return tree_find_node(curr->right, key, precedes);
}

struct tree_node_t * tree_find_predecessor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	// TODO

	if (precedes(curr->key, key) == 0 && precedes(key, curr->key) == 0) {
		// Chercher dans le fils gauche
		if (curr->left != NULL) {
			struct tree_node_t * temp = curr->left;
			while (temp->right != NULL) {
				temp = temp->right;
			}
			return temp;
		}
		return NULL;
	}

	if (precedes(key, curr->key) == 1) {
		// Le noeud actuel peux être le predecesseur
		return tree_find_predecessor(curr->left, key, precedes);
	}
	struct tree_node_t * potential_predecessor = tree_find_predecessor(curr->right, key, precedes);
	return potential_predecessor ? potential_predecessor : curr;
}

struct tree_node_t * tree_find_successor(struct tree_node_t * curr, const void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	// TODO
	if (precedes(curr->key, key) == 0 && precedes(key, curr->key) == 0) {
		// Chercher dans le fils droit
		if (curr->right != NULL) {
			struct tree_node_t *temp = curr->right;

			// Trouver le plus petit dans le fils droit
			while (temp->left != NULL) {
				temp = temp->left;
			}
			return temp;
		}
		return NULL;
	}

	if (precedes(key, curr->key) == 1) {
		// le noeud may be successor
		struct tree_node_t *potential_successor = tree_find_successor(curr->left, key, precedes);
		return potential_successor ? potential_successor : curr;
	}


	return tree_find_successor(curr->right, key, precedes);
}


/**
 * Supprimer le nœud de clé \p key du sous-arbre binaire de recherche raciné au
 * nœud \p curr . La donnée du nœud supprimé est restituée, tandis que la
 * mémoire du nœud avec clé \p key est libérée (mais pas la mémoire de la clé).
 * Les clés sont comparées en utilisant le pointeur de fonction \p precedes.
 * Le nœud curant \p curr est en entrée/sortie et doit être mis à jour.
 * NB : fonction récursive.
 * 
 * @param[in,out] curr
 * @param[in] key
 * @param[in] precedes
 * @return la donnée du nœud supprimé
 */
static void * remove_tree_node(struct tree_node_t ** curr, void * key, int (*precedes)(const void *, const void *)) {
	assert(curr);
	// TODO

	struct tree_node_t * node = *curr;
	if (node == NULL) {
		return NULL;
	}
	void * data = NULL;

	if (precedes(key, node->key) == 1) {

		data = remove_tree_node(&node->left, key, precedes);
	} else if (precedes(node->key, key) == 1) {
		data = remove_tree_node(&node->right, key, precedes);
	} else {
		// Noeud trouvé
		data = node->data;

		if (node->left == NULL && node->right == NULL) {
			// Cas 1 : Aucun enfant
			free(node);
			*curr = NULL;
		} else if (node->left == NULL) {
			// Cas 2 : Un seul enfant à droit
			struct tree_node_t * temp = node->right;
			free(node);
			*curr = temp;
		} else if (node->right == NULL) {
			// Cas 2 : Un seul enfant à gauche
			struct tree_node_t * temp = node->left;
			free(node);
			*curr = temp;
		} else {
			// Cas 3 : Deux enfants
			struct tree_node_t * successor = node->right;
			while (successor->left != NULL) {
				successor = successor->left; // Trouver le successeur
			}
			// Remplacer les données et clé par celles du successeur
			node->key = successor->key;
			node->data = successor->data;

			// Supprimer le successeur
			remove_tree_node(&node->right, successor->key, precedes);
		}
	}

	return data;
}

// NB : Utiliser la fonction récursive remove_tree_node.
void * tree_remove(struct tree_t * T, void * key, int (*precedes)(const void * a, const void * b)) {
	assert(T);
	// TODO
	return remove_tree_node(&T->root, key, precedes);
}