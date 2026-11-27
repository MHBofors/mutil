#include <mutil/list.h>

void list_insert(struct link_t *prev, struct link_t *next, struct link_t *new) {
	prev->next = new;
	new->next = next;
}

void list_insert_at(struct link_t *cursor, struct link_t *new) {
	list_insert(cursor, cursor->next, new);
}

void list_remove(struct link_t *prev, struct link_t *victim) {
	prev->next = victim->next;
	victim->next = NULL;
}

struct link_t *list_remove_at(struct link_t *cursor) {
	struct link_t *victim = cursor->next;
	cursor->next = victim->next;
	victim->next = NULL;
	return victim;
}

void list_push(struct list_t *list, struct link_t *new) {
	list_insert_at(&list->node, new);
}

void list_add(struct list_t *list, struct link_t *new, int (*compare)(void *, void *)) {
	struct link_t *cursor = NULL;

	for (cursor = list->head; cursor->next != NULL && compare(new, cursor->next); cursor = cursor->next);
	list_insert_at(cursor, new);
}

struct link_t *list_pop(struct list_t *list) {
	return list->head ? list_remove_at(&list->node) : NULL;
}

size_t list_length(struct list_t *list) {
	size_t nnodes = 0;

	for (struct link_t *cursor = list->head; cursor != NULL; cursor = cursor->next) nnodes++;
	return nnodes;
}
