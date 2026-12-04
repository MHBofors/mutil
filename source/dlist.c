#include <mutil/dlist.h>
#include <mutil/list.h>

void dlist_link(struct dlink_t *a, struct dlink_t *b) {
	a->next = &b->forward;
	b->prev = &a->backward;
}

void dlist_unlink(struct dlink_t *victim) {
	dlist_link(DLINK_PREV(victim), DLINK_NEXT(victim));
	*victim = (struct dlink_t)DLINK_INITIALIZER;
}

void dlist_insert(struct dlink_t *prev, struct dlink_t *next, struct dlink_t *new) {
	dlist_link(prev, new);
	dlist_link(new, next);
}

void dlist_insert_after(struct dlink_t *cursor, struct dlink_t *new) {
	dlist_insert(cursor, DLINK_NEXT(cursor), new);
}

void dlist_insert_before(struct dlink_t *cursor, struct dlink_t *new) {
	dlist_insert(DLINK_PREV(cursor), cursor, new);
}

void dlist_remove(struct dlist_t *list, struct dlink_t *victim) {
	bool is_head = (DLIST_HEAD(list) == victim);
	bool is_tail = (DLIST_TAIL(list) == victim);
	
	switch (is_head | ((+is_tail) << 1)) {
	case 0b00:
		dlist_unlink(victim);
		break;
	case 0b01:
		list->head = victim->next;
		break;
	case 0b10:
		list->tail = victim->prev;
		break;
	case 0b11:
		list->head = victim->next;
		list->tail = victim->prev;
		break;
	}
}

void dlist_push_head(struct dlist_t *list, struct dlink_t *new) {
	*new = (struct dlink_t)DLINK_INITIALIZER;

	if (DLIST_EMPTY(list)) {
		list->tail = &new->backward;
	}
	
	dlist_link(new, DLIST_HEAD(list));
	list->head = &new->forward;
}

void dlist_push_tail(struct dlist_t *list, struct dlink_t *new) {
	*new = (struct dlink_t)DLINK_INITIALIZER;

	if (DLIST_EMPTY(list)) {
		list->head = &new->forward;
	}
	
	dlist_link(new, DLIST_HEAD(list));
	list->head = &new->forward;
}

struct dlink_t *dlist_pop_head(struct dlist_t *list) {
	struct dlink_t *victim = NULL;

	if (!DLIST_EMPTY(list)) {
		victim = DLIST_HEAD(list);

		if (DLIST_HEAD(list) == DLIST_TAIL(list)) {
			*list = (struct dlist_t)DLIST_INITIALIZER;
		} else {
			list->head = victim->next;
			DLIST_HEAD(list)->prev = NULL;
		}

		*victim = (struct dlink_t)DLINK_INITIALIZER;
	}

	return victim;
}

struct dlink_t *dlist_pop_tail(struct dlist_t *list) {
	struct dlink_t *victim = NULL;

	if (list->head) {
		victim = DLIST_HEAD(list);

		if (DLIST_HEAD(list) == DLIST_TAIL(list)) {
			*list = (struct dlist_t)DLIST_INITIALIZER;
		} else {
			list->head = victim->next;
			DLIST_HEAD(list)->prev = NULL;
		}

		*victim = (struct dlink_t)DLINK_INITIALIZER;
	}

	return victim;
}

size_t dlist_length(struct dlist_t *list) {
	return list_length((struct list_t *)&list->head);
}
