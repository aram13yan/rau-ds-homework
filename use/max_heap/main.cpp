#include <vector>
#include <stdexcept>
#include <utility>

template <typename T>
class MaxHeap {
private:
	std::vector<T> heap;

	//1.parent and children
	size_t parent(size_t i) const {
		return (i - 1) / 2;
	}

	size_t leftChild(size_t i) const {
		return 2 * i + 1;
	}

	size_t rightChild(size_t i) const {
		return 2 * i + 2;
	}

	//2.sift up
	void siftUp(size_t i) {
		while (i > 0) {
			size_t p = parent(i);

			if (heap[p] < heap[i]) {
				std::swap(heap[p], heap[i]);
				i = p;
			}
			else {
				break;
			}
		}
	}

	//3.sift down
	void siftDown(size_t i) {
		while (leftChild(i) < heap.size()) {
			size_t left = leftChild(i);
			size_t right = rightChild(i);
			size_t largest = left;

			if (right < heap.size() && heap[left] < heap[right]) {
				largest = right;
			}

			if (heap[i] < heap[largest]) {
				std::swap(heap[i], heap[largest]);
				i = largest;
			}
			else {
				break;
			}
		}
	}

public:
	MaxHeap() {}

	//4.push
	void push(const T& value) {
		heap.push_back(value);
		siftUp(heap.size() - 1);
	}

	//5.pop
	void pop() {
		if (heap.empty()) {
			return;
		}

		heap[0] = heap.back();
		heap.pop_back();
		siftDown(0);
	}

	//6.top, size, empty, clear
	const T& top() const {
		if (heap.empty()) {
			throw std::out_of_range("empty heap");
		}
		return heap[0];
	}

	size_t size() const {
		return heap.size();
	}

	bool empty() const {
		return heap.empty();
	}

	void clear() {
		heap.clear();
	}

	//7.heapify
	MaxHeap(const std::vector<T>& data) {
		heap = data;

		for (size_t i = heap.size() / 2; i > 0; i--) {
			siftDown(i - 1);
		}
	}

	//8.is heap
	static bool isHeap(const std::vector<T>& data) {
		for (size_t i = 1; i < data.size(); i++) {
			size_t p = (i - 1) / 2;
			if (data[p] < data[i]) {
				return false;
			}
		}
		return true;
	}
};

#include "tests.h"

int main() {
	test();
	return 0;
}
