#ifndef _PPMP_LIST_OP
#define _PPMP_LIST_OP 1

#include "intl/cat.h"
#include "intl/if.h"

#include "list_op_step.h"
#include "deferred_op.h"
#include "loop.h"
#include "equal.h"
#include "arith.h"
#include "token.h"
#include "scan.h"

/**
 * 使用延迟展开的实现，循环中嵌套使用时注意expand_id必须不同，否则导致__full_scan__(expand_id)递归重入，同名宏无法展开。
 */

/**
 * @brief 重复token列表，不同重复之间以分隔符delim隔开。
 */
#define __repeat_token_intl__(i, delim, ...)\
	__if_intl__(__not_equal__(i, 0))\
	(\
		__VA_ARGS__\
		__if_intl__(__not_equal__(i, 1))\
		(\
			delim\
		)\
		__pass_alias__(2, __alias_repeat_token_intl__)(__dec__(i), __pack_list_deferred__(2)(delim), __VA_ARGS__)\
	)
#define __alias_repeat_token_intl__() __repeat_token_intl__
#define __repeat_token__(expand_id, count, delim, ...) __full_scan__(expand_id)(__repeat_token_intl__(count, __pack_list__(delim), __VA_ARGS__))

/**
 * @brief 拼接任意长度的token，变长参数列表的元素以delim隔开。delim不能是特殊符号，必须保证拼接结果是合法的可拼接token
 *		例如__cat_token__(_, a, b, c)将会得到a_b_c
 *		原理：使用了宏递归展开，由于外层有__if__()和__if_else__()两个宏包围，因此需要3 pass才能完整展开递归的目标宏
 */
#define __cat_token_intl__(params_num, delim, result, list_param, ...)\
	__if_intl__(__not_equal__(params_num, 0))\
	(\
		__if_else_intl__(__not_equal__(params_num, 1))\
		(\
			__pass_alias__(3, __alias_cat_token_intl__)(__dec__(params_num), delim, __cat__(3, result, list_param, delim), __VA_ARGS__),\
			__cat_2__(result, list_param)\
		)\
	)
#define __alias_cat_token_intl__() __cat_token_intl__
#define __cat_token__(expand_id, delim, ...) __full_scan__(expand_id)(__cat_token_intl__(__sizeof__(__VA_ARGS__), delim, , __VA_ARGS__))

// 反转
#define __inverse_intl__(params_num, ...)\
	__if_intl__(__not_equal__(params_num, 0))\
	(\
		__at__(__dec__(params_num))(__VA_ARGS__)\
		__if_intl__(__not_equal__(params_num, 1))\
		(\
			__comma__()\
		)\
		__pass_alias__(2, __alias_inverse_intl__)(__dec__(params_num), __VA_ARGS__)\
	)
#define __alias_inverse_intl__() __inverse_intl__
#define __inverse__(expand_id, ...) __full_scan__(expand_id)(__inverse_intl__(__sizeof__(__VA_ARGS__), __VA_ARGS__))

// 替换
#define __replace_at_op_intl__(i, begin_idx, end_idx, target_idx, replace_value, e)\
	__if_else_intl__(__not_equal__(i, target_idx))\
	(\
		__append_to_list_step__(i, end_idx, e),\
		__append_to_list_step__(i, end_idx, replace_value)\
	)
#define __replace_at__(expand_id, idx, value, ...) __for_each__(expand_id)(__replace_at_op_intl__, __pack_list__(idx, value), __VA_ARGS__)

/**
 * @brief 判断list指定元素的个数，cmp_value必须定义了
 * 		  #define __equal_def__<cmp_value>(x) x
 * 		  辅助宏，否则比较相等始终返回0.
 * 		  若不相等则展开为空，相等则展开为1，最后统计1的个数即可得到相等元素的个数
 */
#define __list_numof_op_intl__(i, begin_idx, end_idx, cmp_value, e)\
	__if_intl__(__equal__(cmp_value, e))\
	(\
		__append_to_list_step__(i, end_idx, 1)\
	)
#define __list_numof__(expand_id, cmp_value, ...)\
	__sizeof__(__for_each__(expand_id)(__list_numof_op_intl__, cmp_value, __VA_ARGS__))

// 判断list是否有某个元素
#define __list_contains__(expand_id, cmp_value, ...)\
	__is_not_empty__(__for_each__(expand_id)(__list_numof_op_intl__, cmp_value, __VA_ARGS__))

#define __list_not_contains__(expand_id, cmp_value, ...)\
	__not_intl__(__list_contains__(expand_id, cmp_value, __VA_ARGS__))

// 过滤并保留满足条件的元素形成列表
/**
 * __filter_op_intl__()宏的变长参数列表为const_params, e
 * __va_opt_comma__(const_params)是为了使得无const_params时取消它的占位，否则传入cond_macro()宏的参数列表就变成, e而非e。
 */
#define __filter_op_intl__(i, begin_idx, end_idx, cond_macro, const_params_size, ...)\
	__if_intl__(cond_macro(i, begin_idx, end_idx, __VA_ARGS__))\
	(\
		__append_comma__(__list_rest__(const_params_size)(__VA_ARGS__))\
	)
