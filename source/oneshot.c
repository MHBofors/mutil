#include <mutil/oneshot.h>
#include <mutil/define.h>

static bool oneshot_flag_is_set(struct event_t *event,
								void		   *arg) {
	return container_of(event, struct oneshot_t, event)->flag;
}

static bool oneshot_set_flag(struct event_t *event,
							 void			*arg) {
	return container_of(event, struct oneshot_t, event)->flag = true;
}

int oneshot_await(struct oneshot_t *oneshot) {
	return event_await(&oneshot->event, (oneshot_flag_is_set), NULL);
}

int oneshot_post(struct oneshot_t *oneshot) {
	return event_post(&oneshot->event, oneshot_set_flag, NULL);
}

/* unused */
static int oneshot_signal(struct oneshot_t *oneshot) {
	return event_signal(&oneshot->event, oneshot_set_flag, NULL);
}
