///
/// @file ByteBufferTests.cpp
/// @brief Unit tests for ByteBuffer.
///

#include <sparq/Common/ByteBuffer.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>

using namespace sparq;

TEST(ByteBufferTests, IsEmptyAfterCreation)
{
    ByteBuffer<4> const buffer;

    EXPECT_TRUE(buffer.isEmpty());
    EXPECT_TRUE(buffer.getBytes().empty());
}

TEST(ByteBufferTests, HoldsItsOwnCopyOfTheBytes)
{
    std::array<std::uint8_t, 3> source{ 1, 2, 3 };
    auto const buffer = ByteBuffer<4>::copyOf(source);
    source.fill(0);

    ASSERT_TRUE(buffer);
    EXPECT_FALSE(buffer->isEmpty());
    EXPECT_TRUE(std::ranges::equal(buffer->getBytes(), std::array<std::uint8_t, 3>{ 1, 2, 3 }));
}

TEST(ByteBufferTests, AcceptsExactlyItsMaximumSize)
{
    std::array<std::uint8_t, 4> const source{ 1, 2, 3, 4 };
    auto const buffer = ByteBuffer<4>::copyOf(source);

    ASSERT_TRUE(buffer);
    EXPECT_EQ(buffer->getBytes().size(), ByteBuffer<4>::MAX_SIZE);
}

TEST(ByteBufferTests, RefusesMoreThanItsMaximumSize)
{
    std::array<std::uint8_t, 5> const source{};
    auto const buffer = ByteBuffer<4>::copyOf(source);

    ASSERT_FALSE(buffer);
    EXPECT_EQ(buffer.error(), ErrorCode::BufferTooSmall);
}
