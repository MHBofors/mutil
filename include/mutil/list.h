#ifndef LIST_H
#define LIST_H

#ifndef container_of
#ifdef __GNUC__
#define member_type(type, member) __typeof__(((type *)0)->member)
#else
#define member_type(type, member) const void
#endif

#define container_of(ptr, type, member)                    \
	((type *)((char *)(member_type(type, member) *){ptr} - \
			  offsetof(type, member)))
#endif /* container_of */

#define list_entry(ptr, type, member) container_of(ptr, type, member)

struct list_node_t {
	struct list_node_t *prev;
	struct list_node_t *next;
};

struct list_t {
	union {
		struct list_node_t sentinel;
		struct {
			struct list_node_t *tail;
			struct list_node_t *head;
		};
	};
};

#define LIST_SENTINEL(identifier) (struct list_t){.head = &identifier.sentinel, .tail = &identifier.sentinel}
#define LIST_INIT(identifier) identifier = LIST_SENTINEL(identifier)

bool list_is_empty(struct list_t *list);
bool list_is_sentinel(struct list_t *list, struct list_node_t *node);

/*
 * Insert new after prev, and before next.
 * Assumes that next and prev are consecutive members of a list. 
 * */
void list_insert(struct list_node_t *prev, struct list_node_t *next, struct list_node_t *new);

/*
 * Insert new before node.
 * */
void list_insert_before(struct list_node_t *node, struct list_node_t *new);

/*
 * Insert new after node.
 * */
void list_insert_after(struct list_node_t *node, struct list_node_t *new);

/*
 * Remove a node from its list.
 * */
void list_remove(struct list_node_t *node);

/*
 * Insert new at the head of list.
 * */
void list_push_head(struct list_t *list, struct list_node_t *new);

/*
 * Insert new at the tail of list.
 * */
void list_push_tail(struct list_t *list, struct list_node_t *new);

/*
 * Remove the head of list.
 * */
void list_pop_head(struct list_t *list);

/*
 * Remove the tail of list.
 * */
void list_pop_tail(struct list_t *list);

/*
 * Insert new at the beginning of the list.
 * */

struct list_node_t *list_head(struct list_t *list);
struct list_node_t *list_tail(struct list_t *list);

/*
 * Returns NULL when the end of the list is reached.
 * */
struct list_node_t *list_next(struct list_t *list, struct list_node_t *node);

/*
 * Returns NULL when the end of the list is reached.
 * */
struct list_node_t *list_prev(struct list_t *list, struct list_node_t *node);

#endif /* LIST_H */
