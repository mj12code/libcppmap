# cppmap

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
![README made with AI](https://img.shields.io/badge/README-made%20with%20AI-blue.svg)

This idea is adapted from [cppack](https://github.com/mikeloomisgg/cppack) by mikeloomisgg. This library maps JSON, but the same idea can map a database table as well.

The heart of this idea is a C++17 fold expression. `bind()` passes its arguments to one call, and the fold walks the pack: `&&` for `deserialize`, and the comma operator for `serialize`.

Header-only C++20 library that maps an existing class to JSON and back. Add a `bind()` member, then call `cppmap::JSONMap::serialize` and `deserialize`. JSON reading and writing use [RapidJSON](https://github.com/Tencent/rapidjson), checked out as the `rapidjson` git submodule.

Add the repository root and `rapidjson/include` to your include path, and include `<cppmap/JSONMap.h>`.

C++20 concepts are used here for practice. They constrain the element type, and `bool` is an arithmetic type, so `std::vector<bool>` cannot be excluded from the `std::vector<T>` overloads. Use `std::deque<bool>` for a sequence of bools. Scott Meyers explains why to avoid `std::vector<bool>` in *Effective STL: 50 Specific Ways to Improve Your Use of the Standard Template Library*, Item 18, "Avoid using vector<bool>". It is not an STL container, and it does not store `bool` objects. `operator[]` returns a proxy instead of `bool&`, so taking the address of an element does not yield a `bool*`.

## Mapping an existing class

The existing class does not include `<cppmap/JSONMap.h>`. A template `bind()` is enough, so the class stays independent of this library. Include `<cppmap/JSONMap.h>` only in the code that calls `serialize` and `deserialize`.

`CPPMAP_NVP` is a name-value pair helper. It turns a member into its name and the member itself, which is what `bind()` expects. `serialize` writes those names as JSON keys. `deserialize` skips the keys in the JSON and reads values in `bind()` order, so the argument order must match the JSON.

The class must be default-constructible. `deserialize` returns `std::shared_ptr<T>`.

```cpp
// User.h
// The existing class does not include this header.
// #include <cppmap/JSONMap.h>

#include <cstdint>
#include <string>
#include <vector>

#define CPPMAP_NVP(member) std::string(#member), member

struct User {
    int32_t id;
    std::vector<int32_t> scores;

    template<typename Archive>
    bool bind(Archive& archive)
    {
        return archive(
            CPPMAP_NVP(id),
            CPPMAP_NVP(scores));
    }
};
```

### Mapped types

`serialize` and `deserialize` implement the types below. `float`, `long double`, integer types other than these four, `std::vector<bool>`, `std::map`, `std::list`, `std::array`, and `std::unique_ptr` are not mapped. `std::shared_ptr<T>` is deserialized only, and only when `T` has `bind()`. If the table is not clear enough, see [test/JSONMapTest.cpp](test/JSONMapTest.cpp) and the wide-character tests in [test/JSONMapWTest.cpp](test/JSONMapWTest.cpp).

| Kind | Types |
| --- | --- |
| Value | `bool`, `int32_t`, `uint32_t`, `int64_t`, `uint64_t`, `double`, `std::string` |
| Nested object | a type with `bind()` |
| Bool sequence | `std::deque<bool>` |
| Value sequence | `std::vector<T>`, where `T` is a value above other than `bool`, or a type with `bind()` |
| Map | `std::unordered_map<K, V>`, `std::unordered_multimap<K, V>` |
| Map of sequences | `std::unordered_map<K, std::deque<bool>>`, `std::unordered_map<K, std::vector<T>>` |

`K` is `int32_t`, `uint32_t`, `int64_t`, `uint64_t`, or `std::string`. For a map, `V` is any value in the table, including `bool`, or a type with `bind()`. A map of sequences is not a multimap. With `JSONMapW`, `std::string` in this table is `std::wstring`.

### Serialize

```cpp
#include "User.h"
#include <cppmap/JSONMap.h>

#include <iostream>
#include <string>

User user;
user.id = 42;
user.scores = { 10, 20, 30 };

cppmap::JSONMap jsonMap;
std::string json = jsonMap.serialize(user);
std::cout << json << std::endl;
```

```json
{
    "id": 42,
    "scores": [
        10,
        20,
        30
    ]
}
```

### Deserialize

```cpp
#include "User.h"
#include <cppmap/JSONMap.h>

#include <cstdint>
#include <iostream>
#include <memory>

const char* json = R"({
    "id": 42,
    "scores": [
        10,
        20,
        30
    ]
})";

cppmap::JSONMap jsonMap;
std::shared_ptr<User> user = jsonMap.deserialize<User>(json);
if (user) {
    std::cout << user->id << std::endl;
    for (int32_t score : user->scores) {
        std::cout << score << std::endl;
    }
}
```

```text
42
10
20
30
```

## Clone

[RapidJSON](https://github.com/Tencent/rapidjson) is a submodule. Clone this repository with its submodules:

```sh
git clone --recurse-submodules https://github.com/mj12code/libcppmap.git
cd libcppmap
```

If you already cloned without submodules:

```sh
git submodule update --init --recursive
```

## Build

Build and run the GoogleTest unit tests:

```sh
sudo apt install pkgconf libgtest-dev cmake
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug --target all
./test/cppmap_test
```

<details>
<summary>Debian package</summary>

From the build directory, create a Debian package and install it. The headers are installed to `/usr/include/cppmap`.

```sh
cpack -G DEB
sudo apt install ./libcppmap_1.0_amd64.deb
```

</details>

<details>
<summary>Install from the build directory</summary>

Install the headers to `/usr/include/cppmap`, the same location as the Debian package:

```sh
cmake --install . --config Debug --prefix "/usr"
```

</details>
