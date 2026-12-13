#pragma once
#include <cassert>

void test() {
	std::vector<TimeInterval> intervals = { { 60, 120 }, { 100, 180 }, { 200, 240 } };
	auto result = getNonOverlapingIntervals(intervals);
	assert(result.size() == 2 && result[0].end == 120 && result[1].start == 200);

	TransactionManager manager;
	manager.addTransaction(Transaction("Food", 50, 1000));
	manager.addTransaction(Transaction("Transport", 20, 1001));
	manager.addTransaction(Transaction("Food", 30, 1002));
	manager.addTransaction(Transaction("Food", 25, 1500));

	assert(manager.getTotalByCategory("Food") == 105);
	assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80);
	assert(manager.getAllCategories().size() == 2);
}
