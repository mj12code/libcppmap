#ifndef JSON_MAP_TEST_TYPE_H
#define JSON_MAP_TEST_TYPE_H 1

#include <string>
#include <memory>
#include <deque>

#if !defined(UNICODE)
#define NV(x) std::string(#x), x
#else
#define WSTR(x) L##x
#define NV(x) std::wstring(WSTR(#x)), x
#endif

template<typename T>
struct Object {
    T value;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value));
    }
};

template<typename Ch>
struct GenericInnerObject {
    int32_t value0;
    std::basic_string<Ch> value1;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value0),
        NV(value1));
    }
};

typedef GenericInnerObject<char> InnerObject;
typedef GenericInnerObject<wchar_t> InnerObjectW;

struct SharedObject {
    std::shared_ptr<SharedObject> value0;
    int32_t value1;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value0),
        NV(value1));
    }
};

struct BoolArrayObject {
    std::deque<bool> value;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value));
    }
};

template<typename T>
struct ArrayObject {
    std::vector<T> value;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value));
    }
};

template<typename K, typename V>
struct UoMapObject {
    std::unordered_map<K, V> value;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value));
    }
};

template<typename K, typename V>
struct UoMultiMapObject {
    std::unordered_multimap<K, V> value;

    template<typename J>
    bool bind(J& j)
    {
        return j(NV(value));
    }
};

#endif