#ifndef _PPMP_BRAINFUCK_TEST
#define _PPMP_BRAINFUCK_TEST 1

#include <brainfuck/arith.h>

#include <iostream>

namespace brainfuck_test
{
inline void test_arith()
{
	std::cout << "brainfuck_test::test_arith() start" << std::endl;
	// 加法
	std::cout << "__add_result__(1, 2): " << __str__(__add_result__(1, 2)) << std::endl; // 1 + 2 = 3
	std::cout << "__add_result__(1, n2): " << __str__(__add_result__(1, n2)) << std::endl; // 1 + (-2) = -1
	// 减法
	std::cout << "__sub_result__(3, 2): " << __str__(__sub_result__(3,2)) << std::endl; // 3 - 2 = 1
	std::cout << "__sub_result__(1, 3): " << __str__(__sub_result__(1,3)) << std::endl; // 1 - 3 = -2
	std::cout << "brainfuck_test::test_arith() complete" << std::endl;
}
}

#endif//_PPMP_BRAINFUCK_TEST
