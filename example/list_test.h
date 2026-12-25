#ifndef _PPMP_LIST_TEST
#define _PPMP_LIST_TEST 1

#include "test_print.h"

#include <ppmp/list.h>
#include <ppmp/list_op.h>

namespace list_test
{
inline void test_list()
{
	std::cout << "list_test::test_list() start" << std::endl;

	__print_test__(__at__(1)(x, y, z, w)); // y
	__print_test__(__list_front__(2)(x, y, z, w)); // x, y
	__print_test__(__list_rest__(2)(x, y, z, w, v)); // z, w
	__print_test__(__is_list__(x)); // 0
	__print_test__(__is_list__(x, y, z, w)); // 1

	__print_test__(__is_token_begin_with_matched_paren__(x(y)())); // 0
	__print_test__(__is_token_begin_with_matched_paren__((y)x())); // 1
	__print_test__(__is_token_begin_with_matched_paren__((x, y, z, w))); // 1
	__print_test__(__is_token_begin_with_matched_paren__((x), (y, z, w))); // 0

	__print_test__(__is_empty__(())); // 0
	__print_test__(__is_empty__(x, y)); // 0
	__print_test__(__is_empty__()); // 1

	__print_test__(__is_matched_paren__(x(y)())); // 0
	__print_test__(__is_matched_paren__((y)x())); // 0
	__print_test__(__is_matched_paren__((x, y, z, w))); // 1
	__print_test__(__is_matched_paren__((x), (y, z, w))); // 0

	std::cout << "list_test::test_list() complete" << std::endl;
}

/**
 * @brief 测试list_op.h的列表工具宏，同时能验证loop.h中的延迟展开循环宏正确性。
 */
inline void test_list_op()
{
	std::cout << "list_test::test_list_op() start" << std::endl;

	__print_test__(__repeat_token__(0, 3, *, x, y)); // x, y*x, y*x, y
	__print_test__(__repeat_token__(0, 3, __comma__(), x, y)); // x, y, x, y, x, y

	__print_test__(__cat_token__(0, _, x, y, z, w)); // x_y_z_w

	__print_test__(__inverse__(0, x, y, z, w)); // w, z, y, x
	__print_test__(__replace_at__(0, 1, u, x, y, z, w)); // x, u, z, w
	__print_test__(__list_contains__(0, z, x, y, z, w)); // 1
	__print_test__(__list_contains__(0, u, x, y, z, w)); // 0

	std::cout << "list_test::test_list_op() complete" << std::endl;
}
}

#endif //_PPMP_LIST_TEST
