#include <map>
#include <vector>
#include <string>
#include <algorithm>

//4.first unique char
int firstUniqueChar(const std::string& s) {
	std::map<char, int> count;

	for (char c : s) {
		count[c]++;
	}

	for (int i = 0; i < (int)s.size(); i++) {
		if (count[s[i]] == 1) {
			return i;
		}
	}
	return -1;
}

//5.group anagrams
std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
	std::map<std::string, std::vector<std::string>> groups;
	std::vector<std::string> keys;
	std::vector<std::vector<std::string>> result;

	for (const std::string& word : words) {
		std::string key = word;
		std::sort(key.begin(), key.end());

		if (groups.find(key) == groups.end()) {
			keys.push_back(key);
		}
		groups[key].push_back(word);
	}

	for (const std::string& key : keys) {
		result.push_back(groups[key]);
	}
	return result;
}

//6.top k frequent
std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
	class Cmp {
	public:
		bool operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const {
			if (a.second == b.second) {
				return a.first < b.first;
			}
			return a.second > b.second;
		}
	};

	std::map<int, int> count;
	std::vector<std::pair<int, int>> v;
	std::vector<int> result;

	for (int num : nums) {
		count[num]++;
	}

	for (const auto& element : count) {
		v.push_back(element);
	}

	std::sort(v.begin(), v.end(), Cmp());

	for (int i = 0; i < k && i < (int)v.size(); i++) {
		result.push_back(v[i].first);
	}
	return result;
}

//7.isomorphic strings
bool isIsomorphic(const std::string& s, const std::string& t) {
	if (s.size() != t.size()) {
		return false;
	}

	std::map<char, char> m1;
	std::map<char, char> m2;

	for (int i = 0; i < (int)s.size(); i++) {
		char a = s[i];
		char b = t[i];

		if (m1.find(a) != m1.end() && m1[a] != b) {
			return false;
		}
		if (m2.find(b) != m2.end() && m2[b] != a) {
			return false;
		}

		m1[a] = b;
		m2[b] = a;
	}
	return true;
}

#include "tests.h"

int main() {
	test();
	return 0;
}
