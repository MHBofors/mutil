#ifndef EVENT_H
#define EVENT_H

#include <pthread.h>

/*
 * struct event_t - basic event datatype.
 *
 * Does not contain any state except what is strictly necessary for blocking
 * a thread on a condition variable. 
 * 
 * 
 */
struct event_t {
	pthread_cond_t	condition;
	pthread_mutex_t lock;
};

#define EVENT_INITIALIZER {PTHREAD_COND_INITIALIZER, PTHREAD_MUTEX_INITIALIZER}

/*
 * event_await - blocks the thread while its predicate is false.
 * @event: the event object to block on.
 * @predicate: the predicate deciding whether the thread should sleep, or not.
 * @arg: pointer to user data, which will be passed to the predicate function.
 *
 * Repeatedly blocks thread while predicate remains false.
 */
int event_await(struct event_t *event,
				bool (*predicate)(struct event_t *,
								  void *),
				void *arg);

/*
 * event_post - wakes all threads blocking on an event object.
 * @event: the event object to post to.
 * @signal a function which may modify the event state, while its lock is
 * acquired.
 * @arg: pointer to user data, which will be passed to the predicate function.
 *
 * May mutate object state, then wakes all threads waiting on 'event', threads
 * will block again if their predicate remains false.
 */
int event_post(struct event_t *event,
			   bool (*signal)(struct event_t *,
							  void *),
			   void *arg);

/*
 * event_signal - wakes all threads blocking on an event object.
 * @event: the event object to post to.
 * @signal a function which may modify the event state, while its lock is
 * acquired.
 * @arg: pointer to user data, which will be passed to the predicate function.
 *
 * May mutate object state, then wakes at least one thread waiting on 'event',
 * threads will block again if their predicate remains false.
 */
int event_signal(struct event_t *event,
				 bool (*signal)(struct event_t *,
								void *),
				 void *arg);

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


/*
 * 
 */
enum gate_status_t:bool {
	GATE_OPEN = 0,
	GATE_CLOSED = 1
};

/*
 * struct airlock_t - event with additional synchronization logic, a thread
 * must be registered before blocking on an airlock. An airlock with no pending
 * or blocked threads may be safely reset, or deallocated.
 */
struct airlock_t {
	struct event_t event;
	struct list_t *passengers;
	bool status;
	size_t nblocked;
	size_t npending;
};



struct sequencer_t {
	struct event_t event;
	size_t ordinal;
};



#endif /* EVENT_H */
