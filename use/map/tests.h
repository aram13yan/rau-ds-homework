#pragma once
#include <cassert>

void test() {
	assert(firstUniqueChar("loveleetcode") == 2);

	std::vector<std::string> words = { "eat", "tea", "tan", "ate", "nat", "bat" };
	std::vector<std::vector<std::string>> groups = { { "eat", "tea", "ate" }, { "tan", "nat" }, { "bat" } };
	assert(groupAnagrams(words) == groups);

	std::vector<int> nums = { 1, 1, 1, 2, 2, 3 };
	std::vector<int> result = { 1, 2 };
	assert(topKFrequent(nums, 2) == result);

	assert(isIsomorphic("egg", "add"));
	assert(!isIsomorphic("foo", "bar"));
}
