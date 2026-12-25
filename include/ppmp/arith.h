#ifndef _PPMP_ARITH
#define _PPMP_ARITH 1

#include "defs/inc.h"
#include "defs/dec.h"

#include "intl/cat.h"

/**
 * @brief 自增运算，n表示负数
 */
#define __inc__(x) __cat_3__(__inc_, x, __)()

/**
 * @brief 自减运算，n表示负数
 */
#define __dec__(x) __cat_3__(__dec_, x, __)()

#endif//_PPMP_ARITH
