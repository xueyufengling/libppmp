#ifndef _PPMP_BRAINFUCK_TEST
#define _PPMP_BRAINFUCK_TEST 1

#include "test_print.h"

#include <brainfuck/arith.h>

namespace brainfuck_test
{
inline void test_arith()
{
	std::cout << "brainfuck_test::test_arith() start" << std::endl;
	// 加法
	__print_test__(__add_result__(1, 2));// 1 + 2 = 3
	__print_test__(__add_result__(1, n2)); // 1 + (-2) = -1
	// 减法
	__print_test__(__sub_result__(3, 2));// 3 - 2 = 1
	__print_test__(__sub_result__(1, 3)); // 1 - 3 = -2

	std::cout << "brainfuck_test::test_arith() complete" << std::endl;
}
}

#endif//_PPMP_BRAINFUCK_TEST
