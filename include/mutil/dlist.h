#ifndef DLIST_H
#define DLIST_H

#include <mutil/list.h>
#include <mutil/define.h>

#define DLINK_NEXT(ptr) container_of_or_null((ptr)->next, struct dlink_t, forward)
#define DLINK_PREV(ptr) container_of_or_null((ptr)->prev, struct dlink_t, backward)

#define DLIST_HEAD(list) container_of_or_null((list)->head, struct dlink_t, forward)
#define DLIST_TAIL(list) container_of_or_null((list)->tail, struct dlink_t, backward)

#define DLIST_NEXT(ptr, type, member) container_of_or_null(DLINK_NEXT(&(ptr)->member), type, member)
#define DLIST_NEXT(ptr, type, member) container_of_or_null(DLINK_NEXT(&(ptr)->member), type, member)

#define DLIST_EMPTY(list) ((list)->head == NULL)

#define DLINK_INITIALIZER {NULL, NULL}
#define DLIST_INITIALIZER {NULL, NULL}

struct dlink_t {
	union {
		struct link_t forward;
		struct link_t *next;
	};
	union {
		struct link_t backward;
		struct link_t *prev;
	};
};

struct dlist_t {
	union {
		struct link_t forward;
		struct link_t *head;
	};
	union {
		struct link_t backward;
		struct link_t *tail;
	};
};

/*
 * dlist_insert - insert a link between two other ones.
 * @prev: first link.
 * @next: lask link.
 * @new: middle link.
 */
void dlist_insert(struct dlink_t *prev, struct dlink_t *next, struct dlink_t *new);
void dlist_insert_after(struct dlink_t *cursor, struct dlink_t *new);
void dlist_insert_before(struct dlink_t *cursor, struct dlink_t *new);

void dlist_unlink(struct dlink_t *victim);
void dlist_remove(struct dlist_t *list, struct dlink_t *victim);

void dlist_push_head(struct dlist_t *list, struct dlink_t *new);
void dlist_push_tail(struct dlist_t *list, struct dlink_t *new);

struct dlink_t *dlist_pop_head(struct dlist_t *list);
struct dlink_t *dlist_pop_tail(struct dlist_t *list);

size_t dlist_length(struct dlist_t *list);

#endif 
