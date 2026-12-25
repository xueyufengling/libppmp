#include "defs_gen.h"

#include <iostream>
#include <fstream>
#include <sstream>

/**
 * 生成defs/cat_noexp.h
 */
void ppmp::cat_noexp_gen(const std::string& incl_path, int n)
{
	if(n < 1)
	{
		std::cerr << "n must be >= 1" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/cat_noexp.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_CAT_NOEXP\n";
	file << "#define _PPMP_DEFS_CAT_NOEXP 1\n\n";
	file << "#define __cat_noexp_1__(...) __VA_ARGS__\n";
	for(int i = 2; i <= n; ++i)
	{
		file << "#define __cat_noexp_" << i << "__(";
		for(int j = 0; j < i - 1; ++j)
		{
			file << "_" << j;
			if(j < i - 2)
			{
				file << ", ";
			}
		}
		if(i >= 2)
		{
			file << ", ";
		}
		file << "...) ";
		for(int j = 0; j < i - 1; ++j)
		{
			file << "_" << j;
			if(j < i - 2)
			{
				file << "##";
			}
		}
		if(i > 1)
		{
			file << "##";
		}
		file << "__VA_ARGS__\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/cat_front_noexp.h
 * 生成__cat_front_noexp__N系列宏
 * N从1到n
 * 将前N个参数直接连接（不展开参数）
 */
void ppmp::cat_front_noexp_gen(const std::string& incl_path, int n)
{
	if(n < 1)
	{
		std::cerr << "n must be >= 1" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/cat_front_noexp.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_CAT_FRONT_NOEXP\n";
	file << "#define _PPMP_CAT_FRONT_NOEXP 1\n\n";
	for(int i = 1; i <= n; ++i)
	{
		file << "#define __cat_front_noexp_" << i << "__(";
		for(int j = 0; j < i; ++j)
		{
			file << "_" << j;
			if(j < i - 1)
			{
				file << ", ";
			}
		}
		if(i > 0)
		{
			file << ", ";
		}
		file << "...) ";
		for(int j = 0; j < i; ++j)
		{
			file << "_" << j;
			if(j < i - 1)
			{
				file << "##";
			}
		}
		file << "\n";
	}
	file << "\n#endif\n";
	file.close();
}

/**
 * 生成defs/full_scan.h
 */
void ppmp::scan_gen(const std::string& incl_path, int overload, int max_level)
{
	std::string path = incl_path + "ppmp/defs/scan.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_SCAN\n";
	file << "#define _PPMP_DEFS_SCAN 1\n\n";
	for(int i = 0; i < overload; ++i)
	{
		std::string macro_base = "__scan_" + std::to_string(i) + "_intl_";
		file << "#define " << macro_base << "0__(...) __VA_ARGS__\n";
		for(int level = 1; level <= max_level; ++level)
		{
			file << "#define " << macro_base << level << "__(...) " << macro_base << (level - 1) << "__(" << macro_base << (level - 1) << "__(__VA_ARGS__))\n";
		}
		file << '\n';
	}
	file << "#endif";
	file.close();
}

/**
 * 生成defs/inc.h
 * 正溢出结果变为最小值‌
 */
void ppmp::inc_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/inc.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_INC\n";
	file << "#define _PPMP_DEFS_INC 1\n\n";
	for(int i = n; i >= 1; --i)
	{
		if(i == 1)
		{
			file << "#define __inc_n" << i << "__() 0\n";
		}
		else
		{
			file << "#define __inc_n" << i << "__() n" << (i - 1) << "\n";
		}
	}
	for(int i = 0; i <= n; ++i)
	{
		if(i == n)
		{
			file << "#define __inc_" << i << "__() n" << n << "\n";
		}
		else
		{
			file << "#define __inc_" << i << "__() " << (i + 1) << "\n";
		}
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/dec.h
 * 负溢出结果变为最大值
 */
void ppmp::dec_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/dec.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_DEC\n";
	file << "#define _PPMP_DEFS_DEC 1\n\n";
	for(int i = n; i >= 1; --i)
	{
		if(i == n)
		{
			file << "#define __dec_n" << i << "__() " << n << "\n";
		}
		else
		{
			file << "#define __dec_n" << i << "__() n" << (i + 1) << "\n";
		}
	}
	file << "#define __dec_0__() n1\n";
	for(int i = 1; i <= n; ++i)
	{
		if(i == 1)
		{
			file << "#define __dec_" << i << "__() 0\n";
		}
		else
		{
			file << "#define __dec_" << i << "__() " << (i - 1) << "\n";
		}
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/at.h
 * 按索引取参数
 */
/**
 * 生成defs/at.h
 * 按索引取参数
 */
void ppmp::at_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/at.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_AT\n";
	file << "#define _PPMP_DEFS_AT 1\n\n";
	file << "#define __list_max_size__() " << n << "\n\n";
	for(int i = 0; i <= n; ++i)
	{
		file << "#define __at_" << i << "__(";
		for(int j = 0; j <= i; ++j)
		{
			file << "_" << j;
			if(j < i)
			{
				file << ", ";
			}
		}
		if(i >= 0)
		{
			file << ", ";
		}
		file << "...) _";
		file << i << "\n";
	}
	file << "\n#endif";
	file.close();
}

void ppmp::sizeof_token_begin_matched_paren_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/sizeof_token_begin_matched_paren.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_SIZEOF_TOKEN_BEGIN_MATCHED_PAREN\n";
	file << "#define _PPMP_DEFS_SIZEOF_TOKEN_BEGIN_MATCHED_PAREN 1\n\n";
	file << "#define __sizeof_token_begin_matched_paren_max__() " << n << "\n\n";

	for(int i = 0; i <= n; ++i)
	{
		file << "#define __sizeof_token_begin_matched_paren_intl_" << i << "__(discard, ...)\\\n";
		file << "\t__if_else_intl__(__is_token_begin_with_matched_paren__(__VA_ARGS__))\\\n";
		file << "\t(\\\n";
		file << "\t\t__sizeof_token_begin_matched_paren_intl_" << (i + 1) << "__(__comma__ __VA_ARGS__),\\\n";
		file << "\t\t" << (i + 1) << "\\\n";
		file << "\t)\n\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/list_front.h
 * 生成__list_front__N系列宏，取列表前N个元素
 */
void ppmp::list_front_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/list_front.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_LIST_FRONT\n";
	file << "#define _PPMP_DEFS_LIST_FRONT 1\n\n";
	file << "#define __list_front_0__(...)\n";
	for(int i = 1; i <= n; ++i)
	{
		file << "#define __list_front_" << i << "__(";
		for(int j = 0; j < i; ++j)
		{
			file << "_" << j;
			if(j < i - 1)
			{
				file << ", ";
			}
		}
		if(i > 0)
		{
			file << ", ";
		}
		file << "...) ";
		for(int j = 0; j < i; ++j)
		{
			file << "_" << j;
			if(j < i - 1)
			{
				file << ", ";
			}
		}
		file << "\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/list_rest.h
 * 生成__list_rest__N系列宏，取列表去掉前N个元素后的剩余部分
 */
void ppmp::list_rest_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/list_rest.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_LIST_REST\n";
	file << "#define _PPMP_DEFS_LIST_REST 1\n\n";
	for(int i = 0; i <= n; ++i)
	{
		file << "#define __list_rest_" << i << "__(";
		for(int j = 0; j < i; ++j)
		{
			file << "_" << j;
			if(j < i - 1)
			{
				file << ", ";
			}
		}
		if(i > 0)
		{
			file << ", ";
		}
		file << "...) __VA_ARGS__\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/placeholders.h
 * 生成占位符标记列表和数量列表
 */
void ppmp::placeholders_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/placeholders.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_PLACEHOLDERS\n";
	file << "#define _PPMP_DEFS_PLACEHOLDERS 1\n\n";
	file << "#define __is_list_placeholders__()\\\n";
	int total = n;  // n-1 个 1 + 1 个 0
	if(total == 0)
	{
		file << "\t0\n";
	}
	else
	{
		for(int i = 0; i < total; ++i)
		{
			if(i == 0)
			{
				file << "\t";
			}

			if(i == total - 1)
			{
				file << "0";
			}
			else
			{
				file << "1";
			}

			if(i < total - 1)
			{
				file << ", ";
				if((i + 1) % 16 == 0)
				{
					file << "\\\n\t";
				}
			}
			else
			{
				file << "\n";
			}
		}
	}
	file << "\n";
	file << "#define __sizeof_placeholders__()\\\n";
	for(int i = n; i >= 0; --i)
	{
		if(i == n)
		{
			file << "\t";
		}
		file << i;
		if(i > 0)
		{
			file << ", ";
			if((n - i + 1) % 16 == 0)
			{
				file << "\\\n\t";
			}
		}
		else
		{
			file << "\n";
		}
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/defer.h
 * 生成__defer__N系列宏，用于延迟展开
 */
void ppmp::defer_gen(const std::string& incl_path, int pass)
{
	if(pass < 0)
	{
		std::cerr << "pass must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/defer.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_DEFER\n";
	file << "#define _PPMP_DEFS_DEFER 1\n\n";
	file << "#define __defer_0__(...) __VA_ARGS__\n";
	file << "#define __defer_1__(...) __VA_ARGS__ __empty__()\n";
	for(int i = 2; i <= pass; ++i)
	{
		file << "#define __defer_" << i << "__(...) __defer_" << (i - 1) << "__(__VA_ARGS__ __empty__)()\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/num_equal.h
 * 数值的相等判定
 */
void ppmp::num_equal_gen(const std::string& incl_path, int n)
{
	if(n < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/num_equal.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_NUM_EQUAL\n";
	file << "#define _PPMP_DEFS_NUM_EQUAL 1\n\n";
	for(int i = -n; i <= n; ++i)
	{
		file << "#define __equal_def_";
		if(i < 0)
		{
			file << "n" << (-i);
		}
		else
		{
			file << i;
		}
		file << "__(x) x\n";
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/repeat.h
 * 生成__repeat__N系列宏
 * N从0到overload
 * 用于延迟展开的重复循环
 */
void ppmp::repeat_gen(const std::string& incl_path, int overload)
{
	if(overload < 0)
	{
		std::cerr << "overload must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/repeat.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_REPEAT\n";
	file << "#define _PPMP_DEFS_REPEAT 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		// 注：__repeat_<i>_intl__()也需要每个重载都定义，否则嵌套时会重入。
		file << "#define __repeat_" << i << "_intl__(i, count, expand_macro, ...)\\\n";
		file << "\t__if_intl__(__not_equal__(i, __dec(count)))\\\n";
		file << "\t(\\\n";
		file << "\t\texpand_macro(i, count, __VA_ARGS__)\\\n";
		file << "\t\t__pass_alias__(2, __alias_repeat_" << i << "_intl__)(__inc__(i), count, expand_macro, __VA_ARGS__)\\\n";
		file << "\t)\n";
		file << "#define __alias_repeat_" << i << "_intl__() __repeat_" << i << "_intl__\n";
		file << "#define __repeat_" << i << "__(count, expand_macro, ...) ";
		file << "__full_scan__(" << i << ")(__repeat_" << i << "_intl__(0, count, expand_macro, __VA_ARGS__))\n\n";
	}
	file << "#endif\n";
	file.close();
}

/**
 * 生成defs/for_each.h
 * 生成__for_each__N系列宏
 * N从0到overload
 */
void ppmp::for_each_gen(const std::string& incl_path, int overload)
{
	if(overload < 0)
	{
		std::cerr << "overload must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/for_each.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_FOR_EACH\n";
	file << "#define _PPMP_DEFS_FOR_EACH 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __for_each_" << i << "_intl__(i, end_idx, expand_macro, const_params, e, ...)\\\n";
		file << "\t__if_intl__(__not_equal__(i, end_idx))\\\n";
		file << "\t(\\\n";
		file << "\t\texpand_macro(i, 0, end_idx, const_params, e)\\\n";
		file << "\t\t__pass_alias__(2, __alias_for_each_" << i << "_intl__)(__inc__(i), end_idx, expand_macro, __forward_deferred__(2)(const_params), __VA_ARGS__)\\\n";
		file << "\t)\n";
		file << "#define __alias_for_each_" << i << "_intl__() __for_each_" << i << "_intl__\n";
		file << "#define __for_each_" << i << "__(expand_macro, const_params, ...)\\\n";
		file << "\t__if_apply_intl__(__not_equal__(__sizeof__(__VA_ARGS__), 0))\\\n";
		file << "\t(\\\n";
		file << "\t\t__clause__\\\n";
		file << "\t\t(\\\n";
		file << "\t\t\t__full_scan__(" << i << ")(__for_each_" << i << "_intl__(0, __sizeof__(__VA_ARGS__), expand_macro, __forward__(const_params), __VA_ARGS__))\\\n";
		file << "\t\t)\\\n";
		file << "\t)\n\n";
	}
	file << "#endif\n";
	file.close();
}

/**
 * 生成defs/for.h
 * 生成__for__N系列宏
 * N从0到n
 * 用于延迟展开的for循环
 */
void ppmp::for_gen(const std::string& incl_path, int overload)
{
	if(overload < 0)
	{
		std::cerr << "overload must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/for.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_FOR\n";
	file << "#define _PPMP_DEFS_FOR 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __for_" << i << "_intl__(i, begin_idx, end_idx, expand_macro, const_params, ...)\\\n";
		file << "\t__if_intl__(__not_equal__(i, end_idx))\\\n";
		file << "\t(\\\n";
		file << "\t\texpand_macro(i, begin_idx, end_idx, const_params, __VA_ARGS__)\\\n";
		file << "\t\t__pass_alias__(2, __alias_for_" << i << "_intl__)(__inc__(i), begin_idx, end_idx, expand_macro, __forward_deferred__(2)(const_params), __VA_ARGS__)\\\n";
		file << "\t)\n";
		file << "#define __alias_for_" << i << "_intl__() __for_" << i << "_intl__\n";
		file << "#define __for_" << i << "__(begin_idx, end_idx, expand_macro, const_params, ...) ";
		file << "__full_scan__(" << i << ")(__for_" << i << "_intl__(begin_idx, begin_idx, end_idx, expand_macro, __forward__(const_params), __VA_ARGS__))\n\n";
	}
	file << "#endif\n";
	file.close();
}

/**
 * 生成defs/while.h
 * 生成__while__N系列宏
 * N从0到overload
 * 用于延迟展开的while循环
 */
void ppmp::while_gen(const std::string& incl_path, int overload)
{
	if(overload < 0)
	{
		std::cerr << "overload must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/while.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_WHILE\n";
	file << "#define _PPMP_DEFS_WHILE 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __while_" << i << "_intl__(i, cond_macro, cond_params, expand_macro, ...)\\\n";
		file << "\t__if__(cond_macro(i, cond_params, __VA_ARGS__))\\\n";
		file << "\t(\\\n";
		file << "\t\texpand_macro(i, cond_params, __VA_ARGS__)\\\n";
		file << "\t\t__pass_alias__(2, __alias_while_" << i << "_intl__)(__inc__(i), cond_macro, __forward_deferred__(2)(cond_params), expand_macro, __VA_ARGS__)\\\n";
		file << "\t)\n";
		file << "#define __alias_while_" << i << "_intl__() __while_" << i << "_intl__\n";
		file << "#define __while_" << i << "__(cond_macro, cond_params, expand_macro, ...) ";
		file << "__full_scan__(" << i << ")(__while_" << i << "_intl__(0, cond_macro, __forward__(cond_params), expand_macro, __VA_ARGS__))\n\n";
	}
	file << "#endif\n";
	file.close();
}

/**
 * 生成defs/for_recursive.h
 * 生成__for_recursive_n_intl__level系列宏
 * i从0到overload，level从0到recursive_depth
 */
void ppmp::for_recursive_gen(const std::string& incl_path, int overload, int recursive_depth)
{
	if(overload < 0 || recursive_depth < 0)
	{
		std::cerr << "n and max_level must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/for_recursive.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_FOR_RECURSIVE\n";
	file << "#define _PPMP_DEFS_FOR_RECURSIVE 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __for_recursive_" << i << "_intl__(begin_idx, end_idx, expand_macro, const_params, ...) ";
		file << "__for_recursive_" << i << "_step_0__(begin_idx, begin_idx, end_idx, expand_macro, __forward__(const_params), 1, __VA_ARGS__)\n";
		for(int level = 0; level <= recursive_depth; ++level)
		{
			if(level < recursive_depth)
			{
				file << "#define __for_recursive_" << i << "_step_" << level << "__(i, begin_idx, end_idx, expand_macro, const_params, ...) ";
				file << "__for_recursive_" << i << "_step_" << level << "_intl__(i, begin_idx, end_idx, expand_macro, __forward__(const_params), __VA_ARGS__)\n";
				file << "#define __for_recursive_" << i << "_step_" << level << "_intl__(i, begin_idx, end_idx, expand_macro, const_params, continue_iter, ...)\\\n";
				file << "\t__if_else_intl__(__and__(continue_iter, __not_equal__(i, end_idx)))\\\n";
				file << "\t(\\\n";
				//将expand_macro()的值展开后再传入下一次迭代，防止它作为一个整体被赋值给continue_iter
				file << "\t\t__for_recursive_" << i << "_step_" << (level + 1) << "__(__inc__(i), begin_idx, end_idx, expand_macro, __forward__(const_params), expand_macro(i, begin_idx, end_idx, const_params, __VA_ARGS__)),\\\n";
				file << "\t\t__VA_ARGS__\\\n";
				file << "\t)\n";
			}
			else
			{
				file << "#define __for_recursive_" << i << "_step_" << recursive_depth << "__(i, begin_idx, end_idx, expand_macro, const_params, ...) ";
				file << "__for_recursive_" << i << "_step_" << recursive_depth << "_intl__(i, begin_idx, end_idx, expand_macro, __forward__(const_params), __VA_ARGS__)\n";
				file << "#define __for_recursive_" << i << "_step_" << recursive_depth << "_intl__(i, begin_idx, end_idx, expand_macro, const_params, continue_iter, ...)\\\n";
				file << "\t__if_else_intl__(__and__(continue_iter, __not_equal__(i, end_idx)))\\\n";
				file << "\t(\\\n";
				file << "\t\tFOR_RECURSIVE_" << i << "_OUT_OF_RANGE,\\\n";
				file << "\t\t__VA_ARGS__\\\n";
				file << "\t)\n";
			}
		}
		if(i < overload)
		{
			file << "\n";
		}
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/while_recursive.h
 * 生成__while_recursive_n_intl__level系列宏
 * i从0到overload，level从0到recursive_depth
 */
void ppmp::while_recursive_gen(const std::string& incl_path, int overload, int recursive_depth)
{
	if(overload < 0 || recursive_depth < 0)
	{
		std::cerr << "n and max_level must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/while_recursive.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}
	file << "#ifndef _PPMP_DEFS_WHILE_RECURSIVE\n";
	file << "#define _PPMP_DEFS_WHILE_RECURSIVE 1\n\n";
	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __while_recursive_" << i << "_intl__(cond_macro, expand_macro, const_params, ...) ";
		file << "__while_recursive_" << i << "_step_0__(cond_macro, expand_macro, __forward__(const_params), 1, __VA_ARGS__)\n";
		for(int level = 0; level <= recursive_depth; ++level)
		{
			if(level < recursive_depth)
			{
				file << "#define __while_recursive_" << i << "_step_" << level << "__(cond_macro, expand_macro, const_params, ...) ";
				file << "__while_recursive_" << i << "_step_" << level << "_intl__(cond_macro, expand_macro, __forward__(const_params), __VA_ARGS__)\n";
				file << "#define __while_recursive_" << i << "_step_" << level << "_intl__(cond_macro, expand_macro, const_params, continue_iter, ...)\\\n";
				file << "\t__if_else_intl__(__and__(continue_iter, cond_macro(" << level << ", const_params, __VA_ARGS__)))\\\n";
				file << "\t(\\\n";
				file << "\t\t__while_recursive_" << i << "_step_" << (level + 1) << "__(cond_macro, expand_macro, __forward__(const_params), expand_macro(" << level << ", const_params, __VA_ARGS__)),\\\n";
				file << "\t\t__VA_ARGS__\\\n";
				file << "\t)\n";
			}
			else
			{
				file << "#define __while_recursive_" << i << "_step_" << recursive_depth << "__(cond_macro, expand_macro, const_params, ...) ";
				file << "__while_recursive_" << i << "_step_" << recursive_depth << "_intl__(cond_macro, expand_macro, __forward__(const_params), __VA_ARGS__)\n";
				file << "#define __while_recursive_" << i << "_step_" << recursive_depth << "_intl__(cond_macro, expand_macro, const_params, continue_iter, ...)\\\n";
				file << "\t__if_else_intl__(__and__(continue_iter, cond_macro(" << recursive_depth << ", const_params, __VA_ARGS__)))\\\n";
				file << "\t(\\\n";
				file << "\t\tWHILE_RECURSIVE_" << i << "_OUT_OF_RANGE,\\\n";
				file << "\t\t__VA_ARGS__\\\n";
				file << "\t)\n";
			}
		}
		if(i < overload)
		{
			file << "\n";
		}
	}
	file << "\n#endif";
	file.close();
}

/**
 * 生成defs/call_exp.h
 * 生成__call_exp__N系列宏
 * N从0到n
 * 用于调用宏并展开参数
 */
void ppmp::call_exp_gen(const std::string& incl_path, int overload)
{
	if(overload < 0)
	{
		std::cerr << "n must be >= 0" << std::endl;
		return;
	}
	std::string path = incl_path + "ppmp/defs/call_exp.h";
	std::ofstream file(path);
	if(!file.is_open())
	{
		std::cerr << "failed to open file: " << path << std::endl;
		return;
	}

	file << "#ifndef _PPMP_DEFS_CALL_EXP\n";
	file << "#define _PPMP_DEFS_CALL_EXP 1\n\n";

	for(int i = 0; i <= overload; ++i)
	{
		file << "#define __call_exp_" << i << "__(macro_name, ...) macro_name(__VA_ARGS__)\n";
	}

	file << "\n#endif\n";
	file.close();
}

