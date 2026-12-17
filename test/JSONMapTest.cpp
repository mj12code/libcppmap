#include <cppmap/JSONMap.h>

#include "JSONMapTestType.h"

#include <gtest/gtest.h>

// ----------------------------------------------------------------------------
// Deserialize Test
// ----------------------------------------------------------------------------
TEST(JSONMapDeserializer, deserializeBool)
{
    const char* json = R"(
        {
            "value":true
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value);
}

TEST(JSONMapDeserializer, deserializeInt32)
{
    // 0xFFFFFFFF
    const char* json = R"(
        {
            "value":4294967295
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, -1);
}

TEST(JSONMapDeserializer, deserializeUint32)
{
    // 0x80000000
    const char* json = R"(
        {
            "value":2147483648
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, 2147483648U);
}

TEST(JSONMapDeserializer, deserializeInt64)
{
    // 0xFFFFFFFF FFFFFFFF
    const char* json = R"(
        {
            "value":18446744073709551615
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, -1);
}

TEST(JSONMapDeserializer, deserializeUint64)
{
    // 0x80000000 00000000
    const char* json = R"(
        {
            "value":9223372036854775808
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, 9223372036854775808ULL);
}

TEST(JSONMapDeserializer, deserializeDouble)
{
    const char* json = R"(
        {
            "value":100.123
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value, 100.123);
}

TEST(JSONMapDeserializer, deserializeString)
{
    const char* json = R"(
        {
            "value":"hello"
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value, "hello");
}

TEST(JSONMapDeserializer, deserializeObject)
{
    const char* json = R"(
        {
            "value":{
                "value0":100,
                "value1":"hello"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<Object<InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.value0, 100);
    EXPECT_EQ(sp->value.value1, "hello");
}

TEST(JSONMapDeserializer, deserializeSharedObject)
{
    const char* json = R"(
        {
            "value0":{
                "value0":{},
                "value1":200
            },
            "value1":100
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<SharedObject>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value0);
    EXPECT_EQ(sp->value1, 100);
    EXPECT_EQ(sp->value0->value0, nullptr);
    EXPECT_EQ(sp->value0->value1, 200);
}

TEST(JSONMapDeserializer, deserializeBoolArray)
{
    const char* json = R"(
        {
            "value":[
                true,
                false,
                true,
                false
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<BoolArrayObject>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[0]);
    EXPECT_FALSE(sp->value[1]);
    EXPECT_TRUE(sp->value[2]);
    EXPECT_FALSE(sp->value[3]);
}

TEST(JSONMapDeserializer, deserializeInt32Array)
{
    const char* json = R"(
        {
            "value":[
                100,
                200,
                300
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 100);
    EXPECT_EQ(sp->value[1], 200);
    EXPECT_EQ(sp->value[2], 300);
}

TEST(JSONMapDeserializer, deserializeUint32Array)
{
    const char* json = R"(
        {
            "value":[
                400,
                500,
                600
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 400);
    EXPECT_EQ(sp->value[1], 500);
    EXPECT_EQ(sp->value[2], 600);
}

TEST(JSONMapDeserializer, deserializeInt64Array)
{
    const char* json = R"(
        {
            "value":[
                100,
                200,
                300
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 100);
    EXPECT_EQ(sp->value[1], 200);
    EXPECT_EQ(sp->value[2], 300);
}

TEST(JSONMapDeserializer, deserializeUint64Array)
{
    const char* json = R"(
        {
            "value":[
                400,
                500,
                600
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], 400);
    EXPECT_EQ(sp->value[1], 500);
    EXPECT_EQ(sp->value[2], 600);
}

TEST(JSONMapDeserializer, deserializeDoubleArray)
{
    const char* json = R"(
        {
            "value":[
                100.20,
                200.30,
                300.40
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[1], 200.30);
    EXPECT_DOUBLE_EQ(sp->value[2], 300.40);
}

TEST(JSONMapDeserializer, deserializeStringArray)
{
    const char* json = R"(
        {
            "value":[
                "hello",
                "world",
                "aaa"
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0], "hello");
    EXPECT_EQ(sp->value[1], "world");
    EXPECT_EQ(sp->value[2], "aaa");
}

TEST(JSONMapDeserializer, deserializeObjectArray)
{
    const char* json = R"(
        {
            "value":[
                { "value0":100, "value1":"hello" },
                { "value0":200, "value1":"world" },
                { "value0":300, "value1":"aaa" }
            ]
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<ArrayObject<InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[0].value0, 100);
    EXPECT_EQ(sp->value[0].value1, "hello");
    EXPECT_EQ(sp->value[1].value0, 200);
    EXPECT_EQ(sp->value[1].value1, "world");
    EXPECT_EQ(sp->value[2].value0, 300);
    EXPECT_EQ(sp->value[2].value1, "aaa");
}

TEST(JSONMapDeserializer, deserializeInt32BoolUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[100]);
    EXPECT_TRUE(sp->value[200]);
}

TEST(JSONMapDeserializer, deserializeInt32Int32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 3000);
    EXPECT_EQ(sp->value[200], 2000);
}

TEST(JSONMapDeserializer, deserializeInt32Uint32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 2147483650);
    EXPECT_EQ(sp->value[200], 2147483649);
}

TEST(JSONMapDeserializer, deserializeInt32Int64UoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 4294967298L);
    EXPECT_EQ(sp->value[200], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeInt32Uint64UoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], 9223372036854775810UL);
    EXPECT_EQ(sp->value[200], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeInt32DoubleUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[100], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[200], 200.30);
}

TEST(JSONMapDeserializer, deserializeInt32StringUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100], "aaa");
    EXPECT_EQ(sp->value[200], "world");
}

TEST(JSONMapDeserializer, deserializeInt32ObjectUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100].value0, 3000);
    EXPECT_EQ(sp->value[100].value1, "ccc");
    EXPECT_EQ(sp->value[200].value0, 2000);
    EXPECT_EQ(sp->value[200].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeUint32BoolUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[2147483648]);
    EXPECT_TRUE(sp->value[2147483649]);
}

TEST(JSONMapDeserializer, deserializeUint32Int32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 3000);
    EXPECT_EQ(sp->value[2147483649], 2000);
}

struct ParseUint32Uint32UoMap {
    std::unordered_map<uint32_t, uint32_t> value;

    template<typename P>
    bool bind(P& p)
    {
        return p(value);
    }
};

TEST(JSONMapDeserializer, deserializeUint32Uint32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 2147483650);
    EXPECT_EQ(sp->value[2147483649], 2147483649);
}

TEST(JSONMapDeserializer, deserializeUint32Int64UoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 4294967298L);
    EXPECT_EQ(sp->value[2147483649], 4294967297L);
}

struct ParseUint32Uint64UoMap {
    std::unordered_map<uint32_t, uint64_t> value;

    template<typename P>
    bool bind(P& p)
    {
        return p(value);
    }
};

TEST(JSONMapDeserializer, deserializeUint32Uint64UoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], 9223372036854775810UL);
    EXPECT_EQ(sp->value[2147483649], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeUint32DoubleUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[2147483648], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[2147483649], 200.30);
}

TEST(JSONMapDeserializer, deserializeUint32StringUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648], "aaa");
    EXPECT_EQ(sp->value[2147483649], "world");
}

TEST(JSONMapDeserializer, deserializeUint32ObjectUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648].value0, 3000);
    EXPECT_EQ(sp->value[2147483648].value1, "ccc");
    EXPECT_EQ(sp->value[2147483649].value0, 2000);
    EXPECT_EQ(sp->value[2147483649].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeInt64BoolUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[4294967296L]);
    EXPECT_TRUE(sp->value[4294967297L]);
}

TEST(JSONMapDeserializer, deserializeInt64Int32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 3000);
    EXPECT_EQ(sp->value[4294967297], 2000);
}

TEST(JSONMapDeserializer, deserializeInt64Uint32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 2147483650);
    EXPECT_EQ(sp->value[4294967297], 2147483649);
}

TEST(JSONMapDeserializer, deserializeInt64Int64UoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 4294967298L);
    EXPECT_EQ(sp->value[4294967297], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeInt64Uint64UoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], 9223372036854775810UL);
    EXPECT_EQ(sp->value[4294967297], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeInt64DoubleUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[4294967296], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[4294967297], 200.30);
}

TEST(JSONMapDeserializer, deserializeInt64StringUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296], "aaa");
    EXPECT_EQ(sp->value[4294967297], "world");
}

TEST(JSONMapDeserializer, deserializeInt64ObjectUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296].value0, 3000);
    EXPECT_EQ(sp->value[4294967296].value1, "ccc");
    EXPECT_EQ(sp->value[4294967297].value0, 2000);
    EXPECT_EQ(sp->value[4294967297].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeUint64BoolUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value[9223372036854775808UL]);
    EXPECT_TRUE(sp->value[9223372036854775809UL]);
}

struct ParseUint64Int32UoMap {
    std::unordered_map<uint64_t, int32_t> value;

    template<typename P>
    bool bind(P& p)
    {
        return p(value);
    }
};

TEST(JSONMapDeserializer, deserializeUint64Int32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 3000);
    EXPECT_EQ(sp->value[9223372036854775809UL], 2000);
}

struct ParseUint64Uint32UoMap {
    std::unordered_map<uint64_t, uint32_t> value;

    template<typename P>
    bool bind(P& p)
    {
        return p(value);
    }
};

