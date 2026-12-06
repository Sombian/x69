## tl;dr

| class | owns? | cstr? | use-after-free? |
|:-----:|:-----:|:-----:|:---------------:|
| `str` | **T** | **T** |       safe      |
| `txt` | **F** | **?** |       segf      |

## TIPs

### ✔️ O(N)

```c++
x69::str str {u"hello world"};

for (auto code : str)
{
    // do something...
}
```

### ❌ O(N^2)

```c++
x69::str str {u"hello world"};

const auto len {str.length()};

for (int i {0}; i < len; ++i)
{
    // do something....
}
```

---

### ✔️ O(N) * 1

```c++
x69::str str {u"hello world"};

const auto len {str.length()};

if (0 < len) { /*...*/ }
if (0 < len) { /*...*/ }
```

### ❌ O(N) * 2

```c++
x69::str str {u"hello world"};

if (0 < str.length()) { /*...*/ }
if (0 < str.length()) { /*...*/ }
```

---

### ✔️ std::memcpy

```c++
// utf8 to utf8
x69::str8 str {u"hello world"};
```

### ❌ transcoding

```c++
// utf32 to utf8
x69::str8 str {U"hello world"};
```

---

### ✔️ walks backward

```c++
x69::str str {u"hello world"};

using x69::magic::N;

auto txt {str.substr(0, N - 67)};
```

### ❌ walks forward

```c++
x69::str str {u"hello world"};

const auto N {str.length() - 1};

auto txt {str.substr(0, N - 67)};
```

---

### ✔️ expr templ

```c++
x69::str foo {u"foo"};
x69::str bar {U"bar"};

if ((foo + bar) == U"foo"
                   U"bar")
{
    // do something...
}
```

### ❌ materialize

```c++
x69::str foo {u"foo"};
x69::str bar {U"bar"};

if (x69::str8 {foo + bar} == U"foo"
                             U"bar")
{
    // do something...
}
```

---


### ✔️ safe mutation

```c++
x69::str str {u"마법소녀 마도카☆마기카 2026: Rising"};

for (auto [win, i] {str.it()}; win[i] != 0; ++i)
{
    if (win[i] == U'☆') win[i] = U'♥'; // (˶ˆᗜˆ˵)
}
```

### ❌ unsafe mutation

```c++
x69::str str {u"마법소녀 마도카☆마기카 2026: Rising"};

for (auto [win, i] {str.it()}; win[i] != 0; ++i)
{
    if (win[i] == U'☆') str[i] = U'♥'; // (╥ ᴗ ╥)
}
```
