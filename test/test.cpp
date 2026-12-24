#include "gtest/gtest.h"
#include "list.h"

TEST(List, DefaultCtorProducesEmptyList) {
    List<int> list;
    List<int> expected;
    EXPECT_EQ(expected, list);
}

TEST(List, SizeAndValueCtorProducesExpectedContent) {
    List<int> list(4, 7);

    List<int> expected;
    expected.insert_front(7);
    List<int>::iterator it = expected.begin();
    it = expected.insert_after(it, 7);
    it = expected.insert_after(it, 7);
    it = expected.insert_after(it, 7);

    EXPECT_EQ(expected, list);
}

TEST(List, CopyCtorProducesEqualContent) {
    List<int> original;
    original.insert_front(1);
    List<int>::iterator it = original.begin();
    it = original.insert_after(it, 2);
    it = original.insert_after(it, 3);

    List<int> copy(original);

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);
    e_it = expected.insert_after(e_it, 3);

    EXPECT_EQ(expected, copy);
}

TEST(List, CopyCtorIsIndependentFromOriginal) {
    List<int> original;
    original.insert_front(1);
    List<int>::iterator it = original.begin();
    it = original.insert_after(it, 2);

    List<int> copy(original);
    copy.insert_front(100);

    List<int> expected_original;
    expected_original.insert_front(1);
    List<int>::iterator e_it = expected_original.begin();
    e_it = expected_original.insert_after(e_it, 2);

    EXPECT_EQ(expected_original, original);
}

TEST(List, CopyCtorEmptyProducesEmptyList) {
    List<int> original;
    List<int> copy(original);
    List<int> expected;
    EXPECT_EQ(expected, copy);
}

TEST(List, MoveCtorStealsContent) {
    List<int> original;
    original.insert_front(1);
    List<int>::iterator it = original.begin();
    it = original.insert_after(it, 2);
    it = original.insert_after(it, 3);

    List<int> moved(std::move(original));

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);
    e_it = expected.insert_after(e_it, 3);

    EXPECT_EQ(expected, moved);
}

TEST(List, MoveCtorLeavesSourceEmpty) {
    List<int> original;
    original.insert_front(1);
    List<int>::iterator it = original.begin();
    it = original.insert_after(it, 2);

    List<int> moved(std::move(original));

    List<int> expected_empty;
    EXPECT_EQ(expected_empty, original);
}

TEST(List, CopyAssignReplacesContent) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator ita = a.begin();
    ita = a.insert_after(ita, 2);
    ita = a.insert_after(ita, 3);

    List<int> b;
    b.insert_front(4);
    List<int>::iterator itb = b.begin();
    itb = b.insert_after(itb, 5);
    itb = b.insert_after(itb, 6);
    itb = b.insert_after(itb, 7);

    b = a;

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);
    e_it = expected.insert_after(e_it, 3);

    EXPECT_EQ(expected, b);
}

TEST(List, CopyAssignIsIndependent) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator ita = a.begin();
    ita = a.insert_after(ita, 2);

    List<int> b;
    b = a;
    b.insert_front(99);

    List<int> expected_a;
    expected_a.insert_front(1);
    List<int>::iterator e_it = expected_a.begin();
    e_it = expected_a.insert_after(e_it, 2);

    EXPECT_EQ(expected_a, a);
}

TEST(List, CopyAssignSelfPreservesContent) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator it = a.begin();
    it = a.insert_after(it, 2);
    it = a.insert_after(it, 3);

    a = a;

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);
    e_it = expected.insert_after(e_it, 3);

    EXPECT_EQ(expected, a);
}

TEST(List, CopyAssignEmptyClearsTarget) {
    List<int> a;

    List<int> b;
    b.insert_front(1);
    List<int>::iterator itb = b.begin();
    itb = b.insert_after(itb, 2);
    itb = b.insert_after(itb, 3);

    b = a;

    List<int> expected;
    EXPECT_EQ(expected, b);
}

TEST(List, MoveAssignTransfersContent) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator it_a = a.begin();
    it_a = a.insert_after(it_a, 2);
    it_a = a.insert_after(it_a, 3);

    List<int> b;
    b.insert_front(4);
    List<int>::iterator it_b = b.begin();
    it_b = b.insert_after(it_b, 5);

    b = std::move(a);

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);
    e_it = expected.insert_after(e_it, 3);

    EXPECT_EQ(expected, b);
}

TEST(List, MoveAssignLeavesSourceEmpty) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator ita = a.begin();
    ita = a.insert_after(ita, 2);

    List<int> b;
    b = std::move(a);

    List<int> expected_empty;
    EXPECT_EQ(expected_empty, a);
}

TEST(List, MoveAssignSelfPreservesContent) {
    List<int> a;
    a.insert_front(1);
    List<int>::iterator it = a.begin();
    it = a.insert_after(it, 2);

    a = std::move(a);

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);

    EXPECT_EQ(expected, a);
}

TEST(List, ClearEmptyList) {
    List<int> list;
    list.insert_front(1);
    List<int>::iterator it = list.begin();
    it = list.insert_after(it, 2);
    it = list.insert_after(it, 3);
    it = list.insert_after(it, 4);

    list.clear();

    List<int> expected;
    EXPECT_EQ(expected, list);
}

TEST(List, EraseFrontDownToEmpty) {
    List<int> list;
    list.insert_front(1);
    List<int>::iterator it = list.begin();
    it = list.insert_after(it, 2);
    it = list.insert_after(it, 3);

    list.erase_front();
    list.erase_front();
    list.erase_front();

    List<int> expected;
    EXPECT_EQ(expected, list);
}

TEST(List, InsertAfterAtEndThrows) {
    List<int> list;
    list.insert_front(1);

    EXPECT_THROW(list.insert_after(list.end(), 99), const char*);
}

TEST(List, InsertAfterExceptionDoesNotCorruptList) {
    List<int> list;
    list.insert_front(1);
    List<int>::iterator it = list.begin();
    it = list.insert_after(it, 2);

    try {
        list.insert_after(list.end(), 99);
    }
    catch (...) {}

    List<int> expected;
    expected.insert_front(1);
    List<int>::iterator e_it = expected.begin();
    e_it = expected.insert_after(e_it, 2);

    EXPECT_EQ(expected, list);
}

TEST(List, Insert_Stress_Test_10_000_000_insert) {
    List<int> list;
    List<int> expected;
    list.insert_front(0);
    expected.insert_front(0);
    List<int>::iterator it = list.begin();
    List<int>::iterator e_it = expected.begin();

    for (int i = 1; i < 10000000; i++) {
        it = list.insert_after(it, i);
    }
    for (int i = 1; i < 10000000; i++) {
        e_it = expected.insert_after(e_it, i);
    }
    EXPECT_EQ(list, expected);
}