TEST(JSONMapDeserializer, deserializeUint64Uint32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 2147483650);
    EXPECT_EQ(sp->value[9223372036854775809UL], 2147483649);
}

TEST(JSONMapDeserializer, deserializeUint64Int64UoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 4294967298L);
    EXPECT_EQ(sp->value[9223372036854775809UL], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeUint64Uint64UoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], 9223372036854775810UL);
    EXPECT_EQ(sp->value[9223372036854775809UL], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeUint64DoubleUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775809UL], 200.30);
}

TEST(JSONMapDeserializer, deserializeUint64StringUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL], "aaa");
    EXPECT_EQ(sp->value[9223372036854775809UL], "world");
}

TEST(JSONMapDeserializer, deserializeUint64ObjectUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL].value0, 3000);
    EXPECT_EQ(sp->value[9223372036854775808UL].value1, "ccc");
    EXPECT_EQ(sp->value[9223372036854775809UL].value0, 2000);
    EXPECT_EQ(sp->value[9223372036854775809UL].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeStringBoolUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_FALSE(sp->value["k100"]);
    EXPECT_TRUE(sp->value["k200"]);
}

TEST(JSONMapDeserializer, deserializeStringInt32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"], 3000);
    EXPECT_EQ(sp->value["k200"], 2000);
}

TEST(JSONMapDeserializer, deserializeStringUint32UoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"], 2147483650);
    EXPECT_EQ(sp->value["k200"], 2147483649);
}

TEST(JSONMapDeserializer, deserializeStringInt64UoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"], 4294967298L);
    EXPECT_EQ(sp->value["k200"], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeStringUint64UoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"], 9223372036854775810UL);
    EXPECT_EQ(sp->value["k200"], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeStringDoubleUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value["k100"], 300.40);
    EXPECT_DOUBLE_EQ(sp->value["k200"], 200.30);
}

TEST(JSONMapDeserializer, deserializeStringStringUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"], "aaa");
    EXPECT_EQ(sp->value["k200"], "world");
}

TEST(JSONMapDeserializer, deserializeStringObjectUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"].value0, 3000);
    EXPECT_EQ(sp->value["k100"].value1, "ccc");
    EXPECT_EQ(sp->value["k200"].value0, 2000);
    EXPECT_EQ(sp->value["k200"].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeInt32BoolUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32Int32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32Uint32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32Int64UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32Uint64UoMultiMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32DoubleUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt32StringUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, std::string>& v) {
        EXPECT_TRUE(v.second == "hello" || v.second == "aaa");
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, std::string>& v) {
        EXPECT_TRUE(v.second == "world");
    });
}

TEST(JSONMapDeserializer, deserializeInt32ObjectUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<int32_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(100), 2);
    auto v1 = sp->value.equal_range(100);
    std::for_each(v1.first, v1.second, [&](std::pair<const int32_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == "aaa" || v.second.value1 == "ccc");
    });
    auto v2 = sp->value.equal_range(200);
    std::for_each(v2.first, v2.second, [&](std::pair<const int32_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == "bbb");
    });
}

TEST(JSONMapDeserializer, deserializeUint32BoolUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32Int32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32Uint32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32Int64UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32Uint64UoMultiMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32DoubleUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint32StringUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, std::string>& v) {
        EXPECT_TRUE(v.second == "hello" || v.second == "aaa");
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, std::string>& v) {
        EXPECT_TRUE(v.second == "world");
    });
}

TEST(JSONMapDeserializer, deserializeUint32ObjectUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint32_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(2147483648), 2);
    auto v1 = sp->value.equal_range(2147483648);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint32_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == "aaa" || v.second.value1 == "ccc");
    });
    auto v2 = sp->value.equal_range(2147483649);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint32_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == "bbb");
    });
}

TEST(JSONMapDeserializer, deserializeInt64BoolUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64Int32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64Uint32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64Int64UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64Uint64UoMultiMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64DoubleUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeInt64StringUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, std::string>& v) {
        EXPECT_TRUE(v.second == "hello" || v.second == "aaa");
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, std::string>& v) {
        EXPECT_TRUE(v.second == "world");
    });
}

TEST(JSONMapDeserializer, deserializeInt64ObjectUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<int64_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(4294967296), 2);
    auto v1 = sp->value.equal_range(4294967296);
    std::for_each(v1.first, v1.second, [&](std::pair<const int64_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == "aaa" || v.second.value1 == "ccc");
    });
    auto v2 = sp->value.equal_range(4294967297);
    std::for_each(v2.first, v2.second, [&](std::pair<const int64_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == "bbb");
    });
}

TEST(JSONMapDeserializer, deserializeUint64BoolUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64Int32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64Uint32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64Int64UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64Uint64UoMultiMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64DoubleUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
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

TEST(JSONMapDeserializer, deserializeUint64StringUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, std::string>& v) {
        EXPECT_TRUE(v.second == "hello" || v.second == "aaa");
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, std::string>& v) {
        EXPECT_TRUE(v.second == "world");
    });
}

TEST(JSONMapDeserializer, deserializeUint64ObjectUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<uint64_t, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count(9223372036854775808UL), 2);
    auto v1 = sp->value.equal_range(9223372036854775808UL);
    std::for_each(v1.first, v1.second, [&](std::pair<const uint64_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == "aaa" || v.second.value1 == "ccc");
    });
    auto v2 = sp->value.equal_range(9223372036854775809UL);
    std::for_each(v2.first, v2.second, [&](std::pair<const uint64_t, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == "bbb");
    });
}

TEST(JSONMapDeserializer, deserializeStringBoolUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, bool>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, bool>& v) {
        EXPECT_TRUE((v.second  == true)|| (v.second == false));
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, bool>& v) {
        EXPECT_TRUE(v.second == true);
    });
}

TEST(JSONMapDeserializer, deserializeStringInt32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, int32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, int32_t>& v) {
        EXPECT_TRUE((v.second  == 1000) || (v.second == 3000));
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, int32_t>& v) {
        EXPECT_TRUE(v.second == 2000);
    });
}

TEST(JSONMapDeserializer, deserializeStringUint32UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, uint32_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, uint32_t>& v) {
        EXPECT_TRUE((v.second  == 2147483648) || (v.second == 2147483650));
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, uint32_t>& v) {
        EXPECT_TRUE(v.second == 2147483649);
    });
}

TEST(JSONMapDeserializer, deserializeStringInt64UoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, int64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, int64_t>& v) {
        EXPECT_TRUE((v.second  == 4294967296) || (v.second == 4294967298));
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, int64_t>& v) {
        EXPECT_TRUE(v.second == 4294967297);
    });
}

TEST(JSONMapDeserializer, deserializeStringUint64UoMultiMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, uint64_t>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, uint64_t>& v) {
        EXPECT_TRUE((v.second  == 9223372036854775808UL) || (v.second == 9223372036854775810UL));
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, uint64_t>& v) {
        EXPECT_TRUE(v.second == 9223372036854775809UL);
    });
}

TEST(JSONMapDeserializer, deserializeStringDoubleUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, double>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, double>& v) {
        if (v.second > 300.0) {
            EXPECT_DOUBLE_EQ(v.second, 300.40);
        } else {
            EXPECT_DOUBLE_EQ(v.second, 100.20);
        }
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, double>& v) {
        EXPECT_DOUBLE_EQ(v.second, 200.30);
    });
}

TEST(JSONMapDeserializer, deserializeStringStringUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, std::string>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, std::string>& v) {
        EXPECT_TRUE(v.second == "hello" || v.second == "aaa");
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, std::string>& v) {
        EXPECT_TRUE(v.second == "world");
    });
}

TEST(JSONMapDeserializer, deserializeStringObjectUoMultiMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMultiMapObject<std::string, InnerObject>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value.count("k100"), 2);
    auto v1 = sp->value.equal_range("k100");
    std::for_each(v1.first, v1.second, [&](std::pair<const std::string, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 1000 || v.second.value0 == 3000);
        EXPECT_TRUE(v.second.value1 == "aaa" || v.second.value1 == "ccc");
    });
    auto v2 = sp->value.equal_range("k200");
    std::for_each(v2.first, v2.second, [&](std::pair<const std::string, InnerObject>& v) {
        EXPECT_TRUE(v.second.value0 == 2000);
        EXPECT_TRUE(v.second.value1 == "bbb");
    });
}

TEST(JSONMapDeserializer, deserializeInt32BoolArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":true,
                "200":true,
                "100":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[100][0]);
    EXPECT_FALSE(sp->value[100][1]);
    EXPECT_TRUE(sp->value[200][0]);
}

TEST(JSONMapDeserializer, deserializeInt32Int32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":1000,
                "200":2000,
                "100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 1000);
    EXPECT_EQ(sp->value[100][1], 3000);
    EXPECT_EQ(sp->value[200][0], 2000);
}

TEST(JSONMapDeserializer, deserializeInt32Uint32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":2147483648,
                "200":2147483649,
                "100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 2147483648);
    EXPECT_EQ(sp->value[100][1], 2147483650);
    EXPECT_EQ(sp->value[200][0], 2147483649);
}

