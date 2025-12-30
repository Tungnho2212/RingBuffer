#include <gtest/gtest.h>
#include "ringbuffer.h"

TEST(RingBufferTest, Init) {
    ringbuffer_init(5);
    EXPECT_EQ(ringbuffer_is_empty(), 1);
    EXPECT_EQ(ringbuffer_size(), 0);
}

TEST(RingBufferTest, AddRemove) {
    ringbuffer_init(5);
    EXPECT_EQ(ringbuffer_add(10), 0);
    EXPECT_EQ(ringbuffer_add(20), 0);
    EXPECT_EQ(ringbuffer_size(), 2);

    int val;
    EXPECT_EQ(ringbuffer_remove(&val), 0);
    EXPECT_EQ(val, 10);
    EXPECT_EQ(ringbuffer_size(), 1);
}

TEST(RingBufferTest, FullCheck) {
    ringbuffer_init(2);
    ringbuffer_add(1);
    ringbuffer_add(2);
    EXPECT_EQ(ringbuffer_is_full(), 1);
    EXPECT_EQ(ringbuffer_add(3), -1);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
