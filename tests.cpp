#include <gtest/gtest.h>
#include "binary_tree.h"
#include "complex_number.h"
#include "function_wrapper.h"
#include "person.h"
#include <functional>
#include <string>
#include <ctime>
#include <vector>
#include <algorithm>
#include <climits>

extern "C" 
{
    void _Exit(int status) { exit(status); }
    void quick_exit(int status) { exit(status); }
}

// 1. Тесты для базовых операций BinaryTree

TEST(BinaryTreeTest, EmptyTree) 
{
    BinaryTree<int> tree;
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_FALSE(tree.contains(1));
    EXPECT_EQ(tree.getRoot(), nullptr);
}

TEST(BinaryTreeTest, SingleNode)
{
    BinaryTree<int> tree;
    tree.insert(42);
    
    EXPECT_FALSE(tree.isEmpty());
    EXPECT_TRUE(tree.contains(42));
    EXPECT_NE(tree.getRoot(), nullptr);
    EXPECT_EQ(tree.getRoot()->data, 42);
}

TEST(BinaryTreeTest, DuplicateInsert) 
{
    BinaryTree<int> tree;
    tree.insert(10);
    tree.insert(10);
    
    EXPECT_TRUE(tree.contains(10));
    
    int count = 0;
    tree.traverseInOrder([&count](int) { count++; });
    EXPECT_EQ(count, 1);
}

// 2. Тесты для ComplexNumber

TEST(ComplexNumberTest, ComparisonOperators) 
{
    ComplexNumber a(1.0, 2.0);
    ComplexNumber b(1.0, 2.0);
    ComplexNumber c(1.1, 2.0);
    
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(c < a);
}

TEST(ComplexNumberTest, MagnitudeCalculation) 
{
    ComplexNumber a(3.0, 4.0);
    EXPECT_DOUBLE_EQ(a.magnitude(), 5.0);
    
    ComplexNumber b(-3.0, -4.0);
    EXPECT_DOUBLE_EQ(b.magnitude(), 5.0);
}

// 3. Тесты для FunctionWrapper

int square(int x) { return x*x; }
int cube(int x) { return x*x*x; }

TEST(FunctionWrapperTest, Equality) 
{
    FunctionWrapper<int, int> wrap1(square);
    FunctionWrapper<int, int> wrap2(square);
    FunctionWrapper<int, int> wrap3(cube);
    
    EXPECT_TRUE(wrap1 == wrap2);
    EXPECT_FALSE(wrap1 == wrap3);
}

TEST(FunctionWrapperTest, Functionality) 
{
    FunctionWrapper<int, int> wrap(square);
    EXPECT_EQ(wrap(2), 4);
    EXPECT_EQ(wrap(3), 9);
    
    FunctionWrapper<int, int> wrap2(cube);
    EXPECT_EQ(wrap2(2), 8);
    EXPECT_EQ(wrap2(3), 27);
}

TEST(FunctionWrapperTest, DefaultConstructor) 
{
    FunctionWrapper<int, int> wrap;
    EXPECT_EQ(wrap(5), 0);
}

// 4. Тесты для Person

TEST(PersonTest, Comparison) {
    time_t now = time(nullptr);
    Person p1(PersonID(1), "A", "B", "C", now);
    Person p2(PersonID(1), "X", "Y", "Z", now);
    Person p3(PersonID(2), "A", "B", "C", now);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_TRUE(p1 < p3);
}

TEST(StudentTest, FullInfo) {
    Student s(PersonID(1), "Иван", nullptr, "Петров", 0, "CS", 3);
    EXPECT_EQ(s.GetFirstName(), "Иван");
    EXPECT_TRUE(s.GetMiddleName().empty());
    EXPECT_EQ(s.GetLastName(), "Петров");
    EXPECT_EQ(s.GetFaculty(), "CS");
    EXPECT_EQ(s.GetCourse(), 3);
}

// 5.Тесты для BinaryTree

class BinaryTreeAdvancedTest : public ::testing::Test 
{
protected:
    BinaryTree<int> tree;
    
    void SetUp() override 
    {
        for (int i = 0; i < 100; i++) 
        {
            tree.insert(i % 10);
        }
    }
};

TEST_F(BinaryTreeAdvancedTest, ContainsAllElements) 
{
    for (int i = 0; i < 10; i++) 
    {
        EXPECT_TRUE(tree.contains(i));
    }
    EXPECT_FALSE(tree.contains(10));
}

TEST_F(BinaryTreeAdvancedTest, RemoveAllElements) 
{
    for (int i = 0; i < 10; i++) 
    {
        tree.remove(i);
        EXPECT_FALSE(tree.contains(i));
    }
    EXPECT_TRUE(tree.isEmpty());
}

// 6. Тесты для балансировки

TEST(BinaryTreeBalanceTest, BalanceEmptyTree) 
{
    BinaryTree<int> tree;
    tree.balance();
    EXPECT_TRUE(tree.isEmpty());
}

TEST(BinaryTreeBalanceTest, BalanceAlreadyBalanced) 
{
    BinaryTree<int> tree;
    tree.insert(5);
    tree.insert(3);
    tree.insert(7);
    
    tree.balance();
    EXPECT_TRUE(tree.contains(5));
    EXPECT_TRUE(tree.contains(3));
    EXPECT_TRUE(tree.contains(7));
}

// 7. Тесты для поддеревьев

TEST(BinaryTreeSubtreeTest, ExtractNonExistentSubtree) 
{
    BinaryTree<int> tree;
    tree.insert(5);
    
    BinaryTree<int> subtree = tree.extractSubtree(10);
    EXPECT_TRUE(subtree.isEmpty());
}

