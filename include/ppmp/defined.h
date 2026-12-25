#ifndef _PPMP_DEFINED
#define _PPMP_DEFINED 1

#include "list.h"

/**
 * @brief 判断是否定义了#define macro(x) x 宏，未定义则留下macro(())，没有被小括号包围故__is_token_begin_with_matched_paren__()宏将其判定为0；如果已经定义，则只留下括号()，判定为1
 */
#define __identity_defined__(macro) __is_token_begin_with_matched_paren__(macro(()))

#endif //_PPMP_DEFINED
