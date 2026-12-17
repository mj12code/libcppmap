#define UNICODE 1

#include <cppmap/JSONMap.h>

#include "JSONMapTestType.h"

#include <gtest/gtest.h>

// ----------------------------------------------------------------------------
// Deserialize Test (wchar_t)
// ----------------------------------------------------------------------------
TEST(OrderedJSONDeserializer, deserializeBoolW)
{
    const wchar_t* json = LR"(
        {
            "value":true
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value);
}

TEST(OrderedJSONDeserializer, deserializeInt32W)
{
    // 0xFFFFFFFF
    const wchar_t* json = LR"(
        {
            "value":4294967295
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, -1);
}

TEST(OrderedJSONDeserializer, deserializeUint32W)
{
    // 0x80000000
    const wchar_t* json = LR"(
        {
            "value":2147483648
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, 2147483648U);
}

TEST(OrderedJSONDeserializer, deserializeInt64W)
{
    // 0xFFFFFFFF FFFFFFFF
    const wchar_t* json = LR"(
        {
            "value":18446744073709551615
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, -1);
}

TEST(OrderedJSONDeserializer, deserializeUint64W)
{
    // 0x80000000 00000000
    const wchar_t* json = LR"(
        {
            "value":9223372036854775808
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, 9223372036854775808ULL);
}

TEST(OrderedJSONDeserializer, deserializeDoubleW)
{
    const wchar_t* json = LR"(
        {
            "value":100.123
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value, 100.123);
}

TEST(OrderedJSONDeserializer, deserializeStringW)
{
    const wchar_t* json = LR"(
        {
            "value":"hello"
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, L"hello");
}

TEST(OrderedJSONDeserializer, deserializeObjectW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "value0":100,
                "value1":"hello"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<Object<InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.value0, 100);
    EXPECT_EQ(sp->value.value1, L"hello");
}

TEST(OrderedJSONDeserializer, deserializeSharedObjectW)
{
    const wchar_t* json = LR"(
        {
            "value0":{
                "value0":{},
                "value1":200
            },
            "value1":100
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<SharedObject>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value0);
    EXPECT_EQ(sp->value1, 100);
    EXPECT_EQ(sp->value0->value0, nullptr);
    EXPECT_EQ(sp->value0->value1, 200);
}

TEST(OrderedJSONDeserializer, deserializeBoolArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                true,
                false,
                true,
                false
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<BoolArrayObject>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[0]);
    EXPECT_FALSE(sp->value[1]);
    EXPECT_TRUE(sp->value[2]);
    EXPECT_FALSE(sp->value[3]);
}

TEST(OrderedJSONDeserializer, deserializeInt32ArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                100,
                200,
                300
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 100);
    EXPECT_EQ(sp->value[1], 200);
    EXPECT_EQ(sp->value[2], 300);
}

TEST(OrderedJSONDeserializer, deserializeUint32ArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                400,
                500,
                600
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 400);
    EXPECT_EQ(sp->value[1], 500);
    EXPECT_EQ(sp->value[2], 600);
}

TEST(OrderedJSONDeserializer, deserializeInt64ArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                100,
                200,
                300
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 100);
    EXPECT_EQ(sp->value[1], 200);
    EXPECT_EQ(sp->value[2], 300);
}

TEST(OrderedJSONDeserializer, deserializeUint64ArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                400,
                500,
                600
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 400);
    EXPECT_EQ(sp->value[1], 500);
    EXPECT_EQ(sp->value[2], 600);
}

TEST(OrderedJSONDeserializer, deserializeDoubleArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                100.20,
                200.30,
                300.40
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[1], 200.30);
    EXPECT_DOUBLE_EQ(sp->value[2], 300.40);
}

TEST(OrderedJSONDeserializer, deserializeStringArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                "hello",
                "world",
                "aaa"
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], L"hello");
    EXPECT_EQ(sp->value[1], L"world");
    EXPECT_EQ(sp->value[2], L"aaa");
}

TEST(OrderedJSONDeserializer, deserializeObjectArrayW)
{
    const wchar_t* json = LR"(
        {
            "value":[
                { "value0":100, "value1":"hello" },
                { "value0":200, "value1":"world" },
                { "value0":300, "value1":"aaa" }
            ]
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<ArrayObject<InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0].value0, 100);
    EXPECT_EQ(sp->value[0].value1, L"hello");
    EXPECT_EQ(sp->value[1].value0, 200);
    EXPECT_EQ(sp->value[1].value1, L"world");
    EXPECT_EQ(sp->value[2].value0, 300);
    EXPECT_EQ(sp->value[2].value1, L"aaa");
}

TEST(OrderedJSONDeserializer, deserializeInt32BoolUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[100]);
    EXPECT_TRUE(sp->value[200]);
}

TEST(OrderedJSONDeserializer, deserializeInt32Int32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 3000);
    EXPECT_EQ(sp->value[200], 2000);
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 2147483650);
    EXPECT_EQ(sp->value[200], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeInt32Int64UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 4294967298L);
    EXPECT_EQ(sp->value[200], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint64UoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 9223372036854775810UL);
    EXPECT_EQ(sp->value[200], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeInt32DoubleUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[100], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[200], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeInt32StringUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], L"aaa");
    EXPECT_EQ(sp->value[200], L"world");
}

TEST(OrderedJSONDeserializer, deserializeInt32ObjectUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100].value0, 3000);
    EXPECT_EQ(sp->value[100].value1, L"ccc");
    EXPECT_EQ(sp->value[200].value0, 2000);
    EXPECT_EQ(sp->value[200].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeUint32BoolUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[2147483648]);
    EXPECT_TRUE(sp->value[2147483649]);
}

TEST(OrderedJSONDeserializer, deserializeUint32Int32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 3000);
    EXPECT_EQ(sp->value[2147483649], 2000);
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 2147483650);
    EXPECT_EQ(sp->value[2147483649], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeUint32Int64UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 4294967298L);
    EXPECT_EQ(sp->value[2147483649], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint64UoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 9223372036854775810UL);
    EXPECT_EQ(sp->value[2147483649], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeUint32DoubleUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[2147483648], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[2147483649], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeUint32StringUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], L"aaa");
    EXPECT_EQ(sp->value[2147483649], L"world");
}

TEST(OrderedJSONDeserializer, deserializeUint32ObjectUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648].value0, 3000);
    EXPECT_EQ(sp->value[2147483648].value1, L"ccc");
    EXPECT_EQ(sp->value[2147483649].value0, 2000);
    EXPECT_EQ(sp->value[2147483649].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeInt64BoolUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[4294967296L]);
    EXPECT_TRUE(sp->value[4294967297L]);
}

TEST(OrderedJSONDeserializer, deserializeInt64Int32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 3000);
    EXPECT_EQ(sp->value[4294967297], 2000);
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 2147483650);
    EXPECT_EQ(sp->value[4294967297], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeInt64Int64UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 4294967298L);
    EXPECT_EQ(sp->value[4294967297], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint64UoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 9223372036854775810UL);
    EXPECT_EQ(sp->value[4294967297], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeInt64DoubleUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[4294967296], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[4294967297], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeInt64StringUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], L"aaa");
    EXPECT_EQ(sp->value[4294967297], L"world");
}

TEST(OrderedJSONDeserializer, deserializeInt64ObjectUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296].value0, 3000);
    EXPECT_EQ(sp->value[4294967296].value1, L"ccc");
    EXPECT_EQ(sp->value[4294967297].value0, 2000);
    EXPECT_EQ(sp->value[4294967297].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeUint64BoolUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[9223372036854775808UL]);
    EXPECT_TRUE(sp->value[9223372036854775809UL]);
}

TEST(OrderedJSONDeserializer, deserializeUint64Int32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 3000);
    EXPECT_EQ(sp->value[9223372036854775809UL], 2000);
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 2147483650);
    EXPECT_EQ(sp->value[9223372036854775809UL], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeUint64Int64UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 4294967298L);
    EXPECT_EQ(sp->value[9223372036854775809UL], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint64UoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 9223372036854775810UL);
    EXPECT_EQ(sp->value[9223372036854775809UL], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeUint64DoubleUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775809UL], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeUint64StringUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], L"aaa");
    EXPECT_EQ(sp->value[9223372036854775809UL], L"world");
}

