#include <stdlib.h>
#include <mutil/list.h>

static inline void list_link(struct list_node_t *a, struct list_node_t *b) {
	a->next = b;
	b->prev = a;
}

static inline void list_cut(struct list_t *list, struct list_node_t *a, struct list_node_t *b) {
	struct list_node_t *new_head = a;
	struct list_node_t *new_tail = b;

	list_link(a->prev, b->next);
	list_link(&list->sentinel, a);
	list_link(b, &list->sentinel);
}

bool list_is_empty(struct list_t *list) {
	return list_is_sentinel(list, list->head);
}

bool list_is_sentinel(struct list_t *list, struct list_node_t *node) {
	return node == &list->sentinel;
}

void list_insert(struct list_node_t *prev, struct list_node_t *next, struct list_node_t *new) {
	list_link(prev, new);
	list_link(new, next);
}

void list_insert_before(struct list_node_t *node, struct list_node_t *new) {
	list_insert(node->prev, node, new);
}

void list_insert_after(struct list_node_t *node, struct list_node_t *new) {
	list_insert(node, node->next, new);
}



void list_push_head(struct list_t *list, struct list_node_t *new) {
	list_insert(&list->sentinel, list->head, new);
}

void list_push_tail(struct list_t *list, struct list_node_t *new) {
	list_insert(list->tail, &list->sentinel, new);
}

void list_remove(struct list_node_t *node) {
	list_link(node->next, node->prev);
}

struct list_node_t *list_head(struct list_t *list) {
	return list_is_empty(list) ? NULL : list->head;
}

struct list_node_t *list_tail(struct list_t *list) {
	return list_is_empty(list) ? NULL : list->tail;
}

struct list_node_t *list_next(struct list_t *list, struct list_node_t *node) {
	return list_is_sentinel(list, node->next) ? NULL : node->next;
}

struct list_node_t *list_prev(struct list_t *list, struct list_node_t *node) {
	return list_is_sentinel(list, node->prev) ? NULL : node->prev;
}
