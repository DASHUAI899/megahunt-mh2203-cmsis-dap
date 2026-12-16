#ifndef __CMSIS_COMPILER_H
#define __CMSIS_COMPILER_H

/* Compatibility layer for the CMSIS version bundled with this SDK. */
#ifndef __STATIC_INLINE
#define __STATIC_INLINE static __inline
#endif
#ifndef __STATIC_FORCEINLINE
#define __STATIC_FORCEINLINE static __forceinline
#endif
#ifndef __WEAK
#define __WEAK __weak
#endif
#ifndef __PACKED
#define __PACKED __packed
#endif

#endif
