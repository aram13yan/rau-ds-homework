#pragma once
#include <cassert>

void test() {
	std::vector<int> nums = { 1, 3, 5, 6 };
	std::vector<int> missing = { 2, 4 };
	assert(findMissingNumbers(nums, 6) == missing);

	std::set<int> s = { 1, 5, 10, 15, 20 };
	assert(findClosest(s, 3) == 1);
	assert(rangeCount(s, 5, 15) == 3);

	std::vector<int> a = { 1, 2, 3, 4 };
	std::vector<int> b = { 3, 4, 5, 6 };
	std::vector<int> result = { 1, 2, 5, 6 };
	assert(symmetricDifference(a, b) == result);
}
