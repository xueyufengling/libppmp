#ifndef _PPMP_GCCDEF_TEST
#define _PPMP_GCCDEF_TEST 1

/**
 * 注意：任何除了本头文件以外的其它头文件必须在本头文件之前#include，防止GCC下强制开启MSVC兼容后，宏定义污染其它头文件，引发大量语法错误。
 */
#include "test_print.h"

// 强制开启MSVC兼容模式
#define __cc_force_msvc_compat__() 1

#include <ppmp/gccdef.h>

namespace gccdef_test
{
inline void test_attribute()
{
	std::cout << "gccdef_test::test_attribute() start" << std::endl;
	// __declspec(xxx)在GCC编译时会自动展开为__declspec((xxx))
	__print_test__(
			__attribute__((section(".test"), noreturn, always_inline, dllexport, stdcall)) extern void* test_msvc_func_1(int param1, float param2);
			);
	__print_test__(
			__attribute__((invalid, naked, dllexport)) extern void* test_msvc_func_2();
			);
	__print_test__(
			__attribute__((cdecl, invalid, always_inline)) void test_msvc_func_3(int * __restrict__ p);
			);
	std::cout << "gccdef_test::test_attribute() complete" << std::endl;
}

inline void test_has_builtin()
{
	std::cout << "gccdef_test::test_has_builtin() start" << std::endl;
	__print_test__(__has_builtin(__builtin_assume)); // 1
	__print_test__(__has_builtin(__is_class)); // 1
	__print_test__(__has_builtin(invalid)); // 0
	std::cout << "gccdef_test::test_has_builtin() complete" << std::endl;
}
}

#endif//_PPMP_GCCDEF_TEST
