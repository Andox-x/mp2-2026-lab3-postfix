// ����� ��� �����

#include "stack.h"
#include <gtest.h>

TEST(TStack, DefaultConstructor_EmptyStack) {
    TStack<int> s;

    EXPECT_EQ(s.IsEmpty(), 1);
    EXPECT_EQ(s.size(), 0);
}

TEST(TStack, Push_IncreasesSize) {
    TStack<int> s;
    s.Push(1);
    EXPECT_EQ(s.IsEmpty(), 0);
    EXPECT_EQ(s.size(), 1);

    s.Push(2);
    EXPECT_EQ(s.size(), 2);
}

TEST(TStack, Push_ManyElements_Grows) {
    TStack<int> s;
    for (int i = 0; i < 100; ++i)
        s.Push(i);

    EXPECT_EQ(s.size(), 100);
    EXPECT_EQ(s.Top(), 99);
}

TEST(TStack, Top_DoesNotRemove) {
    TStack<int> s;
    s.Push(10);
    s.Push(20);

    EXPECT_EQ(s.Top(), 20);
    EXPECT_EQ(s.size(), 2);
    EXPECT_EQ(s.Top(), 20);
}

TEST(TStack, Top_Empty_Throws) {
    TStack<int> s;
    EXPECT_ANY_THROW(s.Top());
}

TEST(TStack, Pop_Empty_Throws) {
    TStack<int> s;
    EXPECT_ANY_THROW(s.Pop());
}

TEST(TStack, Pop_RemovesTop) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    s.Pop();
    EXPECT_EQ(s.Top(), 2);
    EXPECT_EQ(s.size(), 2);

    s.Pop();
    EXPECT_EQ(s.Top(), 1);
    EXPECT_EQ(s.size(), 1);

    s.Pop();
    EXPECT_EQ(s.IsEmpty(), 1);
    EXPECT_EQ(s.size(), 0);
}

TEST(TStack, Clear_MakesEmpty) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();

    EXPECT_EQ(s.IsEmpty(), 1);
    EXPECT_EQ(s.size(), 0);
}

TEST(TStack, Clear_ThenPush_Works) {
    TStack<int> s;
    s.Push(1);
    s.Clear();
    s.Push(42);
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(s.Top(), 42);
}

TEST(TStack, CopyConstructor_Works) {
    TStack<int> a;
    a.Push(1);
    a.Push(2);
    a.Push(3);

    TStack<int> b = a;

    EXPECT_EQ(b.size(), 3);
    EXPECT_EQ(b.Top(), 3);

    b.Pop();
    EXPECT_EQ(b.size(), 2);

    EXPECT_EQ(a.size(), 3);
    EXPECT_EQ(a.Top(), 3);
}

TEST(TStack, AssignmentOperator_Works) {
    TStack<int> a;
    a.Push(1);
    a.Push(2);

    TStack<int> b;
    b.Push(100);
    b = a;

    EXPECT_EQ(b.size(), 2);
    EXPECT_EQ(b.Top(), 2);

    b.Pop();
    EXPECT_EQ(b.size(), 1);
    EXPECT_EQ(a.size(), 2);
}

TEST(TStack, AssignmentOperator_SelfAssignment) {
    TStack<int> a;
    a.Push(1);
    a.Push(2);

    a = a;

    EXPECT_EQ(a.size(), 2);
    EXPECT_EQ(a.Top(), 2);
}

TEST(TStack, WorksWithDouble) {
    TStack<double> s;
    s.Push(1.5);
    s.Push(2.5);
    EXPECT_EQ(s.Top(), 2.5);
    s.Pop();
    EXPECT_EQ(s.Top(), 1.5);
}

TEST(TStack, WorksWithChar) {
    TStack<char> s;
    s.Push('a');
    s.Push('b');
    EXPECT_EQ(s.Top(), 'b');
    s.Pop();
    EXPECT_EQ(s.Top(), 'a');
}

TEST(TStack, LIFO_Order) {
    TStack<int> s;
    for (int i = 0; i < 5; ++i)
        s.Push(i);

    for (int i = 4; i >= 0; --i) {
        EXPECT_EQ(s.Top(), i);
        s.Pop();
    }
    EXPECT_EQ(s.IsEmpty(), 1);
}

TEST(TStack, ManyPushPop) {
    TStack<int> s;
    for (int i = 0; i < 1000; ++i)
        s.Push(i);

    EXPECT_EQ(s.size(), 1000);

    for (int i = 999; i >= 0; --i) {
        EXPECT_EQ(s.Top(), i);
        s.Pop();
    }

    EXPECT_EQ(s.IsEmpty(), 1);
}