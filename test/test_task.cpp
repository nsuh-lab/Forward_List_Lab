#include "gtest/gtest.h"
#include "list.h"
#include "task.h"

TEST(Task_Test, list_with_size_multiple_of_two) {
	List<double> list;
	List<double> res;
	List<double> expected_res;
	List<double>::iterator curr;
	List<double>::iterator curr_res;

	expected_res.insert_front(2);
	curr_res = expected_res.begin();
	expected_res.insert_after(curr_res, 3);
	++curr_res;
	expected_res.insert_after(curr_res, 5);
	++curr_res;
	expected_res.insert_after(curr_res, 100);



	list.insert_front(100);
	curr = list.begin();
	list.insert_after(curr, 5);
	++curr;
	list.insert_after(curr, 3);
	++curr;
	list.insert_after(curr, 2);

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}
TEST(Task_Test, list_without_elements) {
	List<double> list;
	List<double> res;
	List<double> expected_res;

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}
TEST(Task_Test, list_with_one_element) {
	List<double> list;
	List<double> res;
	List<double> expected_res;

	list.insert_front(10);
	expected_res.insert_front(10);

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}
TEST(Task_Test, list_with_same_elements) {
	List<double> list;
	List<double> res;
	List<double> expected_res;
	List<double>::iterator curr;
	List<double>::iterator curr_res;

	list.insert_front(10);
	curr = list.begin();
	list.insert_after(curr, 10);
	++curr;
	list.insert_after(curr, 10);
	++curr;
	list.insert_after(curr, 10);
	++curr;
	list.insert_after(curr, 10);
	++curr;
	list.insert_after(curr, 10);

	expected_res.insert_front(10);
	curr_res = expected_res.begin();
	expected_res.insert_after(curr_res, 10);
	++curr_res;
	expected_res.insert_after(curr_res, 10);
	++curr_res;
	expected_res.insert_after(curr_res, 10);
	++curr_res;
	expected_res.insert_after(curr_res, 10);
	++curr_res;
	expected_res.insert_after(curr_res, 10);

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}

TEST(Task_Test, list_size_is_not_multiple_of_two) {
	List<double> list;
	List<double> res;
	List<double> expected_res;
	List<double>::iterator curr;
	List<double>::iterator curr_res;

	expected_res.insert_front(-1234);
	curr_res = expected_res.begin();
	expected_res.insert_after(curr_res, -1111);
	++curr_res;
	expected_res.insert_after(curr_res, -234);
	++curr_res;
	expected_res.insert_after(curr_res, 0);
	++curr_res;
	expected_res.insert_after(curr_res, 5);
	++curr_res;
	expected_res.insert_after(curr_res, 100);
	++curr_res;
	expected_res.insert_after(curr_res, 1000000);



	list.insert_front(0);
	curr = list.begin();
	list.insert_after(curr, 5);
	++curr;
	list.insert_after(curr, 100);
	++curr;
	list.insert_after(curr, -1234);
	++curr;
	list.insert_after(curr, -234);
	++curr;
	list.insert_after(curr, -1111);
	++curr;
	list.insert_after(curr, 1000000);

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}

TEST(Task_Test, list_size_is_big) {
	List<double> list;
	List<double> res;
	List<double> expected_res;
	List<double>::iterator curr;
	List<double>::iterator curr_res;

	list.insert_front(1000000);
	curr = list.begin();
	expected_res.insert_front(1);
	curr_res = expected_res.begin();

	for (int i = 999999; i >= 1; i--) {
		list.insert_after(curr, i);
		++curr;
	}
	for (int i = 2; i <= 1000000; i++) {
		expected_res.insert_after(curr_res, i);
		++curr_res;
	}

	res = sorting(list);

	EXPECT_EQ(expected_res, res);
}