TEST(OrderedJSONDeserializer, deserializeUint64ObjectUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL].value0, 3000);
    EXPECT_EQ(sp->value[9223372036854775808UL].value1, L"ccc");
    EXPECT_EQ(sp->value[9223372036854775809UL].value0, 2000);
    EXPECT_EQ(sp->value[9223372036854775809UL].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeStringBoolUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[L"k100"]);
    EXPECT_TRUE(sp->value[L"k200"]);
}

TEST(OrderedJSONDeserializer, deserializeStringInt32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"], 3000);
    EXPECT_EQ(sp->value[L"k200"], 2000);
}

TEST(OrderedJSONDeserializer, deserializeStringUint32UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"], 2147483650);
    EXPECT_EQ(sp->value[L"k200"], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeStringInt64UoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"], 4294967298L);
    EXPECT_EQ(sp->value[L"k200"], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeStringUint64UoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"], 9223372036854775810UL);
    EXPECT_EQ(sp->value[L"k200"], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeStringDoubleUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[L"k100"], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[L"k200"], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeStringStringUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"], L"aaa");
    EXPECT_EQ(sp->value[L"k200"], L"world");
}

TEST(OrderedJSONDeserializer, deserializeStringObjectUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"].value0, 3000);
    EXPECT_EQ(sp->value[L"k100"].value1, L"ccc");
    EXPECT_EQ(sp->value[L"k200"].value0, 2000);
    EXPECT_EQ(sp->value[L"k200"].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeInt32BoolUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32Int32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32Int64UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint64UoMultiMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32DoubleUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32StringUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"hello" || v.second == L"aaa");
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"world");
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32ObjectUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == L"aaa" || v.second.value1 == L"ccc");
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == L"bbb");
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32BoolUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32Int32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32Int64UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint64UoMultiMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32DoubleUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32StringUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"hello" || v.second == L"aaa");
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"world");
    });
}

TEST(OrderedJSONDeserializer, deserializeUint32ObjectUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == L"aaa" || v.second.value1 == L"ccc");
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == L"bbb");
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64BoolUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64Int32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64Int64UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint64UoMultiMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64DoubleUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64StringUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"hello" || v.second == L"aaa");
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"world");
    });
}

TEST(OrderedJSONDeserializer, deserializeInt64ObjectUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == L"aaa" || v.second.value1 == L"ccc");
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == L"bbb");
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64BoolUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64Int32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64Int64UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint64UoMultiMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64DoubleUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64StringUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"hello" || v.second == L"aaa");
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"world");
    });
}

TEST(OrderedJSONDeserializer, deserializeUint64ObjectUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == L"aaa" || v.second.value1 == L"ccc");
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == L"bbb");
    });
}

TEST(OrderedJSONDeserializer, deserializeStringBoolUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringInt32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringUint32UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringInt64UoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringUint64UoMultiMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringDoubleUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(OrderedJSONDeserializer, deserializeStringStringUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, std::wstring>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"hello" || v.second == L"aaa");
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, std::wstring>& v) {
        EXPECT_TRUE(v.second == L"world");
    });
}

TEST(OrderedJSONDeserializer, deserializeStringObjectUoMultiMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::wstring, InnerObjectW>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(L"k100"), 2);
    auto v1 = sp->value.equal_range(L"k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::wstring, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == L"aaa" || v.second.value1 == L"ccc");
    });
    auto v2 = sp->value.equal_range(L"k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::wstring, InnerObjectW>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == L"bbb");
    });
}

TEST(OrderedJSONDeserializer, deserializeInt32BoolArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[100][0]);
    EXPECT_FALSE(sp->value[100][1]);
    EXPECT_TRUE(sp->value[200][0]);
}

TEST(OrderedJSONDeserializer, deserializeInt32Int32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 1000);
    EXPECT_EQ(sp->value[100][1], 3000);
    EXPECT_EQ(sp->value[200][0], 2000);
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 2147483648);
    EXPECT_EQ(sp->value[100][1], 2147483650);
    EXPECT_EQ(sp->value[200][0], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeInt32Int64ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 4294967296L);
    EXPECT_EQ(sp->value[100][1], 4294967298L);
    EXPECT_EQ(sp->value[200][0], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeInt32Uint64ArrayUoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[100][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[200][0], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeInt32DoubleArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[100][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[100][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[200][0], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeInt32StringArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<std::wstring>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], L"hello");
    EXPECT_EQ(sp->value[100][1], L"aaa");
    EXPECT_EQ(sp->value[200][0], L"world");
}

TEST(OrderedJSONDeserializer, deserializeInt32ObjectArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<InnerObjectW>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0].value0, 1000);
    EXPECT_EQ(sp->value[100][0].value1, L"aaa");
    EXPECT_EQ(sp->value[100][1].value0, 3000);
    EXPECT_EQ(sp->value[100][1].value1, L"ccc");
    EXPECT_EQ(sp->value[200][0].value0, 2000);
    EXPECT_EQ(sp->value[200][0].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeUint32BoolUoMapDequeW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[2147483648][0]);
    EXPECT_FALSE(sp->value[2147483648][1]);
    EXPECT_TRUE(sp->value[2147483649][0]);
}

TEST(OrderedJSONDeserializer, deserializeUint32Int32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 1000);
    EXPECT_EQ(sp->value[2147483648][1], 3000);
    EXPECT_EQ(sp->value[2147483649][0], 2000);
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 2147483648);
    EXPECT_EQ(sp->value[2147483648][1], 2147483650);
    EXPECT_EQ(sp->value[2147483649][0], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeUint32Int64ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 4294967296L);
    EXPECT_EQ(sp->value[2147483648][1], 4294967298L);
    EXPECT_EQ(sp->value[2147483649][0], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeUint32Uint64ArrayUoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[2147483648][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[2147483649][0], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeUint32DoubleArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[2147483648][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[2147483648][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[2147483649][0], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeUint32StringArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<std::wstring>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], L"hello");
    EXPECT_EQ(sp->value[2147483648][1], L"aaa");
    EXPECT_EQ(sp->value[2147483649][0], L"world");
}

TEST(OrderedJSONDeserializer, deserializeUint32ObjectArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<InnerObjectW>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0].value0, 1000);
    EXPECT_EQ(sp->value[2147483648][0].value1, L"aaa");
    EXPECT_EQ(sp->value[2147483648][1].value0, 3000);
    EXPECT_EQ(sp->value[2147483648][1].value1, L"ccc");
    EXPECT_EQ(sp->value[2147483649][0].value0, 2000);
    EXPECT_EQ(sp->value[2147483649][0].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeInt64BoolUoMapDequeW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[4294967296L][0]);
    EXPECT_FALSE(sp->value[4294967296L][1]);
    EXPECT_TRUE(sp->value[4294967297L][0]);
}

TEST(OrderedJSONDeserializer, deserializeInt64Int32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 1000);
    EXPECT_EQ(sp->value[4294967296][1], 3000);
    EXPECT_EQ(sp->value[4294967297][0], 2000);
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 2147483648);
    EXPECT_EQ(sp->value[4294967296][1], 2147483650);
    EXPECT_EQ(sp->value[4294967297][0], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeInt64Int64ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 4294967296L);
    EXPECT_EQ(sp->value[4294967296][1], 4294967298L);
    EXPECT_EQ(sp->value[4294967297][0], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeInt64Uint64ArrayUoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[4294967296][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[4294967297][0], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeInt64DoubleArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[4294967296][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[4294967296][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[4294967297][0], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeInt64StringArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<std::wstring>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], L"hello");
    EXPECT_EQ(sp->value[4294967296][1], L"aaa");
    EXPECT_EQ(sp->value[4294967297][0], L"world");
}

TEST(OrderedJSONDeserializer, deserializeInt64ObjectArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<InnerObjectW>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0].value0, 1000);
    EXPECT_EQ(sp->value[4294967296][0].value1, L"aaa");
    EXPECT_EQ(sp->value[4294967296][1].value0, 3000);
    EXPECT_EQ(sp->value[4294967296][1].value1, L"ccc");
    EXPECT_EQ(sp->value[4294967297][0].value0, 2000);
    EXPECT_EQ(sp->value[4294967297][0].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeUint64BoolUoMapDequeW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[9223372036854775808UL][0]);
    EXPECT_FALSE(sp->value[9223372036854775808UL][1]);
    EXPECT_TRUE(sp->value[9223372036854775809UL][0]);
}

