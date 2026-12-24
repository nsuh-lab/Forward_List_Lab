#include "list.h"
#include "task.h"

List<double> split(List<double>& list, int n) {
	List<double>::iterator curr(list.begin());
	List<double> part;
	List<double>::iterator curr_part;

	if (curr == list.end()) {
		return list;
	}

	if (n > list.get_size()) {
		part.insert_front(*curr);
		++curr;
		list.erase_front();
		curr_part = part.begin();
		if (list.get_size() != 0) {
			while (curr != list.end()) {
				part.insert_after(curr_part, *curr);
				++curr_part;
				++curr;
				list.erase_front();
			}
		}
		return part;

	}

	part.insert_front(*curr);
	++curr;
	curr_part = part.begin();

	for (int i = 1; ((curr != list.end()) && (i < n)); i++) {
		part.insert_after(curr_part, *curr);
		++curr;
		++curr_part;
	}
	for (int i = 0; i < n; i++) {
		list.erase_front();
	}
	return part;
}

List<double> merge(List<double>& left, List<double>& right) {
	List<double> res;
	List<double>::iterator curr_left(left.begin());
	List<double>::iterator curr_right(right.begin());
	List<double>::iterator curr_res;

	while ((curr_left != left.end()) && (curr_right != right.end())) {
		if (*curr_left <= *curr_right) {
			if (res.get_size() == 0) {
				res.insert_front(*curr_left);
				curr_res = res.begin();
				++curr_left;
			}
			else {
				res.insert_after(curr_res, *curr_left);
				++curr_res;
				++curr_left;
			}
		}
		else {
			if (res.get_size() == 0) {
				res.insert_front(*curr_right);
				curr_res = res.begin();
				++curr_right;
			}
			else {
				res.insert_after(curr_res, *curr_right);
				++curr_res;
				++curr_right;
			}
		}
	}
	
	if (curr_left == left.end()) {
		while (curr_right != right.end()) {
			if (res.get_size() == 0) {
				res.insert_front(*curr_right);
				++curr_right;
				curr_res = res.begin();
			}
			else {
				res.insert_after(curr_res, *curr_right);
				++curr_res;
				++curr_right;
			}
		}
	}
	else if (curr_right == right.end()) {
		while (curr_left != left.end()) {
			if (res.get_size() == 0) {
				res.insert_front(*curr_left);
				++curr_left;
				curr_res = res.begin();
			}
			else {
				res.insert_after(curr_res, *curr_left);
				++curr_res;
				++curr_left;
			}
		}
	}
	return res;
}

List<double> sorting(List<double> list) {
	List<double> sorted_list;
	size_t size = list.get_size();

	for (int i = 1; i < size; i *= 2) {
		List<double> curr = std::move(list);
		List<double> merged;
		List<double>::iterator tail;
		while (curr.get_size() != 0) {
			List<double> left = split(curr, i);
			List<double> right = split(curr, i);
			merged = merge(left, right);
			if (sorted_list.get_size() == 0) {
				sorted_list = std::move(merged);
				tail = sorted_list.begin();
				for (int i = 0; i < sorted_list.get_size() - 1; i++)
					++tail;
			}
			else {
				for (List<double>::iterator curr_merged = merged.begin(); curr_merged != merged.end(); ++curr_merged) {
					tail = sorted_list.insert_after(tail, *curr_merged);
				}
			}
		}
		list = std::move(sorted_list);
	}
	return list;
}