#define __filter__(expand_id, cond_macro, const_params, ...) __strip_trailing_1_comma__(__for_each__(expand_id)(__filter_op_intl__, __pack_list__(cond_macro, __sizeof__(const_params) __va_opt_comma__(const_params) const_params), __VA_ARGS__))

#define __list_rm_empty_cond__(i, begin_idx, end_idx, ...) __not_intl__(__is_empty__(__VA_ARGS__))
#define __list_rm_empty__(expand_id, ...)\
	__filter__(expand_id, __list_rm_empty_cond__, , __VA_ARGS__)

/**
 * @brief 移除列表中与rm_list中元素相等的值
 */
#define __list_rm_eq_cond__(i, begin_idx, end_idx, expand_id2, packed_rm_list, e)\
	__list_not_contains__(expand_id2, e, __unpack__(packed_rm_list))
#define __list_rm_eq__(expand_id1, expand_id2, rm_list, ...)\
	__filter__(expand_id1, __list_rm_eq_cond__, __pack_list__(expand_id2, __pack__(rm_list)), __VA_ARGS__)

// 替换,为指定的分隔符
#define __replace_delim_op_intl__(i, begin_idx, end_idx, delim, ...)\
	__at__(i)(__VA_ARGS__)\
	__if_intl__(__not_equal__(i, __dec__(end_idx)))\
	(\
		delim\
	)
/**
 * @brief 将变长参数列表的每个参数末尾的分隔符','替换为delim，不同参数之间以空格隔开。
 *		例如__replace_delim__(, a, b, c)将得到a b c，而__replace_delim__(_, a, b, c)将得到a _ b _ c
 */
#define __replace_delim__(expand_id, delim, ...) __for__(expand_id)(0, __sizeof__(__VA_ARGS__), __replace_delim_op_intl__, delim, __VA_ARGS__)

// 指定索引自增
#define __inc_at__(expand_id, idx, ...) __replace_at__(expand_id, idx, __inc__(__at__(idx)(__VA_ARGS__)), __VA_ARGS__)

// 指定索引自减
#define __dec_at__(expand_id, idx, ...) __replace_at__(expand_id, idx, __dec__(__at__(idx)(__VA_ARGS__)), __VA_ARGS__)

// 自增n次
#define __incn_intl__(i, n, x)\
	__if_else_intl__(__not_equal__(i, n))\
	(\
		__pass_alias__(2, __incn_intl__)(__inc__(i), n, __inc__(x)),\
		x\
	)
#define __incn__(expand_id, n, x) __full_scan__(expand_id)(__incn_intl__(0, n, x))

// 自减n次
#define __decn_intl__(i, n, x)\
	__if_else_intl__(__not_equal__(i, n))\
	(\
		__pass_alias__(2, __decn_intl__)(__inc__(i), n, __dec__(x)),\
		x\
	)
#define __decn__(expand_id, n, x) __full_scan__(expand_id)(__decn_intl__(0, n, x))

/**
 * @brief 为每个元素添加前缀
 */
#define __prepend_prefix_op__(i, begin_idx, end_idx, prefix, e) __cat_2__(prefix, e),

#define __prepend_prefix__(expand_id, prefix, ...)\
	__strip_trailing_1_comma__(__for_each__(expand_id)(__prepend_prefix_op__, prefix, __VA_ARGS__))

/**
 * @brief 为每个元素添加后缀
 */
#define __apppend_suffix_op__(i, begin_idx, end_idx, suffix, e) __cat_2__(e, suffix),

#define __apppend_suffix__(expand_id, suffix, ...)\
	__strip_trailing_1_comma__(__for_each__(expand_id)(__apppend_suffix_op__, suffix, __VA_ARGS__))

/**
 * @brief 添加词缀，即前缀和后缀
 */
#define __apppend_affix_op__(i, begin_idx, end_idx, prefix, suffix, e) __cat__(3, prefix, e, suffix),

#define __apppend_affix__(expand_id, prefix, suffix, ...)\
	__strip_trailing_1_comma__(__for_each__(expand_id)(__apppend_affix_op__, __pack_list__(prefix, suffix), __VA_ARGS__))

/**
 * @brief switch-case结构，
 * @case_name_macro ... case展开宏的名称宏，即展开结果为case_name_macro(token)，是宏名。
 * @param ... case列表
 */
#define __switch_case_op__(i, begin_idx, end_idx, case_name_macro, token, e)\
	__if_else_intl__(__not_equal__(token, e))\
	(\
		__empty__,\
		case_name_macro(token)\
	)

#define __switch_case__(expand_id, case_name_macro, token, ...)\
	__for_each__(expand_id)(__switch_case_op__, __pack_list__(case_name_macro, token), __VA_ARGS__)

/**
 * @brief 遍历name_token_list中的每个name_token，并将exp_name_macro(name_token)作为宏名，以...为参数展开宏
 */
#define __exp_macros_op__(i, begin_idx, end_idx, exp_name_macro, exp_params, name_token)\
	exp_name_macro(name_token)exp_params

#define __exp_macros__(expand_id, exp_name_macro, name_token_list, ...)\
	__for_each__(expand_id)(__exp_macros_op__, __pack_list__(exp_name_macro, (__VA_ARGS__)), name_token_list)

#endif // _PPMP_LIST_OP
