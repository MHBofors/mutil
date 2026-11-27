#ifndef LIST_H
#define LIST_H

#include <mutil/define.h>

#define LIST_NEXT(ptr, type, member) container_of((ptr)->member.next, type, member)

#define LIST_INITIALIZER {NULL}
#define LINK_INITIALIZER {NULL}

struct link_t {
	struct link_t *next;
};

struct list_t {
	union {
		struct link_t node;
		struct link_t *head;
	};
};

/*
 * list_insert - insert a link between two other ones.
 * @prev: first link.
 * @next: lask link.
 * @new: middle link.
 */
void list_insert(struct link_t *prev, struct link_t *next, struct link_t *new);
void list_insert_at(struct link_t *cursor, struct link_t *new);

void list_remove(struct link_t *cursor, struct link_t *victim);
struct link_t *list_remove_at(struct link_t *cursor);

void list_push(struct list_t *list, struct link_t *new);
struct link_t *list_pop(struct list_t *list);

size_t list_length(struct list_t *list);

#endif
