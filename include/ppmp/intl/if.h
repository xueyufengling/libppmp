#ifndef _PPMP_INTL_IF
#define _PPMP_INTL_IF 1

#include "cat.h"

/**
 * @brief 先展开求值再保留符合条件的分支
 */
#define __if_else_intl_1__(true_result, ...) true_result
#define __if_else_intl_0__(true_result, ...) __VA_ARGS__
#define __if_else_intl__(cond) __cat_3__(__if_else_intl_, cond, __)
#define __if_intl_1__(...) __VA_ARGS__
#define __if_intl_0__(...)
#define __if_intl__(cond) __cat_3__(__if_intl_, cond, __)

#endif//_PPMP_INTL_IF
