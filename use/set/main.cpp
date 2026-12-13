#include <vector>
#include <set>

//4.find missing numbers
std::vector<int> findMissingNumbers(const std::vector<int>& nums, int n) {
	std::set<int> s;
	std::vector<int> result;

	for (int num : nums) {
		s.insert(num);
	}

	for (int i = 1; i <= n; i++) {
		if (s.find(i) == s.end()) {
			result.push_back(i);
		}
	}
	return result;
}

//5.find closest
int findClosest(const std::set<int>& s, int target) {
	if (s.empty()) {
		return -1;
	}

	auto it = s.lower_bound(target);
	if (it == s.begin()) {
		return *it;
	}
	if (it == s.end()) {
		it--;
		return *it;
	}

	int right = *it;
	it--;
	int left = *it;

	long long x = target;
	if (x - left <= right - x) {
		return left;
	}
	return right;
}

//6.range count
int rangeCount(const std::set<int>& s, int low, int high) {
	if (low > high) {
		return 0;
	}

	auto first = s.lower_bound(low);
	auto last = s.upper_bound(high);
	int count = 0;

	while (first != last) {
		count++;
		first++;
	}
	return count;
}

//7.symmetric difference
std::vector<int> symmetricDifference(const std::vector<int>& a, const std::vector<int>& b) {
	std::set<int> s1(a.begin(), a.end());
	std::set<int> s2(b.begin(), b.end());
	std::set<int> result;

	for (int num : s1) {
		if (s2.find(num) == s2.end()) {
			result.insert(num);
		}
	}

	for (int num : s2) {
		if (s1.find(num) == s1.end()) {
			result.insert(num);
		}
	}
	return std::vector<int>(result.begin(), result.end());
}

#include "tests.h"

int main() {
	test();
	return 0;
}
