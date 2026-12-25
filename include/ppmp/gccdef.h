#ifndef _PPMP_GCCDEF
#define _PPMP_GCCDEF 1

#include "cc.h"
#include "cat.h"
#include "list_op_step.h"
#include "loop.h"
#include "token.h"
#include "list.h"
#include "defined.h"

// 统一使用GCC拓展语法，注意变量、函数名不能与本文件定义的宏名重合
// 编译时的编译器必须与cc.h宏获取到的完全一致，否则非预期的宏替换会引发语法错误。

#if defined(__cc_gcc_compat__)

#define __gccdef_active__(...) 1

#elif defined(__cc_msvc_compat__)

#define __gccdef_active__(...) 1

#if !defined(__msvc_attribute_expand_id__)
#define __msvc_attribute_expand_id__() 0
#endif

// 一些属性在MSVC是关键字，但在GCC是同名宏（为了兼容性），且展开为__attribute__((xxx))。为了在GCC模拟MSVC需要取消这些宏定义。
#undef __asm
#undef __restrict
#undef __declspec
#undef __forceinline
#undef __stdcall
#undef __cdecl
#undef __fastcall
#undef __vectorcall
#undef __thiscall

/**
 * MSVC没有__PRETTY_FUNCTION__宏，而是使用__FUNCSIG__，包含完整函数签名（参数类型等）的字符串。
 * 两者存在细微差别，__FUNCSIG__会包含调用约定，而__PRETTY_FUNCTION__通常不包含
 */
#define __PRETTY_FUNCTION__ __FUNCSIG__

#define __asm__  __asm
#define __restrict__ __restrict
#define __thread __declspec(thread)

// 不能写在__declspec()中的属性，需要写成独立关键字
#define __msvc_attribute_keyword_always_inline(...) (__forceinline)
#define __msvc_attribute_keyword_stdcall(...) (__stdcall)
#define __msvc_attribute_keyword_cdecl(...) (__cdecl)
#define __msvc_attribute_keyword_fastcall(...) (__fastcall)
#define __msvc_attribute_keyword_vectorcall(...) (__vectorcall)
#define __msvc_attribute_keyword_thiscall(...) (__thiscall)

// 对于未定义__msvc_attribute_keyword_xxx()的属性xxx，将直接忽略而不会报错。

#define __msvc_attribute_keyword_op__(i, begin_idx, end_idx, const_params, attr)\
	__unpack_matched_paren_macro__(__cat_2__(__msvc_attribute_keyword_, attr))

#define __msvc_attribute_keyword__(...)\
	__for_each__(__msvc_attribute_expand_id__())(__msvc_attribute_keyword_op__, , __VA_ARGS__)

// 可以写在__declspec()中的属性
#define __msvc_attribute_declspec_dllexport(...) (dllexport)
#define __msvc_attribute_declspec_dllimport(...) (dllimport)
#define __msvc_attribute_declspec_deprecated(...) (deprecated)
#define __msvc_attribute_declspec_aligned(n) (align(n))
// 注意：code_seg()是__declspec()属性,只用于代码段。而数据段使用#pragma section+__declspec(allocate)两段式模型分配。
// 因此，在此处的section仅能用于代码段分配，禁止用于数据段分配。
#define __msvc_attribute_declspec_section(sec) (code_seg(sec))
#define __msvc_attribute_declspec_naked(...) (naked)
#define __msvc_attribute_declspec_noinline(...) (noinline)
#define __msvc_attribute_declspec_noreturn(...) (noreturn)

/**
 * attr可能的取值为xxx或xxx(...)，例如dllexport或section(".text")
 * 直接拼接的结果则是__msvc_attribute_declspec_dllexport和__msvc_attribute_declspec_section(".text")
 * 显然前者缺少()无法继续展开，__in_matched_paren__()判定为0：
 * __token_in_matched_paren__(__msvc_attribute_declspec_dllexport)展开为空，
 * __token_in_matched_paren__(__msvc_attribute_declspec_dllexport())展开为dllexport；
 * 后者可以继续展开为(code_seg("text"))，__in_matched_paren__()判定为1：
 * __token_in_matched_paren__(__msvc_attribute_declspec_section(".text"))展开为code_seg(".text")，
 * __token_in_matched_paren__(__msvc_attribute_declspec_section(".text")())展开为__token_in_matched_paren__(code_seg(".text")())进一步展开为空。
 */
#define __msvc_attribute_declspec_op__(i, begin_idx, end_idx, const_params, attr)\
	__back_va_opt_comma__\
	(\
		__unpack_matched_paren_macro__(__cat_2__(__msvc_attribute_declspec_, attr))\
	)

// __declspec()属性为空则直接展开为空，略去空属性列表__declspec()
#define __msvc_attribute_declspec_intl__(...)\
	__if_intl__(__is_not_empty__(__VA_ARGS__))\
	(\
		__declspec(__VA_ARGS__)\
	)

/**
 * 变长参数列表为GCC属性列表，如naked, always_inline, section(".text"), dllexport
 * 对每个属性传入宏__msvc_attribute_declspec_op__()进行展开。
 */
#define __msvc_attribute_declspec__(...)\
	__msvc_attribute_declspec_intl__(__strip_trailing_1_comma__(__for_each__(__msvc_attribute_expand_id__())(__msvc_attribute_declspec_op__, , __VA_ARGS__)))

