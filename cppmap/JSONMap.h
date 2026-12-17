#ifndef JSON_MAP_H
#define JSON_MAP_H 1

#if defined(_MSC_VER)
#pragma once
#endif

#include <type_traits>

#include <memory>
#include <string>
#include <deque>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>

#include <rapidjson/reader.h>
#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>

namespace cppmap {

#if !defined(UNICODE)
#define STR(x) x
#else
#define STR(x) L##x
#endif

#if defined(_MSC_VER)
#define UNUSED
#pragma warning(disable: 4100)
#elif defined(__GNUC__)
#define UNUSED __attribute__((unused))
#endif

// C++20 Concept
template<typename T>
concept is_arithmetic_string = std::is_arithmetic_v<T> || std::is_same_v<T, std::string> || std::is_same_v<T, std::wstring>;

template<typename T>
concept is_arithmetic = std::is_arithmetic_v<T>;

template<typename T>
concept is_integral_string = std::is_integral_v<T> ||  std::is_same_v<T, std::string> || std::is_same_v<T, std::wstring>;

struct DeserializerHandler;

template<typename Encoding = rapidjson::UTF8<>>
class JSONMap {
public:
    typedef typename Encoding::Ch Ch;

private:
    enum class ValueType {
        TYPE_NONE = 0,
        TYPE_NULL,
        TYPE_BOOL,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_DOUBLE,
        TYPE_STRING,
        TYPE_START_OBJECT,
        TYPE_END_OBJECT,
        TYPE_KEY,
        TYPE_START_ARRAY,
        TYPE_END_ARRAY
    };

    struct DeserializerHandler : public rapidjson::BaseReaderHandler<Encoding, DeserializerHandler> {
        bool boolValue_;
        union {
            int32_t int32Value_;
            uint32_t uint32Value_;
            int64_t int64Value_;
            uint64_t uint64Value_;
        };
        double doubleValue_;
        std::basic_string<Ch> stringValue_;
        std::basic_string<Ch> keyValue_;

        ValueType type_;
        bool useKeyValue_;

        DeserializerHandler()
        :   boolValue_{ false },
            uint64Value_{ 0ULL },
            doubleValue_{},
            stringValue_{},
            keyValue_{},
            type_{ ValueType::TYPE_NONE },
            useKeyValue_{ false }
        {
        }

        ~DeserializerHandler() = default;

        bool
        Null()
        {
            type_ = ValueType::TYPE_NULL;
            return true;
        }

        bool
        Bool(bool v)
        {
            type_ = ValueType::TYPE_BOOL;
            boolValue_ = v;
            return true;
        }

        bool
        Int(int32_t v)
        {
            type_ = ValueType::TYPE_INT32;
            uint64Value_ = 0ULL;
            int32Value_ = v;
            return true;
        }

        bool
        Uint(uint32_t v)
        {
            type_ = ValueType::TYPE_UINT32;
            uint64Value_ = 0ULL;
            uint32Value_ = v;
            return true;
        }

        bool
        Int64(int64_t v)
        {
            type_ = ValueType::TYPE_INT64;
            int64Value_ = v;
            return true;
        }

        bool
        Uint64(uint64_t v)
        {
            type_ = ValueType::TYPE_UINT64;
            uint64Value_ = v;
            return true;
        }

        bool
        Double(double v)
        {
            type_ = ValueType::TYPE_DOUBLE;
            doubleValue_ = v;
            return true;
        }

        bool
        String(const Ch* str, rapidjson::SizeType length, UNUSED bool copy)
        {
            type_ = ValueType::TYPE_STRING;
            stringValue_ = { str, length };
            return true;
        }

        bool
        StartObject()
        {
            type_ = ValueType::TYPE_START_OBJECT;
            return true;
        }

        bool
        Key(const Ch* str, rapidjson::SizeType length, UNUSED bool copy)
        {
            type_ = ValueType::TYPE_KEY;
            if (useKeyValue_) {
                keyValue_ = { str, length };
            }
            return true;
        }

        bool
        EndObject(UNUSED rapidjson::SizeType memberCount)
        {
            type_ = ValueType::TYPE_END_OBJECT;
            return true;
        }

        bool
        StartArray()
        {
            type_ = ValueType::TYPE_START_ARRAY;
            return true;
        }

        bool
        EndArray(UNUSED rapidjson::SizeType elementCount)
        {
            type_ = ValueType::TYPE_END_ARRAY;
            return true;
        }
    };

    rapidjson::GenericReader<Encoding, Encoding > reader_;
    rapidjson::GenericStringStream<Encoding > ss_;
    DeserializerHandler handler_;

public:
    JSONMap()
    :   reader_{},
        ss_{ nullptr }
    {
    }

    ~JSONMap() = default;

