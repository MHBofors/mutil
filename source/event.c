#include <mutil/define.h>
#include <mutil/event.h>

int event_await(struct event_t *event,
				bool (*predicate)(struct event_t *event,
								  void			 *arg),
				void *arg) {
	int result = 0;

	if ((result = pthread_mutex_lock(&event->lock)))
		return result;

	while (!predicate(event, arg)) {
		if ((result = pthread_cond_wait(&event->condition, &event->lock)))
			return result;
	}

	return pthread_mutex_unlock(&event->lock);
}

int event_post(struct event_t *event,
			   bool (*signal)(struct event_t *event,
							  void			 *arg),
			   void *arg) {
	int result = 0;

	if ((result = pthread_mutex_lock(&event->lock)))
		return result;

	signal(event, arg);
	pthread_cond_broadcast(&event->condition);

	return pthread_mutex_unlock(&event->lock);
}

int event_signal(struct event_t *event,
				 bool (*signal)(struct event_t *event,
								void		   *arg),
				 void *arg) {
	int result = 0;

	if ((result = pthread_mutex_lock(&event->lock)))
		return result;

	signal(event, arg);
	pthread_cond_signal(&event->condition);

	return pthread_mutex_unlock(&event->lock);
}

