#ifndef _PPMP_INTL_BOOL
#define _PPMP_INTL_BOOL 1

#include "cat.h"

/**
 * @brief 逻辑非
 */
#define __not_intl__(expr) __cat_3__(__not_intl_, expr, __)()
#define __not_intl_1__() 0
#define __not_intl_0__() 1

/**
 * @brief 逻辑与
 */
#define __and_intl__(expr1, expr2) __cat_4__(__and_intl_, expr1, expr2, __)()
#define __and_intl_00__() 0
#define __and_intl_01__() 0
#define __and_intl_10__() 0
#define __and_intl_11__() 1

/**
 * @brief 逻辑或
 */
#define __or_intl__(expr1, expr2) __cat_4__(__or_intl_, expr1, expr2, __)()
#define __or_intl_00__() 0
#define __or_intl_01__() 1
#define __or_intl_10__() 1
#define __or_intl_11__() 1

/**
 * @brief 同或
 */
#define __xnor_intl__(expr1, expr2) __cat_4__(__xnor_intl_, expr1, expr2, __)()
#define __xnor_intl_00__() 1
#define __xnor_intl_01__() 0
#define __xnor_intl_10__() 0
#define __xnor_intl_11__() 1

/**
 * @brief 异或
 */
#define __xor_intl__(expr1, expr2) __cat_4__(__xor_intl_, expr1, expr2, __)()
#define __xor_intl_00__() 0
#define __xor_intl_01__() 1
#define __xor_intl_10__() 1
#define __xor_intl_11__() 0

#endif//_PPMP_INTL_BOOL