    template<typename T>
    std::shared_ptr<T> deserialize(const Ch* json)
    {
        ss_ = rapidjson::GenericStringStream<Encoding>{ json };
        reader_.IterativeParseInit();

        if (!nextStartObject()) {
            return std::shared_ptr<T>{};
        }

        std::shared_ptr<T> obj{ new T{} };
        Deserializer unpacker{ *this, handler_ };
        if (!obj->bind(unpacker)) {
            return std::shared_ptr<T>{};
        }
        return obj;
    }

    template<typename T>
    std::basic_string<Ch> serialize(const T& obj)
    {
        rapidjson::GenericStringBuffer<Encoding> sb;
        rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<Encoding>, Encoding, Encoding> writer{ sb };

        writer.StartObject();

        Serializer serializer{ writer };
        const_cast<T&>(obj).bind(serializer);

        writer.EndObject();
        const Ch* result =  sb.GetString();
        return std::basic_string<Ch>{ result };
    }

private:
    bool
    getNextValue(bool& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_BOOL) {
                v = handler_.boolValue_;
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    getNextValue(int32_t& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags> (ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_INT32 ||
                handler_.type_ == ValueType::TYPE_UINT32 ||
                handler_.type_ == ValueType::TYPE_INT64 ||
                handler_.type_ == ValueType::TYPE_UINT64)
            {
                v = handler_.uint32Value_;
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    getNextValue(uint32_t& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_INT32 ||
                handler_.type_ == ValueType::TYPE_UINT32 ||
                handler_.type_ == ValueType::TYPE_INT64 ||
                handler_.type_ == ValueType::TYPE_UINT64)
            {
                v = handler_.uint32Value_;
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    getNextValue(int64_t& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_INT32 ||
                handler_.type_ == ValueType::TYPE_UINT32 ||
                handler_.type_ == ValueType::TYPE_INT64 ||
                handler_.type_ == ValueType::TYPE_UINT64)
            {
                v = handler_.int64Value_;
                return true;
            } else {
                return false;
            }
        }
        return false;
    }


    bool
    getNextValue(uint64_t& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_INT32 ||
                handler_.type_ == ValueType::TYPE_UINT32 ||
                handler_.type_ == ValueType::TYPE_INT64 ||
                handler_.type_ == ValueType::TYPE_UINT64)
            {
                v = handler_.uint64Value_;
                return true;
            } else {
                return false;
            }
        }
        return false;
    }


