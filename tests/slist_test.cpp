#include "../src/memory_resource.h"
#include "../src/slist.h"
#include <gtest/gtest.h>
#include <string>

TEST(SListBasic, IntPushIterate)
{
    HeapMapMemoryResource mr;
    {
        SList<int> lst(&mr);
        EXPECT_TRUE(lst.empty());
        lst.push_front(1);
        lst.push_front(2);
        lst.push_front(3);
        std::vector<int> vals;
        for (auto &v : lst)
            vals.push_back(v);
        EXPECT_EQ(vals.size(), 3);
        EXPECT_EQ(vals[0], 3);
        EXPECT_EQ(vals[1], 2);
        EXPECT_EQ(vals[2], 1);
    }
}

struct S
{
    int a;
    double b;
    std::string s;
};

TEST(SListComplex, StructType)
{
    HeapMapMemoryResource mr;
    {
        SList<S> lst(&mr);
        lst.emplace_front(10, 3.14, std::string("hello"));
        lst.emplace_front(20, 2.71, std::string("world"));
        int counter = 0;
        for (auto &v : lst)
        {
            if (counter == 0)
            {
                EXPECT_EQ(v.a, 20);
                EXPECT_EQ(v.s, "world");
            }
            if (counter == 1)
            {
                EXPECT_EQ(v.a, 10);
                EXPECT_EQ(v.s, "hello");
            }
            ++counter;
        }
        EXPECT_EQ(counter, 2);
    }
}

TEST(MemoryResource, ReuseBlocks)
{
    HeapMapMemoryResource mr;
    EXPECT_EQ(mr.total_allocated_blocks(), 0);
    EXPECT_EQ(mr.total_free_blocks(), 0);
    {
        SList<int> lst(&mr);
        lst.push_front(1);
        lst.push_front(2);
        EXPECT_EQ(mr.total_allocated_blocks(), 2);
        lst.clear();
        EXPECT_EQ(mr.total_allocated_blocks(), 0);
        EXPECT_EQ(mr.total_free_blocks(), 2);
        lst.push_front(3);
        EXPECT_EQ(mr.total_allocated_blocks(), 1);
        EXPECT_EQ(mr.total_free_blocks(), 1);
    }
    // after list destroyed resource still holds freed blocks; destructor will free them
    EXPECT_GE(mr.total_free_blocks(), 0);
}
