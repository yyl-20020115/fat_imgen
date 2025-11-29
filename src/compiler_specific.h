/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#ifndef COMPILER_SPECIFIC_H
#define COMPILER_SPECIFIC_H

#if !defined(__GNUC__) && !defined(_MSC_VER)
# error "Unsupported compiler"
#endif /* !defined(__GNUC__) && !defined(_MSC_VER) */

#ifdef __GNUC__
# ifndef GCC_VERSION
#  define GCC_VERSION (__GNUC__ * 1000 + __GNUC_MINOR__)
# endif /* !defined(GCC_VERSION) */

# define MACRO_BEGIN do {
# define MACRO_END } while(0)

# define ATTRIBUTE_UNUSED __attribute__((__unused__))

# if GCC_VERSION >= 3003
#  define ATTRIBUTE_NONNULL(i) __attribute__((__nonnull__(i)))
# else /* GCC_VERSION < 3003 */
#  define ATTRIBUTE_NONNULL(i)
# endif /* GCC_VERSION < 3003 */

# if GCC_VERSION >= 4004
#  define ATTRIBUTE_SENTINEL(i) __attribute__((__sentinel__(i)))
# else /* GCC_VERSION < 4004 */
#  define ATTRIBUTE_SENTINEL(i)
# endif /* GCC_VERSION < 4004 */

# define ATTRIBUTE_PACKED __attribute__((__packed__))

# define ATTRIBUTE_FORMAT(i,j,k) __attribute__((__format__(i,j,k))) ATTRIBUTE_NONNULL(j)
# define ATTRIBUTE_FORMAT_PRINTF __printf__
# define ATTRIBUTE_FORMAT_SCANF __scanf__
#endif /* defined(__GNUC__) */

#ifdef _MSC_VER
# define MACRO_BEGIN do {
# define MACRO_END \
    __pragma(warning(push)) \
    __pragma(warning(disable:4127)) \
    } while(0) \
    __pragma(warning(pop))

# define ATTRIBUTE_NONNULL(m) /* XXX */

# define ATTRIBUTE_SENTINEL(i) /* XXX */

# define ATTRIBUTE_PACKED /* XXX */

# define ATTRIBUTE_FORMAT(a,b,c) /* XXX */
# define ATTRIBUTE_FORMAT_PRINTF /* XXX */
# define ATTRIBUTE_FORMAT_SCANF /* XXX */

# if _MSC_VER < 1300
#   define __func__ "??"
# else /* _MSC_VER >= 1300 */
#   define __func__ __FUNCTION__
# endif /* _MSC_VER >= 1300 */
#endif /* defined(_MSC_VER) */

#endif /* !defined(COMPILER_SPECIFIC_H) */