TEST(JSONMapDeserializer, deserializeInt32Int64ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":4294967296,
                "200":4294967297,
                "100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 4294967296L);
    EXPECT_EQ(sp->value[100][1], 4294967298L);
    EXPECT_EQ(sp->value[200][0], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeInt32Uint64ArrayUoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "100":9223372036854775808,
                "200":9223372036854775809,
                "100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[100][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[200][0], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeInt32DoubleArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":100.20,
                "200":200.30,
                "100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[100][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[100][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[200][0], 200.30);
}

TEST(JSONMapDeserializer, deserializeInt32StringArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":"hello",
                "200":"world",
                "100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<std::string>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0], "hello");
    EXPECT_EQ(sp->value[100][1], "aaa");
    EXPECT_EQ(sp->value[200][0], "world");
}

TEST(JSONMapDeserializer, deserializeInt32ObjectArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "100":{"value0":1000,"value1":"aaa"},
                "200":{"value0":2000,"value1":"bbb"},
                "100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int32_t, std::vector<InnerObject>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[100][0].value0, 1000);
    EXPECT_EQ(sp->value[100][0].value1, "aaa");
    EXPECT_EQ(sp->value[100][1].value0, 3000);
    EXPECT_EQ(sp->value[100][1].value1, "ccc");
    EXPECT_EQ(sp->value[200][0].value0, 2000);
    EXPECT_EQ(sp->value[200][0].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeUint32BoolUoMapDeque)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":true,
                "2147483649":true,
                "2147483648":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[2147483648][0]);
    EXPECT_FALSE(sp->value[2147483648][1]);
    EXPECT_TRUE(sp->value[2147483649][0]);
}

TEST(JSONMapDeserializer, deserializeUint32Int32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":1000,
                "2147483649":2000,
                "2147483648":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 1000);
    EXPECT_EQ(sp->value[2147483648][1], 3000);
    EXPECT_EQ(sp->value[2147483649][0], 2000);
}

TEST(JSONMapDeserializer, deserializeUint32Uint32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":2147483648,
                "2147483649":2147483649,
                "2147483648":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 2147483648);
    EXPECT_EQ(sp->value[2147483648][1], 2147483650);
    EXPECT_EQ(sp->value[2147483649][0], 2147483649);
}

TEST(JSONMapDeserializer, deserializeUint32Int64ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":4294967296,
                "2147483649":4294967297,
                "2147483648":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 4294967296L);
    EXPECT_EQ(sp->value[2147483648][1], 4294967298L);
    EXPECT_EQ(sp->value[2147483649][0], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeUint32Uint64ArrayUoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "2147483648":9223372036854775808,
                "2147483649":9223372036854775809,
                "2147483648":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[2147483648][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[2147483649][0], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeUint32DoubleArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":100.20,
                "2147483649":200.30,
                "2147483648":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[2147483648][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[2147483648][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[2147483649][0], 200.30);
}

TEST(JSONMapDeserializer, deserializeUint32StringArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":"hello",
                "2147483649":"world",
                "2147483648":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<std::string>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0], "hello");
    EXPECT_EQ(sp->value[2147483648][1], "aaa");
    EXPECT_EQ(sp->value[2147483649][0], "world");
}

TEST(JSONMapDeserializer, deserializeUint32ObjectArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "2147483648":{"value0":1000,"value1":"aaa"},
                "2147483649":{"value0":2000,"value1":"bbb"},
                "2147483648":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint32_t, std::vector<InnerObject>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[2147483648][0].value0, 1000);
    EXPECT_EQ(sp->value[2147483648][0].value1, "aaa");
    EXPECT_EQ(sp->value[2147483648][1].value0, 3000);
    EXPECT_EQ(sp->value[2147483648][1].value1, "ccc");
    EXPECT_EQ(sp->value[2147483649][0].value0, 2000);
    EXPECT_EQ(sp->value[2147483649][0].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeInt64BoolUoMapDeque)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":true,
                "4294967297":true,
                "4294967296":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[4294967296L][0]);
    EXPECT_FALSE(sp->value[4294967296L][1]);
    EXPECT_TRUE(sp->value[4294967297L][0]);
}

TEST(JSONMapDeserializer, deserializeInt64Int32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":1000,
                "4294967297":2000,
                "4294967296":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 1000);
    EXPECT_EQ(sp->value[4294967296][1], 3000);
    EXPECT_EQ(sp->value[4294967297][0], 2000);
}

TEST(JSONMapDeserializer, deserializeInt64Uint32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":2147483648,
                "4294967297":2147483649,
                "4294967296":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 2147483648);
    EXPECT_EQ(sp->value[4294967296][1], 2147483650);
    EXPECT_EQ(sp->value[4294967297][0], 2147483649);
}

TEST(JSONMapDeserializer, deserializeInt64Int64ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":4294967296,
                "4294967297":4294967297,
                "4294967296":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 4294967296L);
    EXPECT_EQ(sp->value[4294967296][1], 4294967298L);
    EXPECT_EQ(sp->value[4294967297][0], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeInt64Uint64ArrayUoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "4294967296":9223372036854775808,
                "4294967297":9223372036854775809,
                "4294967296":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[4294967296][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[4294967297][0], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeInt64DoubleArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":100.20,
                "4294967297":200.30,
                "4294967296":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[4294967296][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[4294967296][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[4294967297][0], 200.30);
}

TEST(JSONMapDeserializer, deserializeInt64StringArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":"hello",
                "4294967297":"world",
                "4294967296":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<std::string>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0], "hello");
    EXPECT_EQ(sp->value[4294967296][1], "aaa");
    EXPECT_EQ(sp->value[4294967297][0], "world");
}

TEST(JSONMapDeserializer, deserializeInt64ObjectArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "4294967296":{"value0":1000,"value1":"aaa"},
                "4294967297":{"value0":2000,"value1":"bbb"},
                "4294967296":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<int64_t, std::vector<InnerObject>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[4294967296][0].value0, 1000);
    EXPECT_EQ(sp->value[4294967296][0].value1, "aaa");
    EXPECT_EQ(sp->value[4294967296][1].value0, 3000);
    EXPECT_EQ(sp->value[4294967296][1].value1, "ccc");
    EXPECT_EQ(sp->value[4294967297][0].value0, 2000);
    EXPECT_EQ(sp->value[4294967297][0].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeUint64BoolUoMapDeque)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":true,
                "9223372036854775809":true,
                "9223372036854775808":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value[9223372036854775808UL][0]);
    EXPECT_FALSE(sp->value[9223372036854775808UL][1]);
    EXPECT_TRUE(sp->value[9223372036854775809UL][0]);
}

TEST(JSONMapDeserializer, deserializeUint64Int32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":1000,
                "9223372036854775809":2000,
                "9223372036854775808":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 1000);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 3000);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 2000);
}

TEST(JSONMapDeserializer, deserializeUint64Uint32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":2147483648,
                "9223372036854775809":2147483649,
                "9223372036854775808":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 2147483648);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 2147483650);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 2147483649);
}

TEST(JSONMapDeserializer, deserializeUint64Int64ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":4294967296,
                "9223372036854775809":4294967297,
                "9223372036854775808":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 4294967296L);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 4294967298L);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeUint64Uint64ArrayUoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":9223372036854775808,
                "9223372036854775809":9223372036854775809,
                "9223372036854775808":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value[9223372036854775808UL][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value[9223372036854775809UL][0], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeUint64DoubleArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":100.20,
                "9223372036854775809":200.30,
                "9223372036854775808":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775808UL][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value[9223372036854775809UL][0], 200.30);
}

TEST(JSONMapDeserializer, deserializeUint64StringArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":"hello",
                "9223372036854775809":"world",
                "9223372036854775808":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<std::string>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0], "hello");
    EXPECT_EQ(sp->value[9223372036854775808UL][1], "aaa");
    EXPECT_EQ(sp->value[9223372036854775809UL][0], "world");
}

TEST(JSONMapDeserializer, deserializeUint64ObjectArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "9223372036854775808":{"value0":1000,"value1":"aaa"},
                "9223372036854775809":{"value0":2000,"value1":"bbb"},
                "9223372036854775808":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<uint64_t, std::vector<InnerObject>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value[9223372036854775808UL][0].value0, 1000);
    EXPECT_EQ(sp->value[9223372036854775808UL][0].value1, "aaa");
    EXPECT_EQ(sp->value[9223372036854775808UL][1].value0, 3000);
    EXPECT_EQ(sp->value[9223372036854775808UL][1].value1, "ccc");
    EXPECT_EQ(sp->value[9223372036854775809UL][0].value0, 2000);
    EXPECT_EQ(sp->value[9223372036854775809UL][0].value1, "bbb");
}

TEST(JSONMapDeserializer, deserializeStringBoolUoMapDeque)
{
    const char* json = R"(
        {
            "value":{
                "k100":true,
                "k200":true,
                "k100":false
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::deque<bool>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_TRUE(sp->value["k100"][0]);
    EXPECT_FALSE(sp->value["k100"][1]);
    EXPECT_TRUE(sp->value["k200"][0]);
}


TEST(JSONMapDeserializer, deserializeStringInt32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":1000,
                "k200":2000,
                "k100":3000
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<int32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0], 1000);
    EXPECT_EQ(sp->value["k100"][1], 3000);
    EXPECT_EQ(sp->value["k200"][0], 2000);
}

TEST(JSONMapDeserializer, deserializeStringUint32ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":2147483648,
                "k200":2147483649,
                "k100":2147483650
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<uint32_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0], 2147483648);
    EXPECT_EQ(sp->value["k100"][1], 2147483650);
    EXPECT_EQ(sp->value["k200"][0], 2147483649);
}

TEST(JSONMapDeserializer, deserializeStringInt64ArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":4294967296,
                "k200":4294967297,
                "k100":4294967298
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<int64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0], 4294967296L);
    EXPECT_EQ(sp->value["k100"][1], 4294967298L);
    EXPECT_EQ(sp->value["k200"][0], 4294967297L);
}

