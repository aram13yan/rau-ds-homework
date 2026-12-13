#include <vector>
#include <set>
#include <map>
#include <string>

//4.time intervals
class TimeInterval {
public:
	int start;
	int end;

	TimeInterval(int s, int e) : start(s), end(e) {}

	bool operator<(const TimeInterval& other) const {
		return end <= other.start;
	}
};

std::vector<TimeInterval> getNonOverlapingIntervals(const std::vector<TimeInterval>& intervals) {
	std::set<TimeInterval> result;

	for (const TimeInterval& current : intervals) {
		if (current.start >= current.end) {
			continue;
		}

		bool overlap = false;
		for (const TimeInterval& interval : result) {
			if (current.start < interval.end && current.end > interval.start) {
				overlap = true;
				break;
			}
		}

		if (!overlap) {
			result.insert(current);
		}
	}
	return std::vector<TimeInterval>(result.begin(), result.end());
}

//5.transactions by category
class Transaction {
public:
	std::string category;
	double amount;
	int timestamp;

	Transaction(const std::string& c, double a, int t) : category(c), amount(a), timestamp(t) {}

	bool operator<(const Transaction& other) const {
		if (category == other.category) {
			return timestamp < other.timestamp;
		}
		return category < other.category;
	}
};

class TransactionManager {
private:
	std::map<std::string, std::set<Transaction>> transactions;

public:
	void addTransaction(const Transaction& t) {
		transactions[t.category].insert(t);
	}

	double getTotalByCategory(const std::string& category) const {
		auto it = transactions.find(category);
		if (it == transactions.end()) {
			return 0;
		}

		double sum = 0;
		for (const Transaction& t : it->second) {
			sum += t.amount;
		}
		return sum;
	}

	double getTotalByCategoryInTimeRange(const std::string& category, int start, int end) const {
		auto it = transactions.find(category);
		if (it == transactions.end()) {
			return 0;
		}

		const std::set<Transaction>& s = it->second;
		Transaction first(category, 0, start);
		auto current = s.lower_bound(first);
		double sum = 0;

		while (current != s.end() && current->timestamp <= end) {
			sum += current->amount;
			current++;
		}
		return sum;
	}

	std::vector<std::string> getAllCategories() const {
		std::vector<std::string> result;

		for (const auto& element : transactions) {
			result.push_back(element.first);
		}
		return result;
	}
};

#include "tests.h"

int main() {
	test();
	return 0;
}
