#pragma once
#include <cassert>

void test() {
	std::vector<int> v = { 4, 10, 3, 5, 1 };
	MaxHeap<int> heap(v);
	assert(heap.top() == 10);

	heap.push(15);
	assert(heap.top() == 15);
	heap.pop();
	assert(heap.top() == 10 && heap.size() == 5);

	heap.clear();
	assert(heap.empty());
	assert(MaxHeap<int>::isHeap({ 50, 30, 20, 10, 5 }));
	assert(!MaxHeap<int>::isHeap(v));
}
