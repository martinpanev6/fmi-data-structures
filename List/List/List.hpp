#pragma once

template <class T>
class List {
private:

	struct Node {
		T data;
		Node* prev = nullptr;
		Node* next = nullptr;
	};
	Node sentinel;
	int count = 0;

	void insert_before(Node* cur, const T& el) {
		Node* node = new Node{ el };
		node->data = el;
		node->next = cur;
		node->prev = cur->prev;
		node->prev->next = node;
		node->next->prev = node;
		++count;
	}

public:
	List() {
		sentinel.prev = &sentinel;
		sentinel.next = &sentinel;
	}

	~List() {
		while (count > 0) {
			pop_front();
		}
	}

	friend class List;

	void push_back(const T& el) {
		insert_before(&sentinel, el);
	}

	void push_front(const T& el) {
		insert_before(sentinel.next, el);
	}

	void insert(Node* where, const T& el) {
		insert_before(where, el);
	}

	T& back(){
		return sentinel.prev->data;
	}

	T& front() {
		return sentinel.next->data;
	}

	void remove(Node* n, const T& el) {
		n->prev->next = n->next;
		n->next->prev = n->prev;
		delete n;
		--count;
	}

	void pop_back() {
		remove(sentinel.prev);
	}

	void pop_front() {
		remove(sentinel.next);
	}

	class Iterator {

		Node* n = nullptr;
		Iterator(Node* n):n(n){}

	public:
		Iterator& operator++() {
			n = n->next;
			return *this;
		}
		Iterator operator++(int) {
			Iterator copy(*this);
			++*this;
			return copy;
		}

		Iterator operator--() {
			n = n->prev;
			return *this;
		}
		Iterator& operator--(int) {
			Iterator copy(*this);
			--*this;
			return copy;
		}

		bool operator==(const Iterator& other) {
			return n == other.n;
		}

		bool operator !=(const Iterator& other) {
			return !(*this == other);
		}

		T& operator*() {
			return n->data;
		}
		T* operator->() {
			return *n->data;
		}

		T& operator*() const{
			return n->data;
		}
		T* operator->() const{
			return &n->data;
		}

	};
	public:

		Iterator remove(Iterator it){
			Iterator res = it.n->next;
			remove(it.n);
			return res;
		}
		Iterator insert(Iterator it, const T& el) {
			insert(it.n, el);
			return it.n->prev;
		}

		Iterator begin() {
			return Iterator(sentinel->next);
		}

		Iterator end() {
			return Iterator(&sentinel);
		}
};