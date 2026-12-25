#ifndef _PPMP_TEST_PRINTT
#define _PPMP_TEST_PRINTT 1

#include <iostream>

#include <ppmp/str.h>

#define __print_test__(...) std::cout << #__VA_ARGS__ << " -> " __str__(__VA_ARGS__) << std::endl

#endif //_PPMP_TEST_PRINTT