TEST(OrderedJSONDeserializer, deserializeUint64Int32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 1000);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 3000);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 2000);
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 2147483648);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 2147483650);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeUint64Int64ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 4294967296L);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 4294967298L);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeUint64Uint64ArrayUoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeUint64DoubleArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775809UL][0], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeUint64StringArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<std::wstring>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], L"hello");
    EXPECT_EQ(sp->value[9223372036854775808UL][1], L"aaa");
    EXPECT_EQ(sp->value[9223372036854775809UL][0], L"world");
}

TEST(OrderedJSONDeserializer, deserializeUint64ObjectArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<InnerObjectW>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0].value0, 1000);
    EXPECT_EQ(sp->value[9223372036854775808UL][0].value1, L"aaa");
    EXPECT_EQ(sp->value[9223372036854775808UL][1].value0, 3000);
    EXPECT_EQ(sp->value[9223372036854775808UL][1].value1, L"ccc");
    EXPECT_EQ(sp->value[9223372036854775809UL][0].value0, 2000);
    EXPECT_EQ(sp->value[9223372036854775809UL][0].value1, L"bbb");
}

TEST(OrderedJSONDeserializer, deserializeStringBoolUoMapDequeW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[L"k100"][0]);
    EXPECT_FALSE(sp->value[L"k100"][1]);
    EXPECT_TRUE(sp->value[L"k200"][0]);
}


TEST(OrderedJSONDeserializer, deserializeStringInt32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0], 1000);
    EXPECT_EQ(sp->value[L"k100"][1], 3000);
    EXPECT_EQ(sp->value[L"k200"][0], 2000);
}

TEST(OrderedJSONDeserializer, deserializeStringUint32ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0], 2147483648);
    EXPECT_EQ(sp->value[L"k100"][1], 2147483650);
    EXPECT_EQ(sp->value[L"k200"][0], 2147483649);
}

TEST(OrderedJSONDeserializer, deserializeStringInt64ArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0], 4294967296L);
    EXPECT_EQ(sp->value[L"k100"][1], 4294967298L);
    EXPECT_EQ(sp->value[L"k200"][0], 4294967297L);
}

TEST(OrderedJSONDeserializer, deserializeStringUint64ArrayUoMapW)
{
    // 0x8000000000000000 = 9223372036854775808
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[L"k100"][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[L"k200"][0], 9223372036854775809UL);
}

TEST(OrderedJSONDeserializer, deserializeStringDoubleArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[L"k100"][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[L"k100"][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[L"k200"][0], 200.30);
}

TEST(OrderedJSONDeserializer, deserializeStringStringArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<std::wstring>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0], L"hello");
    EXPECT_EQ(sp->value[L"k100"][1], L"aaa");
    EXPECT_EQ(sp->value[L"k200"][0], L"world");
}

TEST(OrderedJSONDeserializer, deserializeStringObjectArrayUoMapW)
{
    const wchar_t* json = LR"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMapW parser;
    auto sp = parser.deserialize<UoMapObject<std::wstring, std::vector<InnerObjectW>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[L"k100"][0].value0, 1000);
    EXPECT_EQ(sp->value[L"k100"][0].value1, L"aaa");
    EXPECT_EQ(sp->value[L"k100"][1].value0, 3000);
    EXPECT_EQ(sp->value[L"k100"][1].value1, L"ccc");
    EXPECT_EQ(sp->value[L"k200"][0].value0, 2000);
    EXPECT_EQ(sp->value[L"k200"][0].value1, L"bbb");
}

