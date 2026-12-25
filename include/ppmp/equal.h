#ifndef _PPMP_EQUAL
#define _PPMP_EQUAL 1

#include "defs/num_equal.h"

#include "intl/cat.h"
#include "intl/bool.h"
#include "intl/if.h"

#include "defined.h"

#define __equal_defname__(token) __cat_3__(__equal_def_, token, __)

/**
 * @brief 判断是否定义了#define __equal_def__token(x) x 宏
 */
#define __equal_defined__(token) __identity_defined__(__equal_defname__(token))

/**
 * @brief 判断两个符号是否不相同。需要对两个符号m、n分别定义
 * 		  #define __equal_def__m(x) x
 * 		  #define __equal_def__n(x) x
 * 		  如果不定义，则比较结果始终是1
 * @detail 在__equal_defined__(token1/token2)均定义的情况下，
 * 		   如果两者相等，即__equal_def__token(__equal_def__token)(())由于宏被涂蓝标记后不会继续展开，最终留下__equal_def__token(())，如果不相同则最终留下括号()
 */
#define __not_equal__(token1, token2)\
		__if_else_intl__(__and_intl__(__equal_defined__(token1), __equal_defined__(token2)))\
		(\
			__is_token_begin_with_matched_paren__(__equal_defname__(token1)(__equal_defname__(token2))(())),\
			1\
		)

/**
 * @brief 判断两个token是否相同。如果if_else两个分支都存在，应当优先使用__not_equal__()，比起__equal__()可以少一次展开。
 */
#define __equal__(token1, token2) __not_intl__(__not_equal__(token1, token2))

#define __equal_def___(x) x
#define __equal_def_NULL__(x) x
#define __equal_def_null__(x) x
//C++保留字
#define __equal_def_asm__(x) x
#define __equal_def_do__(x) x
#define __equal_def_if__(x) x
#define __equal_def_return__(x) x
#define __equal_def_typedef__(x) x
#define __equal_def_auto__(x) x
#define __equal_def_double__(x) x
#define __equal_def_inline__(x) x
#define __equal_def_short__(x) x
#define __equal_def_typeid__(x) x
#define __equal_def_bool__(x) x
#define __equal_def_dynamic_cast__(x) x
#define __equal_def_int__(x) x
#define __equal_def_signed__(x) x
#define __equal_def_typename__(x) x
#define __equal_def_break__(x) x
#define __equal_def_else__(x) x
#define __equal_def_long__(x) x
#define __equal_def_sizeof__(x) x
#define __equal_def_union__(x) x
#define __equal_def_case__(x) x
#define __equal_def_enum__(x) x
#define __equal_def_mutable__(x) x
#define __equal_def_static__(x) x
#define __equal_def_unsigned__(x) x
#define __equal_def_catch__(x) x
#define __equal_def_explicit__(x) x
#define __equal_def_namespace__(x) x
#define __equal_def_static_cast__(x) x
#define __equal_def_using__(x) x
#define __equal_def_char__(x) x
#define __equal_def_export__(x) x
#define __equal_def_new__(x) x
#define __equal_def_struct__(x) x
#define __equal_def_virtual__(x) x
#define __equal_def_class__(x) x
#define __equal_def_extern__(x) x
#define __equal_def_operator__(x) x
#define __equal_def_switch__(x) x
#define __equal_def_void__(x) x
#define __equal_def_const__(x) x
#define __equal_def_false__(x) x
#define __equal_def_private__(x) x
#define __equal_def_template__(x) x
#define __equal_def_volatile__(x) x
#define __equal_def_const_cast__(x) x
#define __equal_def_float__(x) x
#define __equal_def_protected__(x) x
#define __equal_def_this__(x) x
#define __equal_def_wchar_t__(x) x
#define __equal_def_continue__(x) x
#define __equal_def_for__(x) x
#define __equal_def_public__(x) x
#define __equal_def_throw__(x) x
#define __equal_def_while__(x) x
#define __equal_def_default__(x) x
#define __equal_def_friend__(x) x
#define __equal_def_register__(x) x
#define __equal_def_true__(x) x
#define __equal_def_delete__(x) x
#define __equal_def_goto__(x) x
#define __equal_def_reinterpret_cast__(x) x
#define __equal_def_try__(x) x
#define __equal_def_alignas__(x) x
#define __equal_def_alignof__(x) x
#define __equal_def_char16_t__(x) x
#define __equal_def_char32_t__(x) x
#define __equal_def_constexpr__(x) x
#define __equal_def_decltype__(x) x
#define __equal_def_noexcept__(x) x
#define __equal_def_nullptr__(x) x
#define __equal_def_static_assert__(x) x
#define __equal_def_thread_local__(x) x
#define __equal_def___asm__(x) x
#define __equal_def___volatile__(x) x
//预处理器指令
#define __equal_def_define__(x) x
#define __equal_def_include__(x) x
#define __equal_def_line__(x) x
#define __equal_def_undef__(x) x
#define __equal_def_error__(x) x
#define __equal_def_pragma__(x) x
#define __equal_def_defined__(x) x
#define __equal_def_ifdef__(x) x
#define __equal_def_ifndef__(x) x
#define __equal_def_elif__(x) x
#define __equal_def_endif__(x) x
//GCC编译器拓展
#define __equal_def___attribute__(x) x
#define __equal_def___thread__(x) x
#define __equal_def___restrict__(x) x
#define __equal_def___restrict(x) x
//MSVC编译器拓展
#define __equal_def___declspec__(x) x
#define __equal_def___forceinline__(x) x
#define __equal_def___assume__(x) x
#define __equal_def___asm__(x) x
//MSVC调用约定
#define __equal_def___stdcall__(x) x
#define __equal_def___cdecl__(x) x
#define __equal_def___fastcall__(x) x
#define __equal_def___vectorcall__(x) x

#endif//_PPMP_EQUAL