TEST(JSONMapDeserializer, deserializeStringUint64ArrayUoMap)
{
    // 0x8000000000000000 = 9223372036854775808
    const char* json = R"(
        {
            "value":{
                "k100":9223372036854775808,
                "k200":9223372036854775809,
                "k100":9223372036854775810
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<uint64_t>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0], 9223372036854775808UL);
    EXPECT_EQ(sp->value["k100"][1], 9223372036854775810UL);
    EXPECT_EQ(sp->value["k200"][0], 9223372036854775809UL);
}

TEST(JSONMapDeserializer, deserializeStringDoubleArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":100.20,
                "k200":200.30,
                "k100":300.40
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<double>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_DOUBLE_EQ(sp->value["k100"][0], 100.20);
    EXPECT_DOUBLE_EQ(sp->value["k100"][1], 300.40);
    EXPECT_DOUBLE_EQ(sp->value["k200"][0], 200.30);
}

TEST(JSONMapDeserializer, deserializeStringStringArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":"hello",
                "k200":"world",
                "k100":"aaa"
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<std::string>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0], "hello");
    EXPECT_EQ(sp->value["k100"][1], "aaa");
    EXPECT_EQ(sp->value["k200"][0], "world");
}

TEST(JSONMapDeserializer, deserializeStringObjectArrayUoMap)
{
    const char* json = R"(
        {
            "value":{
                "k100":{"value0":1000,"value1":"aaa"},
                "k200":{"value0":2000,"value1":"bbb"},
                "k100":{"value0":3000,"value1":"ccc"}
            }
        }
    )";
    cppmap::JSONMap parser;
    auto sp = parser.deserialize<UoMapObject<std::string, std::vector<InnerObject>>>(json);
    ASSERT_TRUE(sp);

    EXPECT_EQ(sp->value["k100"][0].value0, 1000);
    EXPECT_EQ(sp->value["k100"][0].value1, "aaa");
    EXPECT_EQ(sp->value["k100"][1].value0, 3000);
    EXPECT_EQ(sp->value["k100"][1].value1, "ccc");
    EXPECT_EQ(sp->value["k200"][0].value0, 2000);
    EXPECT_EQ(sp->value["k200"][0].value1, "bbb");
}

