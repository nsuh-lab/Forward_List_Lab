#pragma once
#include <utility>
#include <stdexcept>
#include <iostream>

template<class T>
class List {
	struct Node {
		T data = T{};
		Node* next = nullptr;
		Node(const T& value, Node* next = nullptr) : data(value), next(next) {};
		Node(T&& value, Node* next = nullptr) : data(std::move(value)), next(next) {};
	};
	Node* first = nullptr;
	size_t size = 0;

public:

	class iterator {
		Node* curr = nullptr;
		friend class List;
	public:
		iterator() {};
		explicit iterator(Node* node) : curr(node) {};
		T& operator*() { return curr->data; };
		
		iterator& operator++() { curr = curr->next; return *this; };
		iterator operator++(int) { iterator tmp = *this; curr = curr->next; return tmp; };
		bool operator==(const iterator& it) const { return curr == it.curr; };
		bool operator!=(const iterator& it) const { return curr != it.curr; };
	};

	iterator begin() { return iterator(first); };
	iterator end() { return iterator(nullptr); };

	size_t get_size() const{
		return size;
	}

	size_t get_size() {
		return size;
	}

	List() {};

	List(size_t n, T value = T()) {
		if (n == 0) return;
		Node* curr = new Node{ value, nullptr };
		first = curr;
		size = 1;

		for (size_t i = 1; i < n; i++) {
			Node* tmp = new Node{ value, nullptr };
			curr->next = tmp;
			curr = curr->next;
			size++;
		}
	}

	~List() {
		clear();
	}

	void clear() {
		Node* curr = first;
		while (curr) {
			Node* next = curr->next;
			delete curr;
			curr = next;
		}
		size = 0;
		first = nullptr;
	}

	List(const List& other) {
		if (other.first == nullptr) 
			return;
		Node* curr = other.first;
		Node* tmp = new Node{ curr->data, nullptr };
		first = tmp;
		size = 1;
		curr = curr->next;
		while (curr) {
			Node* tmp2 = new Node{ curr->data };
			tmp->next = tmp2;
			tmp = tmp2;
			curr = curr->next;
			size++;
		}
	}

	List(List&& other) noexcept{
		first = other.first;
		size = other.size;
		other.first = nullptr;
		other.size = 0;
	}

	List& operator=(const List& other) {
		if (this == &other)
			return *this;
		if (other.first == nullptr) {
			clear();
			return *this;
		}	
		clear();
		Node* curr = other.first;
		Node* tmp = new Node{ curr->data, nullptr };
		first = tmp;
		size = 1;
		curr = curr->next;
		while (curr) {
			Node* tmp2 = new Node{ curr->data };
			tmp->next = tmp2;
			tmp = tmp2;
			curr = curr->next;
			size++;
		}
		return *this;
	}
	
	List& operator=(List&& other) noexcept {
		if (this != &other) {
			clear();
			first = other.first;
			size = other.size;
			other.first = nullptr;
			other.size = 0;
		}
		return *this;
	}

	iterator insert_after(iterator it, const T& value) {
		if (it.curr == nullptr)
			throw "position is end";
		Node* new_node = new Node{ value, it.curr->next };
		it.curr->next = new_node;
		size++;
		return iterator(new_node);
	}

	void insert_end(const T& value) {
		iterator it(begin());
		iterator tmp;
		while (it != end()) {
			tmp = it;
			++it;
		}
		insert_after(tmp, value);
	}

	iterator insert_front(const T& value) {
		first = new Node{value, first};
		size++;
		return iterator(first);
	}

	iterator erase_after(iterator it) {
		if (it.curr->next == nullptr)
			throw "No nodes after position";
		Node* save = it.curr->next;
		it.curr->next = save->next;
		size--;
		delete save;
		return iterator(it.curr->next);
	}

	void erase_front() {
		if (first == nullptr)
			throw "List is empty";
		Node* save = first;
		first = save->next;
		size--;
		delete save;
	}

	bool operator==(const List& list) const{
		if (get_size() != list.get_size())
			return false;
		Node* curr_list = list.first;
		Node* curr = first;
		while (curr_list) {
			if (curr->data != curr_list->data)
				return false;
			curr_list = curr_list->next;
			curr = curr->next;
		}
		return true;
	}

	bool operator!=(List& list) {
		if (*this == list)
			return false;
		else
			return true;
	}

	friend std::ostream& operator<<(std::ostream& ostr, List& list) {
		for (iterator it = list.begin(); it != list.end(); ++it)
			std::cout << *it << ' ';
		return ostr;
	}
};