#ifndef _PPMP_DEFS_INCL_WHILE_STOREPPWHILEI
#define _PPMP_DEFS_INCL_WHILE_STOREPPWHILEI 1

#include <ppmp/intl/cat.h>

#define __pp_while_i_digit_max_num__(...) 19
#define __pp_while_i_digit_max_idx__(...) 18
#define __pp_while_i_max_num__(...) 16
#define __pp_while_i_max_idx__(...) 15

#define __store_pp_while_i_digit__(st, n) <__cat_5__(ppmp/defs/incl/while/pp_while_i, _, st, _, n).h>
#define __pp_while_i_digit__(st, n) __cat_5__(__pp_while_i_, st, _, n, __)()
#define __store_pp_while_i__(st) <__cat_3__(ppmp/defs/incl/while/pp_while_i, _, st).h>
#define __pp_while_i__(st) __cat_3__(__pp_while_i_, st, __)()

#define __pp_expr_while_i_support_auto_undef__() 1
#define __pp_expr_while_i_check_auto_undef__() 0

#endif