// ----------------------------------------------------------------------------
// Serialize Test
// ----------------------------------------------------------------------------
TEST(JSONMapSerializer, serializeBool)
{
    Object<bool> obj;
    obj.value = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": false
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32)
{
    Object<int32_t> obj;
    obj.value = 0x80000000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": -2147483648
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32)
{
    Object<uint32_t> obj;
    obj.value = 0x80000000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": 2147483648
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64)
{
    Object<int64_t> obj;
    obj.value = 0x8000000000000000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": -9223372036854775808
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64)
{
    Object<uint64_t> obj;
    obj.value = 0x8000000000000000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": 9223372036854775808
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeDouble)
{
    Object<double> obj;
    obj.value = 100.245;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": 100.245
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeString)
{
    Object<std::string> obj;
    obj.value = "hello";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": "hello"
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeObject)
{
    Object<InnerObject> obj;
    obj.value.value0 = 300;
    obj.value.value1 = "world";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "value0": 300,
        "value1": "world"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeBoolArray)
{
    BoolArrayObject obj;
    obj.value.push_back(true);
    obj.value.push_back(false);
    obj.value.push_back(true);
    obj.value.push_back(false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        true,
        false,
        true,
        false
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Array)
{
    ArrayObject<int32_t> obj;
    obj.value.push_back(100);
    obj.value.push_back(200);
    obj.value.push_back(300);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        100,
        200,
        300
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Array)
{
    ArrayObject<uint32_t> obj;
    obj.value.push_back(400);
    obj.value.push_back(500);
    obj.value.push_back(600);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        400,
        500,
        600
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Array)
{
    ArrayObject<int64_t> obj;
    obj.value.push_back(100);
    obj.value.push_back(200);
    obj.value.push_back(300);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        100,
        200,
        300
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Array)
{
    ArrayObject<uint64_t> obj;
    obj.value.push_back(400);
    obj.value.push_back(500);
    obj.value.push_back(600);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        400,
        500,
        600
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeDoubleArray)
{
    ArrayObject<double> obj;
    obj.value.push_back(100.20);
    obj.value.push_back(200.30);
    obj.value.push_back(300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        100.2,
        200.3,
        300.4
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringArray)
{
    ArrayObject<std::string> obj;
    obj.value.push_back("hello");
    obj.value.push_back("world");
    obj.value.push_back("aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": [
        "hello",
        "world",
        "aaa"
    ]
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeObjectArray)
{
    ArrayObject<InnerObject> obj;
    obj.value.push_back({ 100, "hello" });
    obj.value.push_back({ 200, "world" });
    obj.value.push_back({ 300, "aaa" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeInt32BoolUoMap)
{
    UoMapObject<int32_t, bool> obj;
    obj.value[100] = true;
    obj.value[200] = true;
    obj.value[100] = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": true,
        "100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int32UoMap)
{
    UoMapObject<int32_t, int32_t> obj;
    obj.value[100] = 1000;
    obj.value[200] = 2000;
    obj.value[100] = 3000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 2000,
        "100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint32UoMap)
{
    UoMapObject<int32_t, uint32_t> obj;
    obj.value[100] = 2147483648U;
    obj.value[200] = 2147483649U;
    obj.value[100] = 2147483650U;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 2147483649,
        "100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int64UoMap)
{
    UoMapObject<int32_t, int64_t> obj;
    obj.value[100] = 4294967296LL;
    obj.value[200] = 4294967297LL;
    obj.value[100] = 4294967298LL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 4294967297,
        "100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint64UoMap)
{
    UoMapObject<int32_t, uint64_t> obj;
    obj.value[100] = 9223372036854775808ULL;
    obj.value[200] = 9223372036854775809ULL;
    obj.value[100] = 9223372036854775810ULL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32DoubleUoMap)
{
    UoMapObject<int32_t, double> obj;
    obj.value[100] = 100.20;
    obj.value[200] = 200.30;
    obj.value[100] = 300.40;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 200.3,
        "100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32StringUoMap)
{
    UoMapObject<int32_t, std::string> obj;
    obj.value[100] = "hello";
    obj.value[200] = "world";
    obj.value[100] = "aaa";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": "world",
        "100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32ObjectUoMap)
{
    UoMapObject<int32_t, InnerObject> obj;
    obj.value[100] = { 1000, "aaa" };
    obj.value[200] = { 2000, "bbb" };
    obj.value[100] = { 3000, "ccc" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeUint32BoolUoMap)
{
    UoMapObject<uint32_t, bool> obj;
    obj.value[2147483648] = true;
    obj.value[2147483649] = true;
    obj.value[2147483648] = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": true,
        "2147483648": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int32UoMap)
{
    UoMapObject<uint32_t, int32_t> obj;
    obj.value[2147483648] = 1000;
    obj.value[2147483649] = 2000;
    obj.value[2147483648] = 3000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 2000,
        "2147483648": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint32UoMap)
{
    UoMapObject<uint32_t, uint32_t> obj;
    obj.value[2147483648] = 2147483648U;
    obj.value[2147483649] = 2147483649U;
    obj.value[2147483648] = 2147483650U;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int64UoMap)
{
    UoMapObject<uint32_t, int64_t> obj;
    obj.value[2147483648] = 4294967296LL;
    obj.value[2147483649] = 4294967297LL;
    obj.value[2147483648] = 4294967298LL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint64UoMap)
{
    UoMapObject<uint32_t, uint64_t> obj;
    obj.value[2147483648] = 9223372036854775808ULL;
    obj.value[2147483649] = 9223372036854775809ULL;
    obj.value[2147483648] = 9223372036854775810ULL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32DoubleUoMap)
{
    UoMapObject<uint32_t, double> obj;
    obj.value[2147483648] = 100.20;
    obj.value[2147483649] = 200.30;
    obj.value[2147483648] = 300.40;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32StringUoMap)
{
    UoMapObject<uint32_t, std::string> obj;
    obj.value[2147483648] = "hello";
    obj.value[2147483649] = "world";
    obj.value[2147483648] = "aaa";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": "world",
        "2147483648": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32ObjectUoMap)
{
    UoMapObject<uint32_t, InnerObject> obj;
    obj.value[2147483648] = { 1000, "aaa" };
    obj.value[2147483649] = { 2000, "bbb" };
    obj.value[2147483648] = { 3000, "ccc" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeInt64BoolUoMap)
{
    UoMapObject<int64_t, bool> obj;
    obj.value[4294967296LL] = true;
    obj.value[4294967297LL] = true;
    obj.value[4294967296LL] = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": true,
        "4294967296": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int32UoMap)
{
    UoMapObject<int64_t, int32_t> obj;
    obj.value[4294967296LL] = 1000;
    obj.value[4294967297LL] = 2000;
    obj.value[4294967296LL] = 3000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 2000,
        "4294967296": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint32UoMap)
{
    UoMapObject<int64_t, uint32_t> obj;
    obj.value[4294967296LL] = 2147483648U;
    obj.value[4294967297LL] = 2147483649U;
    obj.value[4294967296LL] = 2147483650U;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int64UoMap)
{
    UoMapObject<int64_t, int64_t> obj;
    obj.value[4294967296LL] = 4294967296LL;
    obj.value[4294967297LL] = 4294967297LL;
    obj.value[4294967296LL] = 4294967298LL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint64UoMap)
{
    UoMapObject<int64_t, uint64_t> obj;
    obj.value[4294967296LL] = 9223372036854775808ULL;
    obj.value[4294967297LL] = 9223372036854775809ULL;
    obj.value[4294967296LL] = 9223372036854775810ULL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64DoubleUoMap)
{
    UoMapObject<int64_t, double> obj;
    obj.value[4294967296LL] = 100.20;
    obj.value[4294967297LL] = 200.30;
    obj.value[4294967296LL] = 300.40;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64StringUoMap)
{
    UoMapObject<int64_t, std::string> obj;
    obj.value[4294967296LL] = "hello";
    obj.value[4294967297LL] = "world";
    obj.value[4294967296LL] = "aaa";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": "world",
        "4294967296": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64ObjectUoMap)
{
    UoMapObject<int64_t, InnerObject> obj;
    obj.value[4294967296LL] = { 1000, "aaa" };
    obj.value[4294967297LL] = { 2000, "bbb" };
    obj.value[4294967296LL] = { 3000, "ccc" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeUint64BoolUoMap)
{
    UoMapObject<uint64_t, bool> obj;
    obj.value[9223372036854775808ULL] = true;
    obj.value[9223372036854775809ULL] = true;
    obj.value[9223372036854775808ULL] = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int32UoMap)
{
    UoMapObject<uint64_t, int32_t> obj;
    obj.value[9223372036854775808ULL] = 1000;
    obj.value[9223372036854775809ULL] = 2000;
    obj.value[9223372036854775808ULL] = 3000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint32UoMap)
{
    UoMapObject<uint64_t, uint32_t> obj;
    obj.value[9223372036854775808ULL] = 2147483648U;
    obj.value[9223372036854775809ULL] = 2147483649U;
    obj.value[9223372036854775808ULL] = 2147483650U;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int64UoMap)
{
    UoMapObject<uint64_t, int64_t> obj;
    obj.value[9223372036854775808ULL] = 4294967296LL;
    obj.value[9223372036854775809ULL] = 4294967297LL;
    obj.value[9223372036854775808ULL] = 4294967298LL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint64UoMap)
{
    UoMapObject<uint64_t, uint64_t> obj;
    obj.value[9223372036854775808ULL] = 9223372036854775808ULL;
    obj.value[9223372036854775809ULL] = 9223372036854775809ULL;
    obj.value[9223372036854775808ULL] = 9223372036854775810ULL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64DoubleUoMap)
{
    UoMapObject<uint64_t, double> obj;
    obj.value[9223372036854775808ULL] = 100.20;
    obj.value[9223372036854775809ULL] = 200.30;
    obj.value[9223372036854775808ULL] = 300.40;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64StringUoMap)
{
    UoMapObject<uint64_t, std::string> obj;
    obj.value[9223372036854775808ULL] = "hello";
    obj.value[9223372036854775809ULL] = "world";
    obj.value[9223372036854775808ULL] = "aaa";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64ObjectUoMap)
{
    UoMapObject<uint64_t, InnerObject> obj;
    obj.value[9223372036854775808ULL] = { 1000, "aaa" };
    obj.value[9223372036854775809ULL] = { 2000, "bbb" };
    obj.value[9223372036854775808ULL] = { 3000, "ccc" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeStringBoolUoMap)
{
    UoMapObject<std::string, bool> obj;
    obj.value["k100"] = true;
    obj.value["k200"] = true;
    obj.value["k100"] = false;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": true,
        "k100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt32UoMap)
{
    UoMapObject<std::string, int32_t> obj;
    obj.value["k100"] = 1000;
    obj.value["k200"] = 2000;
    obj.value["k100"] = 3000;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 2000,
        "k100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint32UoMap)
{
    UoMapObject<std::string, uint32_t> obj;
    obj.value["k100"] = 2147483648U;
    obj.value["k200"] = 2147483649U;
    obj.value["k100"] = 2147483650U;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt64UoMap)
{
    UoMapObject<std::string, int64_t> obj;
    obj.value["k100"] = 4294967296LL;
    obj.value["k200"] = 4294967297LL;
    obj.value["k100"] = 4294967298LL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint64UoMap)
{
    UoMapObject<std::string, uint64_t> obj;
    obj.value["k100"] = 9223372036854775808ULL;
    obj.value["k200"] = 9223372036854775809ULL;
    obj.value["k100"] = 9223372036854775810ULL;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringDoubleUoMap)
{
    UoMapObject<std::string, double> obj;
    obj.value["k100"] = 100.20;
    obj.value["k200"] = 200.30;
    obj.value["k100"] = 300.40;

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 200.3,
        "k100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringStringUoMap)
{
    UoMapObject<std::string, std::string> obj;
    obj.value["k100"] = "hello";
    obj.value["k200"] = "world";
    obj.value["k100"] = "aaa";

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": "world",
        "k100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringObjectUoMap)
{
    UoMapObject<std::string, InnerObject> obj;
    obj.value["k100"] = { 1000, "aaa" };
    obj.value["k200"] = { 2000, "bbb" };
    obj.value["k100"] = { 3000, "ccc" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeInt32BoolUoMultiMap)
{
    UoMultiMapObject<int32_t, bool> obj;
    obj.value.emplace(100, true);
    obj.value.emplace(200, true);
    obj.value.emplace(100, false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": true,
        "100": true,
        "100": false
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": true,
        "100": false,
        "100": true
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": true,
        "100": false,
        "200": true
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": false,
        "100": true,
        "200": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Int32UoMultiMap)
{
    UoMultiMapObject<int32_t, int32_t> obj;
    obj.value.emplace(100, 1000);
    obj.value.emplace(200, 2000);
    obj.value.emplace(100, 3000);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": 2000,
        "100": 1000,
        "100": 3000
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": 2000,
        "100": 3000,
        "100": 1000
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": 1000,
        "100": 3000,
        "200": 2000
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": 3000,
        "100": 1000,
        "200": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Uint32UoMultiMap)
{
    UoMultiMapObject<int32_t, uint32_t> obj;
    obj.value.emplace(100, 2147483648U);
    obj.value.emplace(200, 2147483649U);
    obj.value.emplace(100, 2147483650U);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": 2147483649,
        "100": 2147483648,
        "100": 2147483650
    }
})";
    std::string expect2 = R"({
    "value": {
        "200": 2147483649,
        "100": 2147483650,
        "100": 2147483648
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": 2147483648,
        "100": 2147483650,
        "200": 2147483649
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": 2147483650,
        "100": 2147483648,
        "200": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Int64UoMultiMap)
{
    UoMultiMapObject<int32_t, int64_t> obj;
    obj.value.emplace(100, 4294967296LL);
    obj.value.emplace(200, 4294967297LL);
    obj.value.emplace(100, 4294967298LL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": 4294967297,
        "100": 4294967296,
        "100": 4294967298
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": 4294967297,
        "100": 4294967298,
        "100": 4294967296
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": 4294967296,
        "100": 4294967298,
        "200": 4294967297
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": 4294967298,
        "100": 4294967296,
        "200": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32Uint64UoMultiMap)
{
    UoMultiMapObject<int32_t, uint64_t> obj;
    obj.value.emplace(100, 9223372036854775808ULL);
    obj.value.emplace(200, 9223372036854775809ULL);
    obj.value.emplace(100, 9223372036854775810ULL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775808,
        "100": 9223372036854775810
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775810,
        "100": 9223372036854775808
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": 9223372036854775808,
        "100": 9223372036854775810,
        "200": 9223372036854775809
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": 9223372036854775810,
        "100": 9223372036854775808,
        "200": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32DoubleUoMultiMap)
{
    UoMultiMapObject<int32_t, double> obj;
    obj.value.emplace(100, 100.20);
    obj.value.emplace(200, 200.30);
    obj.value.emplace(100, 300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": 200.3,
        "100": 100.2,
        "100": 300.4
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": 200.3,
        "100": 300.4,
        "100": 100.2
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": 100.2,
        "100": 300.4,
        "200": 200.3
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": 300.4,
        "100": 100.2,
        "200": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32StringUoMultiMap)
{
    UoMultiMapObject<int32_t, std::string> obj;
    obj.value.emplace(100, "hello");
    obj.value.emplace(200, "world");
    obj.value.emplace(100, "aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "200": "world",
        "100": "hello",
        "100": "aaa"
    }
})";

    std::string expect2 = R"({
    "value": {
        "200": "world",
        "100": "aaa",
        "100": "hello"
    }
})";

    std::string expect3 = R"({
    "value": {
        "100": "hello",
        "100": "aaa",
        "200": "world"
    }
})";

    std::string expect4 = R"({
    "value": {
        "100": "aaa",
        "100": "hello",
        "200": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt32ObjectUoMultiMap)
{
    UoMultiMapObject<int32_t, InnerObject> obj;
    obj.value.emplace(100, InnerObject{ 1000, "aaa" });
    obj.value.emplace(200, InnerObject{ 2000, "bbb" });
    obj.value.emplace(100, InnerObject{ 3000, "ccc" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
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

    std::string expect2 = R"({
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

    std::string expect3 = R"({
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

    std::string expect4 = R"({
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

TEST(JSONMapSerializer, serializeUint32BoolUoMultiMap)
{
    UoMultiMapObject<uint32_t, bool> obj;
    obj.value.emplace(2147483648, true);
    obj.value.emplace(2147483649, true);
    obj.value.emplace(2147483648, false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": true,
        "2147483648": true,
        "2147483648": false
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": true,
        "2147483648": false,
        "2147483648": true
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": true,
        "2147483648": false,
        "2147483649": true
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": false,
        "2147483648": true,
        "2147483649": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Int32UoMultiMap)
{
    UoMultiMapObject<uint32_t, int32_t> obj;
    obj.value.emplace(2147483648, 1000);
    obj.value.emplace(2147483649, 2000);
    obj.value.emplace(2147483648, 3000);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": 2000,
        "2147483648": 1000,
        "2147483648": 3000
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": 2000,
        "2147483648": 3000,
        "2147483648": 1000
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": 1000,
        "2147483648": 3000,
        "2147483649": 2000
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": 3000,
        "2147483648": 1000,
        "2147483649": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Uint32UoMultiMap)
{
    UoMultiMapObject<uint32_t, uint32_t> obj;
    obj.value.emplace(2147483648, 2147483648U);
    obj.value.emplace(2147483649, 2147483649U);
    obj.value.emplace(2147483648, 2147483650U);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483648,
        "2147483648": 2147483650
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483650,
        "2147483648": 2147483648
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": 2147483648,
        "2147483648": 2147483650,
        "2147483649": 2147483649
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": 2147483650,
        "2147483648": 2147483648,
        "2147483649": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Int64UoMultiMap)
{
    UoMultiMapObject<uint32_t, int64_t> obj;
    obj.value.emplace(2147483648, 4294967296LL);
    obj.value.emplace(2147483649, 4294967297LL);
    obj.value.emplace(2147483648, 4294967298LL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967296,
        "2147483648": 4294967298
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967298,
        "2147483648": 4294967296
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": 4294967296,
        "2147483648": 4294967298,
        "2147483649": 4294967297
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": 4294967298,
        "2147483648": 4294967296,
        "2147483649": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32Uint64UoMultiMap)
{
    UoMultiMapObject<uint32_t, uint64_t> obj;
    obj.value.emplace(2147483648, 9223372036854775808ULL);
    obj.value.emplace(2147483649, 9223372036854775809ULL);
    obj.value.emplace(2147483648, 9223372036854775810ULL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775810,
        "2147483648": 9223372036854775808
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810,
        "2147483649": 9223372036854775809
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": 9223372036854775810,
        "2147483648": 9223372036854775808,
        "2147483649": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32DoubleUoMultiMap)
{
    UoMultiMapObject<uint32_t, double> obj;
    obj.value.emplace(2147483648, 100.20);
    obj.value.emplace(2147483649, 200.30);
    obj.value.emplace(2147483648, 300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 100.2,
        "2147483648": 300.4
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 300.4,
        "2147483648": 100.2
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": 100.2,
        "2147483648": 300.4,
        "2147483649": 200.3
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": 300.4,
        "2147483648": 100.2,
        "2147483649": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32StringUoMultiMap)
{
    UoMultiMapObject<uint32_t, std::string> obj;
    obj.value.emplace(2147483648, "hello");
    obj.value.emplace(2147483649, "world");
    obj.value.emplace(2147483648, "aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "2147483649": "world",
        "2147483648": "hello",
        "2147483648": "aaa"
    }
})";

    std::string expect2 = R"({
    "value": {
        "2147483649": "world",
        "2147483648": "aaa",
        "2147483648": "hello"
    }
})";

    std::string expect3 = R"({
    "value": {
        "2147483648": "hello",
        "2147483648": "aaa",
        "2147483649": "world"
    }
})";

    std::string expect4 = R"({
    "value": {
        "2147483648": "aaa",
        "2147483648": "hello",
        "2147483649": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint32ObjectUoMultiMap)
{
    UoMultiMapObject<uint32_t, InnerObject> obj;
    obj.value.emplace(2147483648, InnerObject{ 1000, "aaa" });
    obj.value.emplace(2147483649, InnerObject{ 2000, "bbb" });
    obj.value.emplace(2147483648, InnerObject{ 3000, "ccc" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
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

    std::string expect2 = R"({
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

    std::string expect3 = R"({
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

    std::string expect4 = R"({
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

TEST(JSONMapSerializer, serializeInt64BoolUoMultiMap)
{
    UoMultiMapObject<int64_t, bool> obj;
    obj.value.emplace(4294967296LL, true);
    obj.value.emplace(4294967297LL, true);
    obj.value.emplace(4294967296LL, false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": true,
        "4294967296": true,
        "4294967296": false
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": true,
        "4294967296": false,
        "4294967296": true
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": true,
        "4294967296": false,
        "4294967297": true
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": false,
        "4294967296": true,
        "4294967297": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Int32UoMultiMap)
{
    UoMultiMapObject<int64_t, int32_t> obj;
    obj.value.emplace(4294967296LL, 1000);
    obj.value.emplace(4294967297LL, 2000);
    obj.value.emplace(4294967296LL, 3000);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": 2000,
        "4294967296": 1000,
        "4294967296": 3000
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": 2000,
        "4294967296": 3000,
        "4294967296": 1000
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": 1000,
        "4294967296": 3000,
        "4294967297": 2000
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": 3000,
        "4294967296": 1000,
        "4294967297": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Uint32UoMultiMap)
{
    UoMultiMapObject<int64_t, uint32_t> obj;
    obj.value.emplace(4294967296LL, 2147483648U);
    obj.value.emplace(4294967297LL, 2147483649U);
    obj.value.emplace(4294967296LL, 2147483650U);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483648,
        "4294967296": 2147483650
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483650,
        "4294967296": 2147483648
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": 2147483648,
        "4294967296": 2147483650,
        "4294967297": 2147483649
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": 2147483650,
        "4294967296": 2147483648,
        "4294967297": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Int64UoMultiMap)
{
    UoMultiMapObject<int64_t, int64_t> obj;
    obj.value.emplace(4294967296LL, 4294967296LL);
    obj.value.emplace(4294967297LL, 4294967297LL);
    obj.value.emplace(4294967296LL, 4294967298LL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967296,
        "4294967296": 4294967298
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967298,
        "4294967296": 4294967296
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": 4294967296,
        "4294967296": 4294967298,
        "4294967297": 4294967297
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": 4294967298,
        "4294967296": 4294967296,
        "4294967297": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64Uint64UoMultiMap)
{
    UoMultiMapObject<int64_t, uint64_t> obj;
    obj.value.emplace(4294967296LL, 9223372036854775808ULL);
    obj.value.emplace(4294967297LL, 9223372036854775809ULL);
    obj.value.emplace(4294967296LL, 9223372036854775810ULL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775810,
        "4294967296": 9223372036854775808
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810,
        "4294967297": 9223372036854775809
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": 9223372036854775810,
        "4294967296": 9223372036854775808,
        "4294967297": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64DoubleUoMultiMap)
{
    UoMultiMapObject<int64_t, double> obj;
    obj.value.emplace(4294967296LL, 100.20);
    obj.value.emplace(4294967297LL, 200.30);
    obj.value.emplace(4294967296LL, 300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 100.2,
        "4294967296": 300.4
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 300.4,
        "4294967296": 100.2
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": 100.2,
        "4294967296": 300.4,
        "4294967297": 200.3
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": 300.4,
        "4294967296": 100.2,
        "4294967297": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64StringUoMultiMap)
{
    UoMultiMapObject<int64_t, std::string> obj;
    obj.value.emplace(4294967296LL, "hello");
    obj.value.emplace(4294967297LL, "world");
    obj.value.emplace(4294967296LL, "aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "4294967297": "world",
        "4294967296": "hello",
        "4294967296": "aaa"
    }
})";

    std::string expect2 = R"({
    "value": {
        "4294967297": "world",
        "4294967296": "aaa",
        "4294967296": "hello"
    }
})";

    std::string expect3 = R"({
    "value": {
        "4294967296": "hello",
        "4294967296": "aaa",
        "4294967297": "world"
    }
})";

    std::string expect4 = R"({
    "value": {
        "4294967296": "aaa",
        "4294967296": "hello",
        "4294967297": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeInt64ObjectUoMultiMap)
{
    UoMultiMapObject<int64_t, InnerObject> obj;
    obj.value.emplace(4294967296LL, InnerObject{ 1000, "aaa" });
    obj.value.emplace(4294967297LL, InnerObject{ 2000, "bbb" });
    obj.value.emplace(4294967296LL, InnerObject{ 3000, "ccc" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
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

    std::string expect2 = R"({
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

    std::string expect3 = R"({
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

    std::string expect4 = R"({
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

TEST(JSONMapSerializer, serializeUint64BoolUoMultiMap)
{
    UoMultiMapObject<uint64_t, bool> obj;
    obj.value.emplace(9223372036854775808ULL, true);
    obj.value.emplace(9223372036854775809ULL, true);
    obj.value.emplace(9223372036854775808ULL, false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": true,
        "9223372036854775808": false
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": false,
        "9223372036854775808": true
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": true,
        "9223372036854775808": false,
        "9223372036854775809": true
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": false,
        "9223372036854775808": true,
        "9223372036854775809": true
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Int32UoMultiMap)
{
    UoMultiMapObject<uint64_t, int32_t> obj;
    obj.value.emplace(9223372036854775808ULL, 1000);
    obj.value.emplace(9223372036854775809ULL, 2000);
    obj.value.emplace(9223372036854775808ULL, 3000);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 1000,
        "9223372036854775808": 3000
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 3000,
        "9223372036854775808": 1000
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": 1000,
        "9223372036854775808": 3000,
        "9223372036854775809": 2000
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": 3000,
        "9223372036854775808": 1000,
        "9223372036854775809": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Uint32UoMultiMap)
{
    UoMultiMapObject<uint64_t, uint32_t> obj;
    obj.value.emplace(9223372036854775808ULL, 2147483648U);
    obj.value.emplace(9223372036854775809ULL, 2147483649U);
    obj.value.emplace(9223372036854775808ULL, 2147483650U);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483650,
        "9223372036854775808": 2147483648
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650,
        "9223372036854775809": 2147483649
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": 2147483650,
        "9223372036854775808": 2147483648,
        "9223372036854775809": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Int64UoMultiMap)
{
    UoMultiMapObject<uint64_t, int64_t> obj;
    obj.value.emplace(9223372036854775808ULL, 4294967296LL);
    obj.value.emplace(9223372036854775809ULL, 4294967297LL);
    obj.value.emplace(9223372036854775808ULL, 4294967298LL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967298,
        "9223372036854775808": 4294967296
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298,
        "9223372036854775809": 4294967297
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": 4294967298,
        "9223372036854775808": 4294967296,
        "9223372036854775809": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64Uint64UoMultiMap)
{
    UoMultiMapObject<uint64_t, uint64_t> obj;
    obj.value.emplace(9223372036854775808ULL, 9223372036854775808ULL);
    obj.value.emplace(9223372036854775809ULL, 9223372036854775809ULL);
    obj.value.emplace(9223372036854775808ULL, 9223372036854775810ULL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775810,
        "9223372036854775808": 9223372036854775808
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810,
        "9223372036854775809": 9223372036854775809
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": 9223372036854775810,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775809": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64DoubleUoMultiMap)
{
    UoMultiMapObject<uint64_t, double> obj;
    obj.value.emplace(9223372036854775808ULL, 100.20);
    obj.value.emplace(9223372036854775809ULL, 200.30);
    obj.value.emplace(9223372036854775808ULL, 300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 300.4,
        "9223372036854775808": 100.2
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4,
        "9223372036854775809": 200.3
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": 300.4,
        "9223372036854775808": 100.2,
        "9223372036854775809": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64StringUoMultiMap)
{
    UoMultiMapObject<uint64_t, std::string> obj;
    obj.value.emplace(9223372036854775808ULL, "hello");
    obj.value.emplace(9223372036854775809ULL, "world");
    obj.value.emplace(9223372036854775808ULL, "aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa"
    }
})";

    std::string expect2 = R"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "aaa",
        "9223372036854775808": "hello"
    }
})";

    std::string expect3 = R"({
    "value": {
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa",
        "9223372036854775809": "world"
    }
})";

    std::string expect4 = R"({
    "value": {
        "9223372036854775808": "aaa",
        "9223372036854775808": "hello",
        "9223372036854775809": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeUint64ObjectUoMultiMap)
{
    UoMultiMapObject<uint64_t, InnerObject> obj;
    obj.value.emplace(9223372036854775808ULL, InnerObject{ 1000, "aaa" });
    obj.value.emplace(9223372036854775809ULL, InnerObject{ 2000, "bbb" });
    obj.value.emplace(9223372036854775808ULL, InnerObject{ 3000, "ccc" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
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

    std::string expect2 = R"({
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

    std::string expect3 = R"({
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

    std::string expect4 = R"({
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

TEST(JSONMapSerializer, serializeStringBoolUoMultiMap)
{
    UoMultiMapObject<std::string, bool> obj;
    obj.value.emplace("k100", true);
    obj.value.emplace("k200", true);
    obj.value.emplace("k100", false);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": true,
        "k100": true,
        "k100": false
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": true,
        "k100": false,
        "k100": true
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": true,
        "k100": false,
        "k200": true
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": false,
        "k100": true,
        "k200": true
    }
})";
    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringInt32UoMultiMap)
{
    UoMultiMapObject<std::string, int32_t> obj;
    obj.value.emplace("k100", 1000);
    obj.value.emplace("k200", 2000);
    obj.value.emplace("k100", 3000);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": 2000,
        "k100": 1000,
        "k100": 3000
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": 2000,
        "k100": 3000,
        "k100": 1000
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": 1000,
        "k100": 3000,
        "k200": 2000
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": 3000,
        "k100": 1000,
        "k200": 2000
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringUint32UoMultiMap)
{
    UoMultiMapObject<std::string, uint32_t> obj;
    obj.value.emplace("k100", 2147483648U);
    obj.value.emplace("k200", 2147483649U);
    obj.value.emplace("k100", 2147483650U);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483648,
        "k100": 2147483650
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483650,
        "k100": 2147483648
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": 2147483648,
        "k100": 2147483650,
        "k200": 2147483649
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": 2147483650,
        "k100": 2147483648,
        "k200": 2147483649
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringInt64UoMultiMap)
{
    UoMultiMapObject<std::string, int64_t> obj;
    obj.value.emplace("k100", 4294967296LL);
    obj.value.emplace("k200", 4294967297LL);
    obj.value.emplace("k100", 4294967298LL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967296,
        "k100": 4294967298
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967298,
        "k100": 4294967296
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": 4294967296,
        "k100": 4294967298,
        "k200": 4294967297
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": 4294967298,
        "k100": 4294967296,
        "k200": 4294967297
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringUint64UoMultiMap)
{
    UoMultiMapObject<std::string, uint64_t> obj;
    obj.value.emplace("k100", 9223372036854775808ULL);
    obj.value.emplace("k200", 9223372036854775809ULL);
    obj.value.emplace("k100", 9223372036854775810ULL);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775808,
        "k100": 9223372036854775810
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775810,
        "k100": 9223372036854775808
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": 9223372036854775808,
        "k100": 9223372036854775810,
        "k200": 9223372036854775809
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": 9223372036854775810,
        "k100": 9223372036854775808,
        "k200": 9223372036854775809
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringDoubleUoMultiMap)
{
    UoMultiMapObject<std::string, double> obj;
    obj.value.emplace("k100", 100.20);
    obj.value.emplace("k200", 200.30);
    obj.value.emplace("k100", 300.40);

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": 200.3,
        "k100": 100.2,
        "k100": 300.4
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": 200.3,
        "k100": 300.4,
        "k100": 100.2
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": 100.2,
        "k100": 300.4,
        "k200": 200.3
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": 300.4,
        "k100": 100.2,
        "k200": 200.3
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringStringUoMultiMap)
{
    UoMultiMapObject<std::string, std::string> obj;
    obj.value.emplace("k100", "hello");
    obj.value.emplace("k200", "world");
    obj.value.emplace("k100", "aaa");

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
    "value": {
        "k200": "world",
        "k100": "hello",
        "k100": "aaa"
    }
})";

    std::string expect2 = R"({
    "value": {
        "k200": "world",
        "k100": "aaa",
        "k100": "hello"
    }
})";

    std::string expect3 = R"({
    "value": {
        "k100": "hello",
        "k100": "aaa",
        "k200": "world"
    }
})";

    std::string expect4 = R"({
    "value": {
        "k100": "aaa",
        "k100": "hello",
        "k200": "world"
    }
})";

    EXPECT_TRUE((json == expect1) || (json == expect2) || (json == expect3) || (json == expect4));
}

TEST(JSONMapSerializer, serializeStringObjectUoMultiMap)
{
    UoMultiMapObject<std::string, InnerObject> obj;
    obj.value.emplace("k100", InnerObject{ 1000, "aaa" });
    obj.value.emplace("k200", InnerObject{ 2000, "bbb" });
    obj.value.emplace("k100", InnerObject{ 3000, "ccc" });

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect1 = R"({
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

    std::string expect2 = R"({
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

    std::string expect3 = R"({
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

    std::string expect4 = R"({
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

TEST(JSONMapSerializer, serializeInt32BoolArrayUoMap)
{
    UoMapObject<int32_t, std::deque<bool>> obj;
    obj.value[100] = { true, false };
    obj.value[200] = { true };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": true,
        "100": true,
        "100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int32ArrayUoMap)
{
    UoMapObject<int32_t, std::vector<int32_t>> obj;
    obj.value[100] = { 1000, 3000 };
    obj.value[200] = { 2000 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 2000,
        "100": 1000,
        "100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint32ArrayUoMap)
{
    UoMapObject<int32_t, std::vector<uint32_t>> obj;
    obj.value[100] = { 2147483648U, 2147483650U };
    obj.value[200] = { 2147483649U };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 2147483649,
        "100": 2147483648,
        "100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Int64ArrayUoMap)
{
    UoMapObject<int32_t, std::vector<int64_t>> obj;
    obj.value[100] = { 4294967296LL, 4294967298LL };
    obj.value[200] = { 4294967297LL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 4294967297,
        "100": 4294967296,
        "100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32Uint64ArrayUoMap)
{
    UoMapObject<int32_t, std::vector<uint64_t>> obj;
    obj.value[100] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[200] = { 9223372036854775809ULL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 9223372036854775809,
        "100": 9223372036854775808,
        "100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32DoubleArrayUoMap)
{
    UoMapObject<int32_t, std::vector<double>> obj;
    obj.value[100] = { 100.20, 300.40 };
    obj.value[200] = { 200.30 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": 200.3,
        "100": 100.2,
        "100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32StringArrayUoMap)
{
    UoMapObject<int32_t, std::vector<std::string>> obj;
    obj.value[100] = { "hello", "aaa" };
    obj.value[200] = { "world" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "200": "world",
        "100": "hello",
        "100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt32ObjectArrayUoMap)
{
    UoMapObject<int32_t, std::vector<InnerObject>> obj;
    obj.value[100] = {{ 1000, "aaa" }, { 3000, "ccc" }};
    obj.value[200] = {{ 2000, "bbb" }};

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeUint32BoolArrayUoMap)
{
    UoMapObject<uint32_t, std::deque<bool>> obj;
    obj.value[2147483648] = { true, false };
    obj.value[2147483649] = { true };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": true,
        "2147483648": true,
        "2147483648": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int32ArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<int32_t>> obj;
    obj.value[2147483648] = { 1000, 3000 };
    obj.value[2147483649] = { 2000 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 2000,
        "2147483648": 1000,
        "2147483648": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint32ArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<uint32_t>> obj;
    obj.value[2147483648] = { 2147483648U, 2147483650U };
    obj.value[2147483649] = { 2147483649U };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 2147483649,
        "2147483648": 2147483648,
        "2147483648": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Int64ArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<int64_t>> obj;
    obj.value[2147483648] = { 4294967296LL, 4294967298LL };
    obj.value[2147483649] = { 4294967297LL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 4294967297,
        "2147483648": 4294967296,
        "2147483648": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32Uint64ArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<uint64_t>> obj;
    obj.value[2147483648] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[2147483649] = { 9223372036854775809ULL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 9223372036854775809,
        "2147483648": 9223372036854775808,
        "2147483648": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32DoubleArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<double>> obj;
    obj.value[2147483648] = { 100.20, 300.40 };
    obj.value[2147483649] = { 200.30 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": 200.3,
        "2147483648": 100.2,
        "2147483648": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32StringArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<std::string>> obj;
    obj.value[2147483648] = { "hello", "aaa" };
    obj.value[2147483649] = { "world" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "2147483649": "world",
        "2147483648": "hello",
        "2147483648": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint32ObjectArrayUoMap)
{
    UoMapObject<uint32_t, std::vector<InnerObject>> obj;
    obj.value[2147483648] = {{ 1000, "aaa" }, { 3000, "ccc" }};
    obj.value[2147483649] = {{ 2000, "bbb" }};

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeInt64BoolArrayUoMap)
{
    UoMapObject<int64_t, std::deque<bool>> obj;
    obj.value[4294967296LL] = { true, false };
    obj.value[4294967297LL] = { true };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": true,
        "4294967296": true,
        "4294967296": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int32ArrayUoMap)
{
    UoMapObject<int64_t, std::vector<int32_t>> obj;
    obj.value[4294967296LL] = { 1000, 3000 };
    obj.value[4294967297LL] = { 2000 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 2000,
        "4294967296": 1000,
        "4294967296": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint32ArrayUoMap)
{
    UoMapObject<int64_t, std::vector<uint32_t>> obj;
    obj.value[4294967296LL] = { 2147483648U, 2147483650U };
    obj.value[4294967297LL] = { 2147483649U };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 2147483649,
        "4294967296": 2147483648,
        "4294967296": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Int64ArrayUoMap)
{
    UoMapObject<int64_t, std::vector<int64_t>> obj;
    obj.value[4294967296LL] = { 4294967296LL, 4294967298LL };
    obj.value[4294967297LL] = { 4294967297LL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 4294967297,
        "4294967296": 4294967296,
        "4294967296": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64Uint64ArrayUoMap)
{
    UoMapObject<int64_t, std::vector<uint64_t>> obj;
    obj.value[4294967296LL] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[4294967297LL] = { 9223372036854775809ULL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 9223372036854775809,
        "4294967296": 9223372036854775808,
        "4294967296": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64DoubleArrayUoMap)
{
    UoMapObject<int64_t, std::vector<double>> obj;
    obj.value[4294967296LL] = { 100.20, 300.40 };
    obj.value[4294967297LL] = { 200.30 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": 200.3,
        "4294967296": 100.2,
        "4294967296": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64StringArrayUoMap)
{
    UoMapObject<int64_t, std::vector<std::string>> obj;
    obj.value[4294967296LL] = { "hello", "aaa" };
    obj.value[4294967297LL] = { "world" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "4294967297": "world",
        "4294967296": "hello",
        "4294967296": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeInt64ObjectArrayUoMap)
{
    UoMapObject<int64_t, std::vector<InnerObject>> obj;
    obj.value[4294967296LL] = {{ 1000, "aaa" }, { 3000, "ccc" }};
    obj.value[4294967297LL] = {{ 2000, "bbb" }};

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeUint64BoolArrayUoMap)
{
    UoMapObject<uint64_t, std::deque<bool>> obj;
    obj.value[9223372036854775808ULL] = { true, false };
    obj.value[9223372036854775809ULL] = { true };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": true,
        "9223372036854775808": true,
        "9223372036854775808": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int32ArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<int32_t>> obj;
    obj.value[9223372036854775808ULL] = { 1000, 3000 };
    obj.value[9223372036854775809ULL] = { 2000 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 2000,
        "9223372036854775808": 1000,
        "9223372036854775808": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint32ArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<uint32_t>> obj;
    obj.value[9223372036854775808ULL] = { 2147483648U, 2147483650U };
    obj.value[9223372036854775809ULL] = { 2147483649U };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 2147483649,
        "9223372036854775808": 2147483648,
        "9223372036854775808": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Int64ArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<int64_t>> obj;
    obj.value[9223372036854775808ULL] = { 4294967296LL, 4294967298LL };
    obj.value[9223372036854775809ULL] = { 4294967297LL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 4294967297,
        "9223372036854775808": 4294967296,
        "9223372036854775808": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64Uint64ArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<uint64_t>> obj;
    obj.value[9223372036854775808ULL] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value[9223372036854775809ULL] = { 9223372036854775809ULL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 9223372036854775809,
        "9223372036854775808": 9223372036854775808,
        "9223372036854775808": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64DoubleArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<double>> obj;
    obj.value[9223372036854775808ULL] = { 100.20, 300.40 };
    obj.value[9223372036854775809ULL] = { 200.30 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": 200.3,
        "9223372036854775808": 100.2,
        "9223372036854775808": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64StringArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<std::string>> obj;
    obj.value[9223372036854775808ULL] = { "hello", "aaa" };
    obj.value[9223372036854775809ULL] = { "world" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "9223372036854775809": "world",
        "9223372036854775808": "hello",
        "9223372036854775808": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeUint64ObjectArrayUoMap)
{
    UoMapObject<uint64_t, std::vector<InnerObject>> obj;
    obj.value[9223372036854775808ULL] = {{ 1000, "aaa" }, { 3000, "ccc" }};
    obj.value[9223372036854775809ULL] = {{ 2000, "bbb" }};

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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

TEST(JSONMapSerializer, serializeStringBoolArrayUoMap)
{
    UoMapObject<std::string, std::deque<bool>> obj;
    obj.value["k100"] = { true, false };
    obj.value["k200"] = { true };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": true,
        "k100": true,
        "k100": false
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt32ArrayUoMap)
{
    UoMapObject<std::string, std::vector<int32_t>> obj;
    obj.value["k100"] = { 1000, 3000 };
    obj.value["k200"] = { 2000 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 2000,
        "k100": 1000,
        "k100": 3000
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint32ArrayUoMap)
{
    UoMapObject<std::string, std::vector<uint32_t>> obj;
    obj.value["k100"] = { 2147483648U, 2147483650U };
    obj.value["k200"] = { 2147483649U };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 2147483649,
        "k100": 2147483648,
        "k100": 2147483650
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringInt64ArrayUoMap)
{
    UoMapObject<std::string, std::vector<int64_t>> obj;
    obj.value["k100"] = { 4294967296LL, 4294967298LL };
    obj.value["k200"] = { 4294967297LL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 4294967297,
        "k100": 4294967296,
        "k100": 4294967298
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringUint64ArrayUoMap)
{
    UoMapObject<std::string, std::vector<uint64_t>> obj;
    obj.value["k100"] = { 9223372036854775808ULL, 9223372036854775810ULL };
    obj.value["k200"] = { 9223372036854775809ULL };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 9223372036854775809,
        "k100": 9223372036854775808,
        "k100": 9223372036854775810
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringDoubleArrayUoMap)
{
    UoMapObject<std::string, std::vector<double>> obj;
    obj.value["k100"] = { 100.20, 300.40 };
    obj.value["k200"] = { 200.30 };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": 200.3,
        "k100": 100.2,
        "k100": 300.4
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringStringArrayUoMap)
{
    UoMapObject<std::string, std::vector<std::string>> obj;
    obj.value["k100"] = { "hello", "aaa" };
    obj.value["k200"] = { "world" };

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
    "value": {
        "k200": "world",
        "k100": "hello",
        "k100": "aaa"
    }
})";

    EXPECT_EQ(json, expect);
}

TEST(JSONMapSerializer, serializeStringObjectArrayUoMap)
{
    UoMapObject<std::string, std::vector<InnerObject>> obj;
    obj.value["k100"] = {{ 1000, "aaa" }, { 3000, "ccc" }};
    obj.value["k200"] = {{ 2000, "bbb" }};

    cppmap::JSONMap parser;
    std::string json = parser.serialize(obj);

    std::string expect = R"({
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
