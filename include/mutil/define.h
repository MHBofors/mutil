#ifndef DEFINE_H
#define DEFINE_H

#include <stddef.h>
#include <mutil/memutil.h>

#define is_type(expr, type) _Generic((expr), type : 1, default: 0)
#define declexpr(decl) ((void)sizeof(struct {char dummy; decl;}))
#define static_typecheck(expr, type, message) (declexpr(static_assert(is_type(expr, type), message)))
#define UNEVAL(expr) (1 ? : (expr))

#define check_ptr(expr, type)

#define container_of_typecheck(ptr, type, member)                         \
			UNEVAL(static_typecheck((ptr), typeof(((type*)NULL)->member)*,									  \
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
