#ifndef DEFINE_H
#define DEFINE_H

#include <stddef.h>

static inline void *ptr_offset(const void *ptr, ptrdiff_t offset) {
	return (void *)((char *)ptr + offset);
}

static inline void *ptr_offset_or_null(const void *ptr, ptrdiff_t offset) {
	return ptr ? ptr_offset(ptr, offset) : NULL;
};

#define decl_to_expr(decl) ((void)sizeof(struct {char dummy; decl;}))
#define static_typecheck(expr, type, message) (decl_to_expr(static_assert(_Generic((expr), type: 1, default: 0), message)))
#define UNEVAL(expr) (1 ? : expr)

#define container_of_typecheck(ptr, type, member)                         \
			UNEVAL(static_typecheck(ptr, type,									  \
			"pointer '" #ptr "' does not match type of member '" #member  \
			"', of containing type '" #type "'"))

#define container_of_offset(ptr, type, member) (type *)(ptr_offset(ptr, -(ptrdiff_t)offsetof(type, member)))

#define container_of(ptr, type, member)                  \
	(container_of_typecheck(ptr, type, member),          \
	 container_of_offset(ptr, type, member))

#define container_of_or_null(ptr, type, member)          \
	(container_of_typecheck(ptr, type, member),          \
	 (type *)ptr_offset_or_null((ptr), -(ptrdiff_t)offsetof(type, member)))

#endif
