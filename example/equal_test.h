#ifndef _PPMP_EQUAL_TEST
#define _PPMP_EQUAL_TEST 1

#include "test_print.h"

#include <ppmp/equal.h>
#include <ppmp/str.h>

namespace equal_test
{
inline void test_equal()
{
	std::cout << "equal_test::test_equal() start" << std::endl;
	__print_test__(__equal_defined__(1)); // 1
	__print_test__(__equal_defined__(2)); // 1
	__print_test__(__equal_defined__(x)); // 0

	__print_test__(__equal__(1, 1)); // 1
	__print_test__(__equal__(x, x)); // 0
	__print_test__(__equal__(1, x)); // 0
	__print_test__(__equal__(1, 2)); // 0

	std::cout << "equal_test::test_equal() complete" << std::endl;
}
}

#endif //_PPMP_EQUAL_TEST