    bool
    getNextValue(double& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_DOUBLE) {
                v = handler_.doubleValue_;
                return true;
            } else if (handler_.type_ == ValueType::TYPE_STRING && handler_.stringValue_ == STR("nan")) {
                v = NAN;
                return true;

            } else {
                return false;
            }
        }
        return false;
    }

    bool
    getNextValue(std::basic_string<Ch>& v)
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_STRING) {
                v.swap(handler_.stringValue_);
                return true;
            } else if (handler_.type_ == ValueType::TYPE_NULL) {
                v = STR("");
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    nextStartObject()
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_START_OBJECT) {
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    nextEndObject()
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            //if (handler_.type_ == ValueType::TYPE_KEY) {
            //    continue;
            //} else
            if (handler_.type_ == ValueType::TYPE_END_OBJECT) {
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    nextKey(bool use = false)
    {
        handler_.useKeyValue_ = use;
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                handler_.useKeyValue_ = false;
                return true;
            } else {
                handler_.useKeyValue_ = false;
                return false;
            }
        }
        return false;
    }

    bool
    nextStartArray()
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_START_ARRAY) {
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    bool
    nextEndArray()
    {
        while (!reader_.IterativeParseComplete()) {
            reader_.template IterativeParseNext<rapidjson::kParseDefaultFlags>(ss_, handler_);
            if (handler_.type_ == ValueType::TYPE_KEY) {
                continue;
            } else if (handler_.type_ == ValueType::TYPE_END_ARRAY) {
                return true;
            } else {
                return false;
            }
        }
        return false;
    }

    /**
     * @brief Deserializer (JSON->Object).
     *
     */
    class Deserializer {
    private:
        JSONMap& parser_;
        DeserializerHandler& handler_;

    public:
        Deserializer(JSONMap& parser, DeserializerHandler& handler)
        :   parser_{ parser },
            handler_{ handler }
        {
        }

        ~Deserializer() = default;

        template<typename... Args>
        bool
        operator()(Args&&... args)
        {
            // C++17 fold expression
            return (deserialize(std::forward<Args>(args))&& ...);
        }

        /** json key */
        bool
        deserialize(UNUSED std::basic_string<Ch>&& v)
        {
            return true;
        }

        template<cppmap::is_arithmetic_string T>
        bool
        deserialize(T& v)
        {
            if (!parser_.getNextValue(v)) {
                return false;
            }
            return true;
        }

        template<typename T>
        bool
        deserialize(T& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            if (!v.bind(*this)) {
                return  false;
            }
            if (!parser_.nextEndObject()) {
                return false;
            }
            return true;
        }

        template<typename T>
        bool
        deserialize(std::shared_ptr<T>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            if (parser_.nextEndObject()) {
                // {}
                return true; //std::shared_ptr<T>{};
            }
            v.reset(new T{});
            if (!v->bind(*this)) {
                return  false;
            }
            if (!parser_.nextEndObject()) {
                return false;
            }
            return true;
        }

        bool deserialize(std::deque<bool>& v)
        {
            if (!parser_.nextStartArray()) {
                return false;
            }
            bool value;
            while(parser_.getNextValue(value)) {
                v.push_back(value);
            }
            if (handler_.type_ != ValueType::TYPE_END_ARRAY) {
                return false;
            }
            return true;
        }

        template<cppmap::is_arithmetic_string T>
        bool deserialize(std::vector<T>& v)
        {
            if (!parser_.nextStartArray()) {
                return false;
            }
            T value;
            while(parser_.getNextValue(value)) {
                v.push_back(std::move(value));
            }
            if (handler_.type_ != ValueType::TYPE_END_ARRAY) {
                return false;
            }
            return true;
        }

        template<typename T>
        bool
        deserialize(std::vector<T>& v)
        {
            if (!parser_.nextStartArray()) {
                return false;
            }
            while(parser_.nextStartObject()) {
                T obj;
                if (!obj.bind(*this)) {
                    return false;
                }
                if (!parser_.nextEndObject()) {
                    return false;
                }
                v.push_back(std::move(obj));
            }
            if (handler_.type_ != ValueType::TYPE_END_ARRAY) {
                return false;
            }
            return true;
        }

        template<typename K, cppmap::is_arithmetic_string T>
        bool
        deserialize(std::unordered_map<K, T>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                T value;
                if (!parser_.getNextValue(value)) {
                    break;
                }
                v[key] = value;
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K, typename T>
        bool
        deserialize(std::unordered_map<K, T>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                if (!parser_.nextStartObject()) {
                    break;
                }
                v[key] = T{};
                if (!v[key].bind(*this)) {
                    break;
                }
                if (!parser_.nextEndObject()) {
                    break;
                }
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K, cppmap::is_arithmetic_string T>
        bool
        deserialize(std::unordered_multimap<K, T>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                T value;
                if (!parser_.getNextValue(value)) {
                    break;
                }
                v.emplace(key, value);
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K, typename T>
        bool
        deserialize(std::unordered_multimap<K, T>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                if (!parser_.nextStartObject()) {
                    break;
                }
                T obj;
                if (!obj.bind(*this)) {
                    break;
                }
                v.emplace(key, obj);
                if (!parser_.nextEndObject()) {
                    break;
                }
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K>
        bool
        deserialize(std::unordered_map<K, std::deque<bool>>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                bool value;
                if (!parser_.getNextValue(value)) {
                    break;
                }
                v[key].push_back(value);
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K, cppmap::is_arithmetic_string T>
        bool
        deserialize(std::unordered_map<K, std::vector<T>>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                T value;
                if (!parser_.getNextValue(value)) {
                    break;
                }
                v[key].push_back(value);
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

        template<typename K, typename T>
        bool
        deserialize(std::unordered_map<K, std::vector<T>>& v)
        {
            if (!parser_.nextStartObject()) {
                return false;
            }
            while (true) {
                K key;
                if (!getNextKey(key)) {
                    break;
                }
                if (!parser_.nextStartObject()) {
                    return false;
                }
                T obj;
                if (!obj.bind(*this)) {
                    return false;
                }
                if (!parser_.nextEndObject()) {
                    return false;
                }
                v[key].push_back(std::move(obj));
            }
            if (handler_.type_ != ValueType::TYPE_END_OBJECT) {
                return false;
            }
            return true;
        }

    private:
        bool getNextKey(int32_t& v)
        {
            if (!parser_.nextKey(true)) {
                return false;
            }
            try {
                v = std::stoi(handler_.keyValue_);
            } catch(...) {
                return false;
            }
            return true;
        }

        bool getNextKey(uint32_t& v)
        {
            if (!parser_.nextKey(true)) {
                return false;
            }
            try {
                v = std::stoul(handler_.keyValue_);
            } catch(...) {
                return false;
            }
            return true;
        }

        bool getNextKey(int64_t& v)
        {
            if (!parser_.nextKey(true)) {
                return false;
            }
            try {
                v = std::stol(handler_.keyValue_);
            } catch(...) {
                return false;
            }
            return true;
        }

        bool getNextKey(uint64_t& v)
        {
            if (!parser_.nextKey(true)) {
                return false;
            }
            try {
                v = std::stoul(handler_.keyValue_);
            } catch(...) {
                return false;
            }
            return true;
        }

        bool getNextKey(std::basic_string<Ch>& v)
        {
            if (!parser_.nextKey(true)) {
                return false;
            }
            try {
                v.swap(handler_.keyValue_);
            } catch(...) {
                return false;
            }
            return true;
        }
    };


    /**
     * @brief Serializer (Object->JSON)
     *
     */
    class Serializer {
    private:
        rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<Encoding>, Encoding, Encoding>& writer_;

    public:
        Serializer(rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<Encoding>, Encoding, Encoding>& writer) : writer_{ writer }
        {
        };
        ~Serializer() = default;

        template<typename... Args>
        bool
        operator()(Args&&... args)
        {
            // C++17 fold expression
            (serialize(std::forward<Args>(args)), ...);
            return true;
        }

        /** json key */
        void serialize(std::basic_string<Ch>&& v)
        {
            writer_.String(v.c_str());
        }

        /** json value */
        template<cppmap::is_arithmetic_string T>
        void serialize(T& v)
        {
            write(v);
        }

        template<typename T>
        void
        serialize(T& v)
        {
            writer_.StartObject();
            v.bind(*this);
            writer_.EndObject();
        }

        void serialize(std::deque<bool>& v)
        {
            writer_.StartArray();
            for (bool& value : v) {
                write(value);
            }
            writer_.EndArray();
        }

        template<cppmap::is_arithmetic_string T>
        void serialize(std::vector<T>& v)
        {
            writer_.StartArray();
            for (T& value : v) {
                write(value);
            }
            writer_.EndArray();
        }

        template<typename T>
        void
        serialize(std::vector<T>& v)
        {
            writer_.StartArray();
            for (T& value : v) {
                writer_.StartObject();
                value.bind(*this);
                writer_.EndObject();
            }
            writer_.EndArray();
        }

        template<cppmap::is_integral_string K, cppmap::is_arithmetic_string T>
        void
        serialize(std::unordered_map<K, T>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                write(s);
                write(value);
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K, typename T>
        void
        serialize(std::unordered_map<K, T>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                write(s);
                writer_.StartObject();
                value.bind(*this);
                writer_.EndObject();
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K, cppmap::is_arithmetic_string T>
        void
        serialize(std::unordered_multimap<K, T>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                write(s);
                write(value);
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K, typename T>
        void
        serialize(std::unordered_multimap<K, T>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                write(s);
                writer_.StartObject();
                value.bind(*this);
                writer_.EndObject();
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K>
        void
        serialize(std::unordered_map<K, std::deque<bool>>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                for (auto& item : value) {
                    write(s);
                    write(item);
                }
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K, cppmap::is_arithmetic_string T>
        void
        serialize(std::unordered_map<K, std::vector<T>>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                for (auto& item : value) {
                    write(s);
                    write(item);
                }
            }
            writer_.EndObject();
        }

        template<cppmap::is_integral_string K, typename T>
        void
        serialize(std::unordered_map<K, std::vector<T>>& v)
        {
            writer_.StartObject();
            for (auto& [key, value] : v) {
                std::basic_string<Ch> s;
                toString(key, s);
                for (auto& item : value) {;
                    write(s);
                    writer_.StartObject();
                    item.bind(*this);
                    writer_.EndObject();
                }
            }
            writer_.EndObject();
        }

    private:
        bool
        write(bool& v)
        {
            return writer_.Bool(v);
        }

        bool
        write(int32_t& v)
        {
            return writer_.Int(v);
        }

        bool
        write(uint32_t& v)
        {
            return writer_.Uint(v);
        }

        bool
        write(int64_t& v)
        {
            return writer_.Int64(v);
        }

        bool
        write(uint64_t& v)
        {
            return writer_.Uint64(v);
        }

        bool
        write(double& v)
        {
            return writer_.Double(v);
        }

        bool
        write(std::basic_string<Ch>& v)
        {
            return writer_.String(v.c_str());
        }

        // except bool
        template<cppmap::is_arithmetic T>
        void
        toString(T v, std::wstring& s)
        {
            s = std::move(std::to_wstring(v));
            return;
        }

        // except bool
        template<cppmap::is_arithmetic T>
        void
        toString(T v, std::string& s)
        {
            s = std::move(std::to_string(v));
            return;
        }

        void
        toString(const std::basic_string<Ch>& v, std::basic_string<Ch>& s)
        {
            s = v;
            return;
        }
    };
};

typedef JSONMap<rapidjson::UTF16<>> JSONMapW;

};

#endif