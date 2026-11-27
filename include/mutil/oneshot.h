#ifndef ONESHOT_H
#define ONESHOT_H

#include <mutil/event.h>
/*
 * struct oneshot_t - a oneshot is a type of event intended to be fired once.
 * Triggering a oneshot with 'oneshot_post' wakes all blocked threads and will
 * cause all future calls to 'oneshot_await' to return without blocking the
 * thread on the condition variable.
 *
 * A oneshot MAY be reset to an unfired state by reinitializing it. However, 
 * resetting a oneshot while there are still threads which have not returned
 * from 'oneshot_await' will lead to a race condition.
 */
struct oneshot_t {
	struct event_t event;
	bool		   flag;
};

/*
 * ONESHOT_INITIALIZER - used to initialize an unfired oneshot.
 */
#define ONESHOT_INITIALIZER {EVENT_INITIALIZER, false}

/*
 * oneshot_await - blocks the thread until the oneshot is posted.
 * @oneshot: the oneshot event to block on.
 *
 * Calling oneshot_await on a oneshot event which has already been posted will
 * not cause the thread to block on the event (though it may still block if the
 * lock protecting the the event is held by another thread).
 */
int oneshot_await(struct oneshot_t *oneshot);

/*
 * oneshot_post - sets the oneshot flag to 'true', and wakes all threads waiting
 * on it.
 * @oneshot: the oneshot event to post to.
 */
int oneshot_post(struct oneshot_t *oneshot);

#endif
