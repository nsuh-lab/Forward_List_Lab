#include "list.h"
#include "task.h"

int main() {
	try {
		List<double> l1;
		List<double> res;
		
		List<double>::iterator curr_l1;
		
		l1.insert_front(0);
		curr_l1 = l1.begin();
		l1.insert_after(curr_l1, 5);
		++curr_l1;
		l1.insert_after(curr_l1, 100);
		++curr_l1;
		l1.insert_after(curr_l1, -1234);
		++curr_l1;
		l1.insert_after(curr_l1, -123);
		++curr_l1;
		l1.insert_after(curr_l1, 1234);
		++curr_l1;
		l1.insert_after(curr_l1, 1000000);
		
		res = sorting(l1);
		std::cout << res;
	}
	catch (const char* err) { std::cout << "Error: " << err << '\n'; };
	return 0;
}