#define __msvc_attribute_intl__(...)\
	__msvc_attribute_keyword__(__VA_ARGS__) __msvc_attribute_declspec__(__VA_ARGS__)

/**
 * @brief GCC编译器拓展属性。
 * 		  若在MSVC中也是写在__declspec()中的属性，则全部统一写在__declspec()内；对于MSVC中的独立关键字，则依次拆分写在前面。
 */
#define __attribute__(attrs)\
	__msvc_attribute_intl__(__unpack__(attrs))

// built-in函数

/**
 * @brief 手动条件保证，承诺程序执行到此处时条件表达式一定为true，并且编译器将基于“本声明的条件表达式不为false，不需要为false情形生成正确逻辑的机器码”的假设对后续代码进行true情形的激进优化。实际不生成机器码，仅仅是编译期标记（生成IR）。
 * 		  有多种优化策略基于此保证，其中部分优化必须保证编译器能看到条件表达式的完整定义（同一编译单元或开启Link Time Optimization），从而可得到表达式推导出的（寄存器等）状态（并且已知表达式值为true）以及上下文状态，进行整体优化。
 * 		  若实际执行时条件为false，执行流一旦越过了此标记，那后续的执行流完全是UB（舍弃了false情形的逻辑正确性，全力优化true情形）。
 */
#define __builtin_assume(...) __assume(__VA_ARGS__)

/**
 * @brief 承诺当前函数内运行到此声明处时，之后的代码流永远不会到达（即死代码，相当于函数在此声明之前就已经终结），从而允许编译器对死分支外的代码静态地激进优化。
 * 		  实际上正是__builtin_assume(0)，不论条件是否为真，编译器都将激进优化，而实际上0==true永远为false，执行流一旦越过此标记则是UB。
 * @detail 例如以下示例
 * void func(int* p)
 * {
 *     // p可能是NULL，也可能不是
 *     if (p == NULL)
 *     {
 *         handle_error();
 *        __builtin_unreachable(); //如果真的p==NULL，那么此行标记之后的程序进入UB，因此handle_error()函数不应该返回到本函数内。
 *     }
 *     // 因为__builtin_unreachable()的承诺，编译器认为如果程序能运行到这里，说明p一定不是NULL，从而可以激进优化代码。
 *     *p = 10;
 * }
 */
#define __builtin_unreachable() __builtin_assume(0)

/**
 * @brief 获取从当前栈帧算起的第i栈帧返回地址，i必须是立即数（数字字面量）。
 * 		  由于MSVC不支持跨栈帧回溯，参数必须是0.
 */
#define __builtin_return_address(i)\
	__if_intl__(__not_equal__(i, 0))\
	(\
		static_assert(false, "unwind return address builtin-function at " __str__(i) " is not supported in msvc"),\
		_ReturnAddress()\
	)

/**
 * @brief 获取从当前栈帧算起的第i栈帧函数头地址，i必须是立即数（数字字面量）。
 * 		  由于MSVC不支持跨栈帧回溯，参数必须是0.
 */
#define __builtin_frame_address(i)\
	__if_intl__(__not_equal__(i, 0))\
	(\
		static_assert(false, "unwind frame address builtin-function at " __str__(i) " is not supported in msvc"),\
		_AddressOfReturnAddress()\
	)

/**
 * @brief 表达式的值很可能是指定的值，expect必须是立即数（数字字面量）。
 * 		  由于MSVC不支持跨栈帧回溯，故直接返回表达式本身.变长参数列表最后一个元素就是期望立即值，前面的元素都是表达式
 */
#define __builtin_expect(...)\
	(__list_rm_last__(__VA_ARGS__))

/**
 * @brief 判断类型是否可以转换，参数为__is_convertible(_From, _To)
 */
#define __is_convertible(...) __is_convertible_to(__VA_ARGS__)

/**
 * @brief 判断类型是否具有final修饰符，参数为__is_sealed(_Tp)
 */
#define __is_final(...) __is_sealed(__VA_ARGS__)

/**
 * @brief 判断是否存在指定名称的内建函数，它在GCC中可以在#ifdef中求值。
 */
// __has_builtin为GCC内建宏，取消定义、重定义均会警告且无法消除。
#define __has_builtin(builtin_func) __is_token_begin_with_matched_paren__(__cat_3__(__has_builtin_, builtin_func, __)())
// 与GCC不同名的内建函数
#define __has_builtin___builtin_assume__(...) ()
#define __has_builtin___builtin_unreachable__(...) ()
#define __has_builtin___builtin_return_address__(...) ()
#define __has_builtin___builtin_frame_address__(...) ()
#define __has_builtin___builtin_expect__(...) ()
#define __has_builtin___is_convertible__(...) ()
#define __has_builtin___is_final__(...) ()
// 与GCC同名的内建函数
#define __has_builtin___is_class__(...) ()
#define __has_builtin___is_enum__(...) ()
#define __has_builtin___is_union__(...) ()
#define __has_builtin___is_polymorphic__(...) ()
#define __has_builtin___is_abstract__(...) ()
#define __has_builtin___is_pod__(...) ()
#define __has_builtin___is_empty__(...) ()
#define __has_builtin___is_assignable__(...) ()
#define __has_builtin___is_base_of__(...) ()

#else

#define __gccdef_active__(...) 0

#endif

#endif//_PPMP_GCCDEF