TEST(BinaryTreeSubtreeTest, ContainsEmptySubtree) 
{
    BinaryTree<int> tree;
    tree.insert(1);
    
    BinaryTree<int> emptyTree;
    EXPECT_TRUE(tree.containsSubtree(emptyTree));
}

// 8. Граничные случаи

TEST(BinaryTreeEdgeCases, LargeNumbers) 
{
    BinaryTree<long long> tree;
    tree.insert(LLONG_MAX);
    tree.insert(LLONG_MIN);
    
    EXPECT_TRUE(tree.contains(LLONG_MAX));
    EXPECT_TRUE(tree.contains(LLONG_MIN));
}

TEST(BinaryTreeEdgeCases, StringType) 
{
    BinaryTree<std::string> tree;
    tree.insert("hello");
    tree.insert("world");
    tree.insert("!");
    
    EXPECT_TRUE(tree.contains("hello"));
    EXPECT_FALSE(tree.contains("foo"));
}

// 9. Тесты для reduce

TEST(BinaryTreeReduceTest, SumAllElements) 
{
    BinaryTree<int> tree;
    for (int i = 1; i <= 5; i++) 
    {
        tree.insert(i);
    }
    
    int sum = tree.reduce<int>([](int acc, int val) { return acc + val; }, 0);
    EXPECT_EQ(sum, 15);
}

TEST(BinaryTreeReduceTest, ConcatenateStrings) 
{
    BinaryTree<std::string> tree;
    tree.insert("a");
    tree.insert("b");
    tree.insert("c");
    
    std::string result = tree.reduce<std::string>([](std::string acc, std::string val) { return acc + val; }, "");
    
    EXPECT_TRUE(result.find("a") != std::string::npos);
    EXPECT_TRUE(result.find("b") != std::string::npos);
    EXPECT_TRUE(result.find("c") != std::string::npos);
}

// 10. Тесты для map и where

TEST(BinaryTreeMapTest, SquareAllElements) 
{
    BinaryTree<int> tree;
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);

    BinaryTree<int> squaredTree = tree.map([](int x) { return x * x; });
    
    EXPECT_TRUE(squaredTree.contains(1));
    EXPECT_TRUE(squaredTree.contains(4));
    EXPECT_TRUE(squaredTree.contains(9));
    EXPECT_FALSE(squaredTree.contains(2));
}

TEST(BinaryTreeMapTest, IntToStringConversion) 
{
    BinaryTree<int> intTree;
    intTree.insert(1);
    intTree.insert(2);
    intTree.insert(3);

    BinaryTree<std::string> stringTree;
    intTree.traversePreOrder([&stringTree](int x) 
    {
        stringTree.insert(std::to_string(x));
    });

    EXPECT_TRUE(stringTree.contains("1"));
    EXPECT_TRUE(stringTree.contains("2"));
    EXPECT_TRUE(stringTree.contains("3"));
    EXPECT_FALSE(stringTree.contains("4"));
}

TEST(BinaryTreeWhereTest, EvenNumbers) 
{
    BinaryTree<int> tree;
    for (int i = 1; i <= 10; i++) 
    {
        tree.insert(i);
    }

    BinaryTree<int> evenTree = tree.where([](int x) { return x % 2 == 0; });
    
    for (int i = 1; i <= 10; ++i) 
    {
        if (i % 2 == 0) 
        {
            EXPECT_TRUE(evenTree.contains(i));
        } 
        else 
        {
            EXPECT_FALSE(evenTree.contains(i));
        }
    }
}

TEST(BinaryTreeWhereTest, EmptyResult) 
{
    BinaryTree<int> tree;
    tree.insert(1);
    tree.insert(3);
    tree.insert(5);

    BinaryTree<int> emptyTree = tree.where([](int x) { return x > 10; });
    EXPECT_TRUE(emptyTree.isEmpty());
}

TEST(BinaryTreeMapWhereCombination, ComplexOperation) 
{
    BinaryTree<int> tree;
    for (int i = 1; i <= 5; i++) 
    {
        tree.insert(i);
    }

    BinaryTree<int> squaredTree = tree.map([](int x) { return x * x; });
    BinaryTree<int> result = squaredTree.where([](int x) { return x > 10; });
    
    EXPECT_FALSE(result.contains(1));
    EXPECT_FALSE(result.contains(4));
    EXPECT_FALSE(result.contains(9));
    EXPECT_TRUE(result.contains(16));
    EXPECT_TRUE(result.contains(25));
}
// 11. Тесты для обходов

TEST(BinaryTreeTraversalTest, PreOrder_KLP) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("KLP");
    EXPECT_EQ(result, "4 2 1 3 6 5 7 ");
}

TEST(BinaryTreeTraversalTest, InOrder_LKP) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("LKP");
    EXPECT_EQ(result, "1 2 3 4 5 6 7 ");
}

TEST(BinaryTreeTraversalTest, PostOrder_LPK) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("LPK");
    EXPECT_EQ(result, "1 3 2 5 7 6 4 ");
}

TEST(BinaryTreeTraversalTest, ReversePreOrder_KPL) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("KPL");
    EXPECT_EQ(result, "4 6 7 5 2 3 1 ");
}

TEST(BinaryTreeTraversalTest, ReverseInOrder_PKL) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("PKL");
    EXPECT_EQ(result, "7 6 5 4 3 2 1 ");
}

TEST(BinaryTreeTraversalTest, ReversePostOrder_PLK) 
{
    BinaryTree<int> tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(1);
    tree.insert(3);
    tree.insert(6);
    tree.insert(5);
    tree.insert(7);

    std::string result = tree.serialize("PLK");
    EXPECT_EQ(result, "7 5 6 3 1 2 4 ");
}

int main(int argc, char **argv) 
{
    ::testing::InitGoogleTest(&argc, argv); 
    return RUN_ALL_TESTS();
}