// ----------------------------------------------------------------------------
// Serialize Test (wchar_t)
// ----------------------------------------------------------------------------
TEST(JSONMapSerializer, serializeBoolW)
{
    Object<bool> obj;
    obj.value = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": false
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32W)
{
    Object<int32_t> obj;
    obj.value = 0x80000000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": -2147483648
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32W)
{
    Object<uint32_t> obj;
    obj.value = 0x80000000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": 2147483648
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64W)
{
    Object<int64_t> obj;
    obj.value = 0x8000000000000000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": -9223372036854775808
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64W)
{
    Object<uint64_t> obj;
    obj.value = 0x8000000000000000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": 9223372036854775808
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeDoubleW)
{
    Object<double> obj;
    obj.value = 100.245;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": 100.245
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringW)
{
    Object<std::wstring> obj;
    obj.value = L"hello";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": "hello"
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeObjectW)
{
    Object<InnerObjectW> obj;
    obj.value.value0 = 300;
    obj.value.value1 = L"world";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "value0": 300,
        "value1": "world"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeBoolArrayW)
{
    BoolArrayObject obj;
    obj.value.push_back(true);
    obj.value.push_back(false);
    obj.value.push_back(true);
    obj.value.push_back(false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        true,
        false,
        true,
        false
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32ArrayW)
{
    ArrayObject<int32_t> obj;
    obj.value.push_back(100);
    obj.value.push_back(200);
    obj.value.push_back(300);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        100,
        200,
        300
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32ArrayW)
{
    ArrayObject<uint32_t> obj;
    obj.value.push_back(400);
    obj.value.push_back(500);
    obj.value.push_back(600);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        400,
        500,
        600
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64ArrayW)
{
    ArrayObject<int64_t> obj;
    obj.value.push_back(100);
    obj.value.push_back(200);
    obj.value.push_back(300);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        100,
        200,
        300
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64ArrayW)
{
    ArrayObject<uint64_t> obj;
    obj.value.push_back(400);
    obj.value.push_back(500);
    obj.value.push_back(600);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        400,
        500,
        600
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeDoubleArrayW)
{
    ArrayObject<double> obj;
    obj.value.push_back(100.20);
    obj.value.push_back(200.30);
    obj.value.push_back(300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        100.2,
        200.3,
        300.4
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringArrayW)
{
    ArrayObject<std::wstring> obj;
    obj.value.push_back(L"hello");
    obj.value.push_back(L"world");
    obj.value.push_back(L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        "hello",
        "world",
        "aaa"
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeObjectArrayW)
{
    ArrayObject<InnerObjectW> obj;
    obj.value.push_back({ 100, L"hello" });
    obj.value.push_back({ 200, L"world" });
    obj.value.push_back({ 300, L"aaa" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": [
        {
            "value0": 100,
            "value1": "hello"
        },
        {
            "value0": 200,
            "value1": "world"
        },
        {
            "value0": 300,
            "value1": "aaa"
        }
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32BoolUoMapW)
{
    UoMapObject<int32_t, bool> obj;
    obj.value[100] = true;
    obj.value[200] = true;
    obj.value[100] = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": true,
        "100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int32UoMapW)
{
    UoMapObject<int32_t, int32_t> obj;
    obj.value[100] = 1000;
    obj.value[200] = 2000;
    obj.value[100] = 3000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 2000,
        "100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint32UoMapW)
{
    UoMapObject<int32_t, uint32_t> obj;
    obj.value[100] = 2147483648U;
    obj.value[200] = 2147483649U;
    obj.value[100] = 2147483650U;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 2147483649,
        "100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int64UoMapW)
{
    UoMapObject<int32_t, int64_t> obj;
    obj.value[100] = 4294967296LL;
    obj.value[200] = 4294967297LL;
    obj.value[100] = 4294967298LL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 4294967297,
        "100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint64UoMapW)
{
    UoMapObject<int32_t, uint64_t> obj;
    obj.value[100] = 9223372036854775808ULL;
    obj.value[200] = 9223372036854775809ULL;
    obj.value[100] = 9223372036854775810ULL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32DoubleUoMapW)
{
    UoMapObject<int32_t, double> obj;
    obj.value[100] = 100.20;
    obj.value[200] = 200.30;
    obj.value[100] = 300.40;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 200.3,
        "100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32StringUoMapW)
{
    UoMapObject<int32_t, std::wstring> obj;
    obj.value[100] = L"hello";
    obj.value[200] = L"world";
    obj.value[100] = L"aaa";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": "world",
        "100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32ObjectUoMapW)
{
    UoMapObject<int32_t, InnerObjectW> obj;
    obj.value[100] = { 1000, L"aaa" };
    obj.value[200] = { 2000, L"bbb" };
    obj.value[100] = { 3000, L"ccc" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32BoolUoMapW)
{
    UoMapObject<uint32_t, bool> obj;
    obj.value[2147483648] = true;
    obj.value[2147483649] = true;
    obj.value[2147483648] = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": true,
        "2147483648": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int32UoMapW)
{
    UoMapObject<uint32_t, int32_t> obj;
    obj.value[2147483648] = 1000;
    obj.value[2147483649] = 2000;
    obj.value[2147483648] = 3000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 2000,
        "2147483648": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint32UoMapW)
{
    UoMapObject<uint32_t, uint32_t> obj;
    obj.value[2147483648] = 2147483648U;
    obj.value[2147483649] = 2147483649U;
    obj.value[2147483648] = 2147483650U;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int64UoMapW)
{
    UoMapObject<uint32_t, int64_t> obj;
    obj.value[2147483648] = 4294967296LL;
    obj.value[2147483649] = 4294967297LL;
    obj.value[2147483648] = 4294967298LL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint64UoMapW)
{
    UoMapObject<uint32_t, uint64_t> obj;
    obj.value[2147483648] = 9223372036854775808ULL;
    obj.value[2147483649] = 9223372036854775809ULL;
    obj.value[2147483648] = 9223372036854775810ULL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32DoubleUoMapW)
{
    UoMapObject<uint32_t, double> obj;
    obj.value[2147483648] = 100.20;
    obj.value[2147483649] = 200.30;
    obj.value[2147483648] = 300.40;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32StringUoMapW)
{
    UoMapObject<uint32_t, std::wstring> obj;
    obj.value[2147483648] = L"hello";
    obj.value[2147483649] = L"world";
    obj.value[2147483648] = L"aaa";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": "world",
        "2147483648": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32ObjectUoMapW)
{
    UoMapObject<uint32_t, InnerObjectW> obj;
    obj.value[2147483648] = { 1000, L"aaa" };
    obj.value[2147483649] = { 2000, L"bbb" };
    obj.value[2147483648] = { 3000, L"ccc" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        },
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64BoolUoMapW)
{
    UoMapObject<int64_t, bool> obj;
    obj.value[4294967296LL] = true;
    obj.value[4294967297LL] = true;
    obj.value[4294967296LL] = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": true,
        "4294967296": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int32UoMapW)
{
    UoMapObject<int64_t, int32_t> obj;
    obj.value[4294967296LL] = 1000;
    obj.value[4294967297LL] = 2000;
    obj.value[4294967296LL] = 3000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 2000,
        "4294967296": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint32UoMapW)
{
    UoMapObject<int64_t, uint32_t> obj;
    obj.value[4294967296LL] = 2147483648U;
    obj.value[4294967297LL] = 2147483649U;
    obj.value[4294967296LL] = 2147483650U;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int64UoMapW)
{
    UoMapObject<int64_t, int64_t> obj;
    obj.value[4294967296LL] = 4294967296LL;
    obj.value[4294967297LL] = 4294967297LL;
    obj.value[4294967296LL] = 4294967298LL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint64UoMapW)
{
    UoMapObject<int64_t, uint64_t> obj;
    obj.value[4294967296LL] = 9223372036854775808ULL;
    obj.value[4294967297LL] = 9223372036854775809ULL;
    obj.value[4294967296LL] = 9223372036854775810ULL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64DoubleUoMapW)
{
    UoMapObject<int64_t, double> obj;
    obj.value[4294967296LL] = 100.20;
    obj.value[4294967297LL] = 200.30;
    obj.value[4294967296LL] = 300.40;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64StringUoMapW)
{
    UoMapObject<int64_t, std::wstring> obj;
    obj.value[4294967296LL] = L"hello";
    obj.value[4294967297LL] = L"world";
    obj.value[4294967296LL] = L"aaa";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": "world",
        "4294967296": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64ObjectUoMapW)
{
    UoMapObject<int64_t, InnerObjectW> obj;
    obj.value[4294967296LL] = { 1000, L"aaa" };
    obj.value[4294967297LL] = { 2000, L"bbb" };
    obj.value[4294967296LL] = { 3000, L"ccc" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        },
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64BoolUoMapW)
{
    UoMapObject<uint64_t, bool> obj;
    obj.value[9223372036854775808ULL] = true;
    obj.value[9223372036854775809ULL] = true;
    obj.value[9223372036854775808ULL] = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int32UoMapW)
{
    UoMapObject<uint64_t, int32_t> obj;
    obj.value[9223372036854775808ULL] = 1000;
    obj.value[9223372036854775809ULL] = 2000;
    obj.value[9223372036854775808ULL] = 3000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint32UoMapW)
{
    UoMapObject<uint64_t, uint32_t> obj;
    obj.value[9223372036854775808ULL] = 2147483648U;
    obj.value[9223372036854775809ULL] = 2147483649U;
    obj.value[9223372036854775808ULL] = 2147483650U;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int64UoMapW)
{
    UoMapObject<uint64_t, int64_t> obj;
    obj.value[9223372036854775808ULL] = 4294967296LL;
    obj.value[9223372036854775809ULL] = 4294967297LL;
    obj.value[9223372036854775808ULL] = 4294967298LL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint64UoMapW)
{
    UoMapObject<uint64_t, uint64_t> obj;
    obj.value[9223372036854775808ULL] = 9223372036854775808ULL;
    obj.value[9223372036854775809ULL] = 9223372036854775809ULL;
    obj.value[9223372036854775808ULL] = 9223372036854775810ULL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64DoubleUoMapW)
{
    UoMapObject<uint64_t, double> obj;
    obj.value[9223372036854775808ULL] = 100.20;
    obj.value[9223372036854775809ULL] = 200.30;
    obj.value[9223372036854775808ULL] = 300.40;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64StringUoMapW)
{
    UoMapObject<uint64_t, std::wstring> obj;
    obj.value[9223372036854775808ULL] = L"hello";
    obj.value[9223372036854775809ULL] = L"world";
    obj.value[9223372036854775808ULL] = L"aaa";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64ObjectUoMapW)
{
    UoMapObject<uint64_t, InnerObjectW> obj;
    obj.value[9223372036854775808ULL] = { 1000, L"aaa" };
    obj.value[9223372036854775809ULL] = { 2000, L"bbb" };
    obj.value[9223372036854775808ULL] = { 3000, L"ccc" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        },
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringBoolUoMapW)
{
    UoMapObject<std::wstring, bool> obj;
    obj.value[L"k100"] = true;
    obj.value[L"k200"] = true;
    obj.value[L"k100"] = false;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": true,
        "k100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt32UoMapW)
{
    UoMapObject<std::wstring, int32_t> obj;
    obj.value[L"k100"] = 1000;
    obj.value[L"k200"] = 2000;
    obj.value[L"k100"] = 3000;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 2000,
        "k100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint32UoMapW)
{
    UoMapObject<std::wstring, uint32_t> obj;
    obj.value[L"k100"] = 2147483648U;
    obj.value[L"k200"] = 2147483649U;
    obj.value[L"k100"] = 2147483650U;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt64UoMapW)
{
    UoMapObject<std::wstring, int64_t> obj;
    obj.value[L"k100"] = 4294967296LL;
    obj.value[L"k200"] = 4294967297LL;
    obj.value[L"k100"] = 4294967298LL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint64UoMapW)
{
    UoMapObject<std::wstring, uint64_t> obj;
    obj.value[L"k100"] = 9223372036854775808ULL;
    obj.value[L"k200"] = 9223372036854775809ULL;
    obj.value[L"k100"] = 9223372036854775810ULL;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringDoubleUoMapW)
{
    UoMapObject<std::wstring, double> obj;
    obj.value[L"k100"] = 100.20;
    obj.value[L"k200"] = 200.30;
    obj.value[L"k100"] = 300.40;

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 200.3,
        "k100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringStringUoMapW)
{
    UoMapObject<std::wstring, std::wstring> obj;
    obj.value[L"k100"] = L"hello";
    obj.value[L"k200"] = L"world";
    obj.value[L"k100"] = L"aaa";

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": "world",
        "k100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringObjectUoMapW)
{
    UoMapObject<std::wstring, InnerObjectW> obj;
    obj.value[L"k100"] = { 1000, L"aaa" };
    obj.value[L"k200"] = { 2000, L"bbb" };
    obj.value[L"k100"] = { 3000, L"ccc" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32BoolUoMultiMapW)
{
    UoMultiMapObject<int32_t, bool> obj;
    obj.value.emplace(100, true);
    obj.value.emplace(200, true);
    obj.value.emplace(100, false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": true,
        "100": true,
        "100": false
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": true,
        "100": false,
        "100": true
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": true,
        "100": false,
        "200": true
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": false,
        "100": true,
        "200": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));

}

TEST(JSONMapSerializer, serializeInt32Int32UoMultiMapW)
{
    UoMultiMapObject<int32_t, int32_t> obj;
    obj.value.emplace(100, 1000);
    obj.value.emplace(200, 2000);
    obj.value.emplace(100, 3000);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": 2000,
        "100": 1000,
        "100": 3000
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": 2000,
        "100": 3000,
        "100": 1000
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": 1000,
        "100": 3000,
        "200": 2000
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": 3000,
        "100": 1000,
        "200": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Uint32UoMultiMapW)
{
    UoMultiMapObject<int32_t, uint32_t> obj;
    obj.value.emplace(100, 2147483648U);
    obj.value.emplace(200, 2147483649U);
    obj.value.emplace(100, 2147483650U);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": 2147483649,
        "100": 2147483648,
        "100": 2147483650
    }
})";
    std::wstring expect2 = LR"({
    "value": {
        "200": 2147483649,
        "100": 2147483650,
        "100": 2147483648
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": 2147483648,
        "100": 2147483650,
        "200": 2147483649
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": 2147483650,
        "100": 2147483648,
        "200": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Int64UoMultiMapW)
{
    UoMultiMapObject<int32_t, int64_t> obj;
    obj.value.emplace(100, 4294967296LL);
    obj.value.emplace(200, 4294967297LL);
    obj.value.emplace(100, 4294967298LL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": 4294967297,
        "100": 4294967296,
        "100": 4294967298
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": 4294967297,
        "100": 4294967298,
        "100": 4294967296
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": 4294967296,
        "100": 4294967298,
        "200": 4294967297
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": 4294967298,
        "100": 4294967296,
        "200": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Uint64UoMultiMapW)
{
    UoMultiMapObject<int32_t, uint64_t> obj;
    obj.value.emplace(100, 9223372036854775808ULL);
    obj.value.emplace(200, 9223372036854775809ULL);
    obj.value.emplace(100, 9223372036854775810ULL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775808,
        "100": 9223372036854775810
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775810,
        "100": 9223372036854775808
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": 9223372036854775808,
        "100": 9223372036854775810,
        "200": 9223372036854775809
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": 9223372036854775810,
        "100": 9223372036854775808,
        "200": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32DoubleUoMultiMapW)
{
    UoMultiMapObject<int32_t, double> obj;
    obj.value.emplace(100, 100.20);
    obj.value.emplace(200, 200.30);
    obj.value.emplace(100, 300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": 200.3,
        "100": 100.2,
        "100": 300.4
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": 200.3,
        "100": 300.4,
        "100": 100.2
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": 100.2,
        "100": 300.4,
        "200": 200.3
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": 300.4,
        "100": 100.2,
        "200": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32StringUoMultiMapW)
{
    UoMultiMapObject<int32_t, std::wstring> obj;
    obj.value.emplace(100, L"hello");
    obj.value.emplace(200, L"world");
    obj.value.emplace(100, L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": "world",
        "100": "hello",
        "100": "aaa"
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": "world",
        "100": "aaa",
        "100": "hello"
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": "hello",
        "100": "aaa",
        "200": "world"
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": "aaa",
        "100": "hello",
        "200": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32ObjectUoMultiMapW)
{
    UoMultiMapObject<int32_t, InnerObjectW> obj;
    obj.value.emplace(100, InnerObjectW{ 1000, L"aaa" });
    obj.value.emplace(200, InnerObjectW{ 2000, L"bbb" });
    obj.value.emplace(100, InnerObjectW{ 3000, L"ccc" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "100": {
            "value0": 1000,
            "value1": "aaa"
        }
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "200": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "100": {
            "value0": 1000,
            "value1": "aaa"
        },

        "200": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32BoolUoMultiMapW)
{
    UoMultiMapObject<uint32_t, bool> obj;
    obj.value.emplace(2147483648, true);
    obj.value.emplace(2147483649, true);
    obj.value.emplace(2147483648, false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": true,
        "2147483648": true,
        "2147483648": false
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": true,
        "2147483648": false,
        "2147483648": true
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": true,
        "2147483648": false,
        "2147483649": true
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": false,
        "2147483648": true,
        "2147483649": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Int32UoMultiMapW)
{
    UoMultiMapObject<uint32_t, int32_t> obj;
    obj.value.emplace(2147483648, 1000);
    obj.value.emplace(2147483649, 2000);
    obj.value.emplace(2147483648, 3000);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": 2000,
        "2147483648": 1000,
        "2147483648": 3000
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": 2000,
        "2147483648": 3000,
        "2147483648": 1000
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": 1000,
        "2147483648": 3000,
        "2147483649": 2000
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": 3000,
        "2147483648": 1000,
        "2147483649": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Uint32UoMultiMapW)
{
    UoMultiMapObject<uint32_t, uint32_t> obj;
    obj.value.emplace(2147483648, 2147483648U);
    obj.value.emplace(2147483649, 2147483649U);
    obj.value.emplace(2147483648, 2147483650U);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483648,
        "2147483648": 2147483650
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483650,
        "2147483648": 2147483648
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": 2147483648,
        "2147483648": 2147483650,
        "2147483649": 2147483649
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": 2147483650,
        "2147483648": 2147483648,
        "2147483649": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Int64UoMultiMapW)
{
    UoMultiMapObject<uint32_t, int64_t> obj;
    obj.value.emplace(2147483648, 4294967296LL);
    obj.value.emplace(2147483649, 4294967297LL);
    obj.value.emplace(2147483648, 4294967298LL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967296,
        "2147483648": 4294967298
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967298,
        "2147483648": 4294967296
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": 4294967296,
        "2147483648": 4294967298,
        "2147483649": 4294967297
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": 4294967298,
        "2147483648": 4294967296,
        "2147483649": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Uint64UoMultiMapW)
{
    UoMultiMapObject<uint32_t, uint64_t> obj;
    obj.value.emplace(2147483648, 9223372036854775808ULL);
    obj.value.emplace(2147483649, 9223372036854775809ULL);
    obj.value.emplace(2147483648, 9223372036854775810ULL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775810,
        "2147483648": 9223372036854775808
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810,
        "2147483649": 9223372036854775809
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": 9223372036854775810,
        "2147483648": 9223372036854775808,
        "2147483649": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32DoubleUoMultiMapW)
{
    UoMultiMapObject<uint32_t, double> obj;
    obj.value.emplace(2147483648, 100.20);
    obj.value.emplace(2147483649, 200.30);
    obj.value.emplace(2147483648, 300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 100.2,
        "2147483648": 300.4
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 300.4,
        "2147483648": 100.2
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": 100.2,
        "2147483648": 300.4,
        "2147483649": 200.3
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": 300.4,
        "2147483648": 100.2,
        "2147483649": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32StringUoMultiMapW)
{
    UoMultiMapObject<uint32_t, std::wstring> obj;
    obj.value.emplace(2147483648, L"hello");
    obj.value.emplace(2147483649, L"world");
    obj.value.emplace(2147483648, L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": "world",
        "2147483648": "hello",
        "2147483648": "aaa"
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": "world",
        "2147483648": "aaa",
        "2147483648": "hello"
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": "hello",
        "2147483648": "aaa",
        "2147483649": "world"
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": "aaa",
        "2147483648": "hello",
        "2147483649": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32ObjectUoMultiMapW)
{
    UoMultiMapObject<uint32_t, InnerObjectW> obj;
    obj.value.emplace(2147483648, InnerObjectW{ 1000, L"aaa" });
    obj.value.emplace(2147483649, InnerObjectW{ 2000, L"bbb" });
    obj.value.emplace(2147483648, InnerObjectW{ 3000, L"ccc" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        },
        "2147483648": {
            "value0": 1000,
            "value1": "aaa"
        },
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        },
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        },
        "2147483648": {
            "value0": 1000,
            "value1": "aaa"
        }
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "2147483648": {
            "value0": 1000,
            "value1": "aaa"
        },
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        },
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        },
        "2147483648": {
            "value0": 1000,
            "value1": "aaa"
        },
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64BoolUoMultiMapW)
{
    UoMultiMapObject<int64_t, bool> obj;
    obj.value.emplace(4294967296LL, true);
    obj.value.emplace(4294967297LL, true);
    obj.value.emplace(4294967296LL, false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": true,
        "4294967296": true,
        "4294967296": false
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": true,
        "4294967296": false,
        "4294967296": true
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": true,
        "4294967296": false,
        "4294967297": true
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": false,
        "4294967296": true,
        "4294967297": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Int32UoMultiMapW)
{
    UoMultiMapObject<int64_t, int32_t> obj;
    obj.value.emplace(4294967296LL, 1000);
    obj.value.emplace(4294967297LL, 2000);
    obj.value.emplace(4294967296LL, 3000);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": 2000,
        "4294967296": 1000,
        "4294967296": 3000
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": 2000,
        "4294967296": 3000,
        "4294967296": 1000
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": 1000,
        "4294967296": 3000,
        "4294967297": 2000
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": 3000,
        "4294967296": 1000,
        "4294967297": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Uint32UoMultiMapW)
{
    UoMultiMapObject<int64_t, uint32_t> obj;
    obj.value.emplace(4294967296LL, 2147483648U);
    obj.value.emplace(4294967297LL, 2147483649U);
    obj.value.emplace(4294967296LL, 2147483650U);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483648,
        "4294967296": 2147483650
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483650,
        "4294967296": 2147483648
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": 2147483648,
        "4294967296": 2147483650,
        "4294967297": 2147483649
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": 2147483650,
        "4294967296": 2147483648,
        "4294967297": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Int64UoMultiMapW)
{
    UoMultiMapObject<int64_t, int64_t> obj;
    obj.value.emplace(4294967296LL, 4294967296LL);
    obj.value.emplace(4294967297LL, 4294967297LL);
    obj.value.emplace(4294967296LL, 4294967298LL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967296,
        "4294967296": 4294967298
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967298,
        "4294967296": 4294967296
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": 4294967296,
        "4294967296": 4294967298,
        "4294967297": 4294967297
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": 4294967298,
        "4294967296": 4294967296,
        "4294967297": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Uint64UoMultiMapW)
{
    UoMultiMapObject<int64_t, uint64_t> obj;
    obj.value.emplace(4294967296LL, 9223372036854775808ULL);
    obj.value.emplace(4294967297LL, 9223372036854775809ULL);
    obj.value.emplace(4294967296LL, 9223372036854775810ULL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775810,
        "4294967296": 9223372036854775808
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810,
        "4294967297": 9223372036854775809
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": 9223372036854775810,
        "4294967296": 9223372036854775808,
        "4294967297": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64DoubleUoMultiMapW)
{
    UoMultiMapObject<int64_t, double> obj;
    obj.value.emplace(4294967296LL, 100.20);
    obj.value.emplace(4294967297LL, 200.30);
    obj.value.emplace(4294967296LL, 300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 100.2,
        "4294967296": 300.4
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 300.4,
        "4294967296": 100.2
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": 100.2,
        "4294967296": 300.4,
        "4294967297": 200.3
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": 300.4,
        "4294967296": 100.2,
        "4294967297": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64StringUoMultiMapW)
{
    UoMultiMapObject<int64_t, std::wstring> obj;
    obj.value.emplace(4294967296LL, L"hello");
    obj.value.emplace(4294967297LL, L"world");
    obj.value.emplace(4294967296LL, L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": "world",
        "4294967296": "hello",
        "4294967296": "aaa"
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": "world",
        "4294967296": "aaa",
        "4294967296": "hello"
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": "hello",
        "4294967296": "aaa",
        "4294967297": "world"
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": "aaa",
        "4294967296": "hello",
        "4294967297": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64ObjectUoMultiMapW)
{
    UoMultiMapObject<int64_t, InnerObjectW> obj;
    obj.value.emplace(4294967296LL, InnerObjectW{ 1000, L"aaa" });
    obj.value.emplace(4294967297LL, InnerObjectW{ 2000, L"bbb" });
    obj.value.emplace(4294967296LL, InnerObjectW{ 3000, L"ccc" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        },
        "4294967296": {
            "value0": 1000,
            "value1": "aaa"
        },
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        },
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        },
        "4294967296": {
            "value0": 1000,
            "value1": "aaa"
        }
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "4294967296": {
            "value0": 1000,
            "value1": "aaa"
        },
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        },
        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        },
        "4294967296": {
            "value0": 1000,
            "value1": "aaa"
        },

        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64BoolUoMultiMapW)
{
    UoMultiMapObject<uint64_t, bool> obj;
    obj.value.emplace(9223372036854775808ULL, true);
    obj.value.emplace(9223372036854775809ULL, true);
    obj.value.emplace(9223372036854775808ULL, false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": true,
        "9223372036854775808": false
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": false,
        "9223372036854775808": true
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": true,
        "9223372036854775808": false,
        "9223372036854775809": true
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": false,
        "9223372036854775808": true,
        "9223372036854775809": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Int32UoMultiMapW)
{
    UoMultiMapObject<uint64_t, int32_t> obj;
    obj.value.emplace(9223372036854775808ULL, 1000);
    obj.value.emplace(9223372036854775809ULL, 2000);
    obj.value.emplace(9223372036854775808ULL, 3000);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 1000,
        "9223372036854775808": 3000
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 3000,
        "9223372036854775808": 1000
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": 1000,
        "9223372036854775808": 3000,
        "9223372036854775809": 2000
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": 3000,
        "9223372036854775808": 1000,
        "9223372036854775809": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Uint32UoMultiMapW)
{
    UoMultiMapObject<uint64_t, uint32_t> obj;
    obj.value.emplace(9223372036854775808ULL, 2147483648U);
    obj.value.emplace(9223372036854775809ULL, 2147483649U);
    obj.value.emplace(9223372036854775808ULL, 2147483650U);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483650,
        "9223372036854775808": 2147483648
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650,
        "9223372036854775809": 2147483649
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": 2147483650,
        "9223372036854775808": 2147483648,
        "9223372036854775809": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Int64UoMultiMapW)
{
    UoMultiMapObject<uint64_t, int64_t> obj;
    obj.value.emplace(9223372036854775808ULL, 4294967296LL);
    obj.value.emplace(9223372036854775809ULL, 4294967297LL);
    obj.value.emplace(9223372036854775808ULL, 4294967298LL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967298,
        "9223372036854775808": 4294967296
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298,
        "9223372036854775809": 4294967297
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": 4294967298,
        "9223372036854775808": 4294967296,
        "9223372036854775809": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Uint64UoMultiMapW)
{
    UoMultiMapObject<uint64_t, uint64_t> obj;
    obj.value.emplace(9223372036854775808ULL, 9223372036854775808ULL);
    obj.value.emplace(9223372036854775809ULL, 9223372036854775809ULL);
    obj.value.emplace(9223372036854775808ULL, 9223372036854775810ULL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775810,
        "9223372036854775808": 9223372036854775808
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810,
        "9223372036854775809": 9223372036854775809
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": 9223372036854775810,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775809": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64DoubleUoMultiMapW)
{
    UoMultiMapObject<uint64_t, double> obj;
    obj.value.emplace(9223372036854775808ULL, 100.20);
    obj.value.emplace(9223372036854775809ULL, 200.30);
    obj.value.emplace(9223372036854775808ULL, 300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 300.4,
        "9223372036854775808": 100.2
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4,
        "9223372036854775809": 200.3
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": 300.4,
        "9223372036854775808": 100.2,
        "9223372036854775809": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64StringUoMultiMapW)
{
    UoMultiMapObject<uint64_t, std::wstring> obj;
    obj.value.emplace(9223372036854775808ULL, L"hello");
    obj.value.emplace(9223372036854775809ULL, L"world");
    obj.value.emplace(9223372036854775808ULL, L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa"
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "aaa",
        "9223372036854775808": "hello"
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa",
        "9223372036854775809": "world"
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": "aaa",
        "9223372036854775808": "hello",
        "9223372036854775809": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));

}

TEST(JSONMapSerializer, serializeUint64ObjectUoMultiMapW)
{
    UoMultiMapObject<uint64_t, InnerObjectW> obj;
    obj.value.emplace(9223372036854775808ULL, InnerObjectW{ 1000, L"aaa" });
    obj.value.emplace(9223372036854775809ULL, InnerObjectW{ 2000, L"bbb" });
    obj.value.emplace(9223372036854775808ULL, InnerObjectW{ 3000, L"ccc" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        },
        "9223372036854775808": {
            "value0": 1000,
            "value1": "aaa"
        },
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        },
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        },
        "9223372036854775808": {
            "value0": 1000,
            "value1": "aaa"
        }
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "9223372036854775808": {
            "value0": 1000,
            "value1": "aaa"
        },
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        },
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        },
        "9223372036854775808": {
            "value0": 1000,
            "value1": "aaa"
        },
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringBoolUoMultiMapW)
{
    UoMultiMapObject<std::wstring, bool> obj;
    obj.value.emplace(L"k100", true);
    obj.value.emplace(L"k200", true);
    obj.value.emplace(L"k100", false);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": true,
        "k100": true,
        "k100": false
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": true,
        "k100": false,
        "k100": true
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": true,
        "k100": false,
        "k200": true
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": false,
        "k100": true,
        "k200": true
    }
})";
    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringInt32UoMultiMapW)
{
    UoMultiMapObject<std::wstring, int32_t> obj;
    obj.value.emplace(L"k100", 1000);
    obj.value.emplace(L"k200", 2000);
    obj.value.emplace(L"k100", 3000);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": 2000,
        "k100": 1000,
        "k100": 3000
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": 2000,
        "k100": 3000,
        "k100": 1000
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": 1000,
        "k100": 3000,
        "k200": 2000
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": 3000,
        "k100": 1000,
        "k200": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringUint32UoMultiMapW)
{
    UoMultiMapObject<std::wstring, uint32_t> obj;
    obj.value.emplace(L"k100", 2147483648U);
    obj.value.emplace(L"k200", 2147483649U);
    obj.value.emplace(L"k100", 2147483650U);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483648,
        "k100": 2147483650
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483650,
        "k100": 2147483648
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": 2147483648,
        "k100": 2147483650,
        "k200": 2147483649
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": 2147483650,
        "k100": 2147483648,
        "k200": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringInt64UoMultiMapW)
{
    UoMultiMapObject<std::wstring, int64_t> obj;
    obj.value.emplace(L"k100", 4294967296LL);
    obj.value.emplace(L"k200", 4294967297LL);
    obj.value.emplace(L"k100", 4294967298LL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967296,
        "k100": 4294967298
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967298,
        "k100": 4294967296
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": 4294967296,
        "k100": 4294967298,
        "k200": 4294967297
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": 4294967298,
        "k100": 4294967296,
        "k200": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringUint64UoMultiMapW)
{
    UoMultiMapObject<std::wstring, uint64_t> obj;
    obj.value.emplace(L"k100", 9223372036854775808ULL);
    obj.value.emplace(L"k200", 9223372036854775809ULL);
    obj.value.emplace(L"k100", 9223372036854775810ULL);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775808,
        "k100": 9223372036854775810
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775810,
        "k100": 9223372036854775808
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": 9223372036854775808,
        "k100": 9223372036854775810,
        "k200": 9223372036854775809
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": 9223372036854775810,
        "k100": 9223372036854775808,
        "k200": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringDoubleUoMultiMapW)
{
    UoMultiMapObject<std::wstring, double> obj;
    obj.value.emplace(L"k100", 100.20);
    obj.value.emplace(L"k200", 200.30);
    obj.value.emplace(L"k100", 300.40);

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": 200.3,
        "k100": 100.2,
        "k100": 300.4
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": 200.3,
        "k100": 300.4,
        "k100": 100.2
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": 100.2,
        "k100": 300.4,
        "k200": 200.3
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": 300.4,
        "k100": 100.2,
        "k200": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringStringUoMultiMapW)
{
    UoMultiMapObject<std::wstring, std::wstring> obj;
    obj.value.emplace(L"k100", L"hello");
    obj.value.emplace(L"k200", L"world");
    obj.value.emplace(L"k100", L"aaa");

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": "world",
        "k100": "hello",
        "k100": "aaa"
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": "world",
        "k100": "aaa",
        "k100": "hello"
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": "hello",
        "k100": "aaa",
        "k200": "world"
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": "aaa",
        "k100": "hello",
        "k200": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringObjectUoMultiMapW)
{
    UoMultiMapObject<std::wstring, InnerObjectW> obj;
    obj.value.emplace(L"k100", InnerObjectW{ 1000, L"aaa" });
    obj.value.emplace(L"k200", InnerObjectW{ 2000, L"bbb" });
    obj.value.emplace(L"k100", InnerObjectW{ 3000, L"ccc" });

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect1 = LR"({
    "value": {
        "k200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "k100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    std::wstring expect2 = LR"({
    "value": {
        "k200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "k100": {
            "value0": 1000,
            "value1": "aaa"
        }
    }
})";

    std::wstring expect3 = LR"({
    "value": {
        "k100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "k200": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    std::wstring expect4 = LR"({
    "value": {
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        },
        "k100": {
            "value0": 1000,
            "value1": "aaa"
        },

        "k200": {
            "value0": 2000,
            "value1": "bbb"
        }
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32BoolArrayUoMapW)
{
    UoMapObject<int32_t, std::deque<bool>> obj;
    obj.value[100] = { true, false };
    obj.value[200] = { true };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": true,
        "100": true,
        "100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int32ArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<int32_t>> obj;
    obj.value[100] = { 1000, 3000 };
    obj.value[200] = { 2000 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 2000,
        "100": 1000,
        "100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint32ArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<uint32_t>> obj;
    obj.value[100] = { 2147483648U, 2147483650U };
    obj.value[200] = { 2147483649U };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 2147483649,
        "100": 2147483648,
        "100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int64ArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<int64_t>> obj;
    obj.value[100] = { 4294967296LL, 4294967298LL };
    obj.value[200] = { 4294967297LL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 4294967297,
        "100": 4294967296,
        "100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint64ArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<uint64_t>> obj;
    obj.value[100] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[200] = { 9223372036854775809ULL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775808,
        "100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32DoubleArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<double>> obj;
    obj.value[100] = { 100.20, 300.40 };
    obj.value[200] = { 200.30 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": 200.3,
        "100": 100.2,
        "100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32StringArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<std::wstring>> obj;
    obj.value[100] = { L"hello", L"aaa" };
    obj.value[200] = { L"world" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": "world",
        "100": "hello",
        "100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32ObjectArrayUoMapW)
{
    UoMapObject<int32_t, std::vector<InnerObjectW>> obj;
    obj.value[100] = {{ 1000, L"aaa" }, { 3000, L"ccc" }};
    obj.value[200] = {{ 2000, L"bbb" }};

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32BoolArrayUoMapW)
{
    UoMapObject<uint32_t, std::deque<bool>> obj;
    obj.value[2147483648] = { true, false };
    obj.value[2147483649] = { true };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": true,
        "2147483648": true,
        "2147483648": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int32ArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<int32_t>> obj;
    obj.value[2147483648] = { 1000, 3000 };
    obj.value[2147483649] = { 2000 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 2000,
        "2147483648": 1000,
        "2147483648": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint32ArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<uint32_t>> obj;
    obj.value[2147483648] = { 2147483648U, 2147483650U };
    obj.value[2147483649] = { 2147483649U };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483648,
        "2147483648": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int64ArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<int64_t>> obj;
    obj.value[2147483648] = { 4294967296LL, 4294967298LL };
    obj.value[2147483649] = { 4294967297LL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967296,
        "2147483648": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint64ArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<uint64_t>> obj;
    obj.value[2147483648] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[2147483649] = { 9223372036854775809ULL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32DoubleArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<double>> obj;
    obj.value[2147483648] = { 100.20, 300.40 };
    obj.value[2147483649] = { 200.30 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 100.2,
        "2147483648": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32StringArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<std::wstring>> obj;
    obj.value[2147483648] = { L"hello", L"aaa" };
    obj.value[2147483649] = { L"world" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": "world",
        "2147483648": "hello",
        "2147483648": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32ObjectArrayUoMapW)
{
    UoMapObject<uint32_t, std::vector<InnerObjectW>> obj;
    obj.value[2147483648] = {{ 1000, L"aaa" }, { 3000, L"ccc" }};
    obj.value[2147483649] = {{ 2000, L"bbb" }};

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "2147483649": {
            "value0": 2000,
            "value1": "bbb"
        },
        "2147483648": {
            "value0": 1000,
            "value1": "aaa"
        },
        "2147483648": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64BoolArrayUoMapW)
{
    UoMapObject<int64_t, std::deque<bool>> obj;
    obj.value[4294967296LL] = { true, false };
    obj.value[4294967297LL] = { true };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": true,
        "4294967296": true,
        "4294967296": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int32ArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<int32_t>> obj;
    obj.value[4294967296LL] = { 1000, 3000 };
    obj.value[4294967297LL] = { 2000 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 2000,
        "4294967296": 1000,
        "4294967296": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint32ArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<uint32_t>> obj;
    obj.value[4294967296LL] = { 2147483648U, 2147483650U };
    obj.value[4294967297LL] = { 2147483649U };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483648,
        "4294967296": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int64ArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<int64_t>> obj;
    obj.value[4294967296LL] = { 4294967296LL, 4294967298LL };
    obj.value[4294967297LL] = { 4294967297LL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967296,
        "4294967296": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint64ArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<uint64_t>> obj;
    obj.value[4294967296LL] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[4294967297LL] = { 9223372036854775809ULL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64DoubleArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<double>> obj;
    obj.value[4294967296LL] = { 100.20, 300.40 };
    obj.value[4294967297LL] = { 200.30 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 100.2,
        "4294967296": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64StringArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<std::wstring>> obj;
    obj.value[4294967296LL] = { L"hello", L"aaa" };
    obj.value[4294967297LL] = { L"world" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": "world",
        "4294967296": "hello",
        "4294967296": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64ObjectArrayUoMapW)
{
    UoMapObject<int64_t, std::vector<InnerObjectW>> obj;
    obj.value[4294967296LL] = {{ 1000, L"aaa" }, { 3000, L"ccc" }};
    obj.value[4294967297LL] = {{ 2000, L"bbb" }};

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "4294967297": {
            "value0": 2000,
            "value1": "bbb"
        },
        "4294967296": {
            "value0": 1000,
            "value1": "aaa"
        },
        "4294967296": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64BoolArrayUoMapW)
{
    UoMapObject<uint64_t, std::deque<bool>> obj;
    obj.value[9223372036854775808ULL] = { true, false };
    obj.value[9223372036854775809ULL] = { true };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": true,
        "9223372036854775808": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int32ArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<int32_t>> obj;
    obj.value[9223372036854775808ULL] = { 1000, 3000 };
    obj.value[9223372036854775809ULL] = { 2000 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 1000,
        "9223372036854775808": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint32ArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<uint32_t>> obj;
    obj.value[9223372036854775808ULL] = { 2147483648U, 2147483650U };
    obj.value[9223372036854775809ULL] = { 2147483649U };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int64ArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<int64_t>> obj;
    obj.value[9223372036854775808ULL] = { 4294967296LL, 4294967298LL };
    obj.value[9223372036854775809ULL] = { 4294967297LL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint64ArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<uint64_t>> obj;
    obj.value[9223372036854775808ULL] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[9223372036854775809ULL] = { 9223372036854775809ULL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64DoubleArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<double>> obj;
    obj.value[9223372036854775808ULL] = { 100.20, 300.40 };
    obj.value[9223372036854775809ULL] = { 200.30 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64StringArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<std::wstring>> obj;
    obj.value[9223372036854775808ULL] = { L"hello", L"aaa" };
    obj.value[9223372036854775809ULL] = { L"world" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64ObjectArrayUoMapW)
{
    UoMapObject<uint64_t, std::vector<InnerObjectW>> obj;
    obj.value[9223372036854775808ULL] = {{ 1000, L"aaa" }, { 3000, L"ccc" }};
    obj.value[9223372036854775809ULL] = {{ 2000, L"bbb" }};

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "9223372036854775809": {
            "value0": 2000,
            "value1": "bbb"
        },
        "9223372036854775808": {
            "value0": 1000,
            "value1": "aaa"
        },
        "9223372036854775808": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringBoolArrayUoMapW)
{
    UoMapObject<std::wstring, std::deque<bool>> obj;
    obj.value[L"k100"] = { true, false };
    obj.value[L"k200"] = { true };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": true,
        "k100": true,
        "k100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt32ArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<int32_t>> obj;
    obj.value[L"k100"] = { 1000, 3000 };
    obj.value[L"k200"] = { 2000 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 2000,
        "k100": 1000,
        "k100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint32ArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<uint32_t>> obj;
    obj.value[L"k100"] = { 2147483648U, 2147483650U };
    obj.value[L"k200"] = { 2147483649U };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483648,
        "k100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt64ArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<int64_t>> obj;
    obj.value[L"k100"] = { 4294967296LL, 4294967298LL };
    obj.value[L"k200"] = { 4294967297LL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967296,
        "k100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint64ArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<uint64_t>> obj;
    obj.value[L"k100"] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[L"k200"] = { 9223372036854775809ULL };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775808,
        "k100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringDoubleArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<double>> obj;
    obj.value[L"k100"] = { 100.20, 300.40 };
    obj.value[L"k200"] = { 200.30 };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": 200.3,
        "k100": 100.2,
        "k100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringStringArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<std::wstring>> obj;
    obj.value[L"k100"] = { L"hello", L"aaa" };
    obj.value[L"k200"] = { L"world" };

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": "world",
        "k100": "hello",
        "k100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringObjectArrayUoMapW)
{
    UoMapObject<std::wstring, std::vector<InnerObjectW>> obj;
    obj.value[L"k100"] = {{ 1000, L"aaa" }, { 3000, L"ccc" }};
    obj.value[L"k200"] = {{ 2000, L"bbb" }};

    cppmap::JSONMapW parser;
    std::wstring json = parser.serialize(obj);

    std::wstring expect = LR"({
    "value": {
        "k200": {
            "value0": 2000,
            "value1": "bbb"
        },
        "k100": {
            "value0": 1000,
            "value1": "aaa"
        },
        "k100": {
            "value0": 3000,
            "value1": "ccc"
        }
    }
})";

    EXPECT_EQ(json, expect);
}
