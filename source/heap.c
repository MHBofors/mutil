#include <mutil/heap.h>

#define HEAP_INIT_SIZE 32

static inline void memswap(void	 *a,
						   void	 *b,
						   size_t size) {
	char tmp, *A = a, *B = b;

	while (size-- > 0) {
		tmp	 = *A;
		*A++ = *B;
		*B++ = tmp;
	}
}

void sift_down(void	 *base,
			   size_t offset,
			   size_t nmemb,
			   size_t size,
			   int (*compare)(const void *,
							  const void *)) {
	size_t i = offset;
	while (i < nmemb) {
		size_t i_min = i, left = HEAP_CHILD_LEFT(i),
			   right = HEAP_CHILD_RIGHT(i);
		if (left < nmemb && compare((char *)base + left * size,
									(char *)base + i_min * size) == -1) {
			i_min = left;
		}

		if (right < nmemb && compare((char *)base + right * size,
									 (char *)base + i_min * size) == -1) {
			i_min = right;
		}

		if (i_min != i) {
			memswap((char *)base + i_min * size,
					(char *)base + i * size,
					sizeof(size_t));
			i = i_min;
			continue;
		} else {
			break;
		}
	}
}
/*
 * sift_up - write
 */
void sift_up(void  *base,
			 size_t offset,
			 size_t size,
			 int (*compare)(const void *,
							const void *)) {
	while (0 < offset) {
		size_t parent = HEAP_PARENT(offset);

		if (compare((char *)base + offset * size,
					(char *)base + parent * size) == -1) {
			memswap((char *)base + offset * size,
					(char *)base + parent * size,
					size);
			offset = parent;
		} else {
			break;
		}
	}
}

void heap_push(void	 *dst,
			   void	 *src,
			   size_t nmemb,
			   size_t size,
			   int (*compare)(const void *,
							  const void *)) {
	memcpy((char *)dst + nmemb * size, src, size);
	sift_up(dst, nmemb, size, compare);
}

void heap_pop(void	*dst,
			  void	*src,
			  size_t nmemb,
			  size_t size,
			  int (*compare)(const void *,
							 const void *)) {
	if (0 < nmemb) {
		if (dst != NULL) {
			memcpy(dst, src, size);
		}

		memmove(src, (char *)src + (nmemb - 1) * size, size);
		sift_down(src, 0, nmemb, size, compare);
	}
}

void heap_update(void  *dst,
				 void  *src,
				 size_t offset,
				 size_t nmemb,
				 size_t size,
				 int (*compare)(const void *,
								const void *)) {
	if (compare(src, (char *)dst + offset * size) == -1) {
		/* Decrease key */
		memmove((char *)dst + offset * size, src, size);
		sift_up(dst, offset, size, compare);
	} else {
		/* Increase key */
		memmove((char *)dst + offset * size, src, size);
		sift_down(dst, offset, nmemb, size, compare);
	}
}

void heap_delete(void  *base,
				 size_t offset,
				 size_t nmemb,
				 size_t size,
				 int (*compare)(const void *,
								const void *)) {

	if (compare((char *)base + (nmemb - 1) * size,
				(char *)base + offset * size) == -1) {
		memmove((char *)base + offset * size,
				(char *)base + (nmemb - 1) * size,
				size);
		sift_up(base, offset, size, compare);
	} else {
		memmove((char *)base + offset * size,
				(char *)base + (nmemb - 1) * size,
				size);
		sift_down(base, offset, nmemb - 1, size, compare);
	}
}
