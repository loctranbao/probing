#include <bits/stdc++.h>

#include <iostream>
#include <print>

using namespace std;

struct ci_char_traits : public char_traits<char> {
    static bool eq(const char_type& __c1,
                   const char_type& __c2) _GLIBCXX_NOEXCEPT {
        return tolower(__c1) == tolower(__c2);
    }

    static bool lt(const char_type& __c1,
                   const char_type& __c2) _GLIBCXX_NOEXCEPT {
        return (static_cast<unsigned char>(tolower(__c1)) <
                static_cast<unsigned char>(tolower(__c2)));
    }

    static int compare(const char_type* __s1, const char_type* __s2,
                       size_t __n) {
        if (__n == 0)
            return 0;
        for (size_t __i = 0; __i < __n; ++__i)
            if (lt(__s1[__i], __s2[__i]))
                return -1;
            else if (lt(__s2[__i], __s1[__i]))
                return 1;
        return 0;
    }
};
typedef basic_string<char, ci_char_traits> ci_string;

int main(int, char**) {
    ci_string s("AbCdE");
    assert(s == "abcde");
    assert(s == "ABCDE");

    assert(strcmp(s.c_str(), "AbCdE") == 0);
    assert(strcmp(s.c_str(), "abcde") != 0);

    cout << s.c_str() << endl;
}
