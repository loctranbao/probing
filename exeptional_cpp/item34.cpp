#include <bits/stdc++.h>
#include <numeric>

namespace N {
    class C {};
    int operator+(int i, N::C) {
        return i + 1;
    }
}  // namespace N

// int operator+(int i, N::C) {
//     return i + 1;
// }

/// -> this will cause following build error because operator+ does not supply with N::C
/// and compiler will find another one and in the first scope that compiler found operator+ it complain that no operator+ match the one used in std::accumulate

/// put operator+ inside namespace N help because now knoenig lookup compiler will find suitable operator+ in Namespace N first and found the valid one

// [build] In file included from /usr/include/c++/13/numeric:62,
// [build]                  from /usr/include/x86_64-linux-gnu/c++/13/bits/stdc++.h:58,
// [build]                  from /home/chenlog/programming/github/probing/exeptional_cpp/item34.cpp:1:
// [build] /usr/include/c++/13/bits/stl_numeric.h: In instantiation of ‘_Tp std::accumulate(_InputIterator, _InputIterator, _Tp) [with _InputIterator = N::C*; _Tp = int]’:
// [build] /home/chenlog/programming/github/probing/exeptional_cpp/item34.cpp:16:33:   required from here
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: error: no match for ‘operator+’ (operand types are ‘int’ and ‘N::C’)
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] In file included from /usr/include/c++/13/bits/stl_algobase.h:67,
// [build]                  from /usr/include/c++/13/algorithm:60,
// [build]                  from /usr/include/x86_64-linux-gnu/c++/13/bits/stdc++.h:51:
// [build] /usr/include/c++/13/bits/stl_iterator.h:634:5: note: candidate: ‘template<class _Iterator> constexpr std::reverse_iterator<_Iterator> std::operator+(typename reverse_iterator<_Iterator>::difference_type, const reverse_iterator<_Iterator>&)’
// [build]   634 |     operator+(typename reverse_iterator<_Iterator>::difference_type __n,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/stl_iterator.h:634:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   ‘N::C’ is not derived from ‘const std::reverse_iterator<_Iterator>’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/stl_iterator.h:1808:5: note: candidate: ‘template<class _Iterator> constexpr std::move_iterator<_IteratorL> std::operator+(typename move_iterator<_IteratorL>::difference_type, const move_iterator<_IteratorL>&)’
// [build]  1808 |     operator+(typename move_iterator<_Iterator>::difference_type __n,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/stl_iterator.h:1808:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   ‘N::C’ is not derived from ‘const std::move_iterator<_IteratorL>’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] In file included from /usr/include/c++/13/string:54,
// [build]                  from /usr/include/c++/13/bitset:52,
// [build]                  from /usr/include/x86_64-linux-gnu/c++/13/bits/stdc++.h:52:
// [build] /usr/include/c++/13/bits/basic_string.h:3553:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const __cxx11::basic_string<_CharT, _Traits, _Allocator>&, const __cxx11::basic_string<_CharT, _Traits, _Allocator>&)’
// [build]  3553 |     operator+(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3553:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3571:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const _CharT*, const __cxx11::basic_string<_CharT, _Traits, _Allocator>&)’
// [build]  3571 |     operator+(const _CharT* __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3571:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const _CharT*’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3590:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(_CharT, const __cxx11::basic_string<_CharT, _Traits, _Allocator>&)’
// [build]  3590 |     operator+(_CharT __lhs, const basic_string<_CharT,_Traits,_Alloc>& __rhs)
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3590:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   ‘N::C’ is not derived from ‘const std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3607:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const __cxx11::basic_string<_CharT, _Traits, _Allocator>&, const _CharT*)’
// [build]  3607 |     operator+(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3607:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3625:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const __cxx11::basic_string<_CharT, _Traits, _Allocator>&, _CharT)’
// [build]  3625 |     operator+(const basic_string<_CharT, _Traits, _Alloc>& __lhs, _CharT __rhs)
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3625:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3637:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(__cxx11::basic_string<_CharT, _Traits, _Allocator>&&, const __cxx11::basic_string<_CharT, _Traits, _Allocator>&)’
// [build]  3637 |     operator+(basic_string<_CharT, _Traits, _Alloc>&& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3637:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3644:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const __cxx11::basic_string<_CharT, _Traits, _Allocator>&, __cxx11::basic_string<_CharT, _Traits, _Allocator>&&)’
// [build]  3644 |     operator+(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3644:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3651:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(__cxx11::basic_string<_CharT, _Traits, _Allocator>&&, __cxx11::basic_string<_CharT, _Traits, _Allocator>&&)’
// [build]  3651 |     operator+(basic_string<_CharT, _Traits, _Alloc>&& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3651:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3674:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(const _CharT*, __cxx11::basic_string<_CharT, _Traits, _Allocator>&&)’
// [build]  3674 |     operator+(const _CharT* __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3674:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘const _CharT*’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3681:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(_CharT, __cxx11::basic_string<_CharT, _Traits, _Allocator>&&)’
// [build]  3681 |     operator+(_CharT __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3681:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   ‘N::C’ is not derived from ‘std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3688:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(__cxx11::basic_string<_CharT, _Traits, _Allocator>&&, const _CharT*)’
// [build]  3688 |     operator+(basic_string<_CharT, _Traits, _Alloc>&& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3688:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |                                              ^
// [build] /usr/include/c++/13/bits/basic_string.h:3695:5: note: candidate: ‘template<class _CharT, class _Traits, class _Alloc> std::__cxx11::basic_string<_CharT, _Traits, _Allocator> std::operator+(__cxx11::basic_string<_CharT, _Traits, _Allocator>&&, _CharT)’
// [build]  3695 |     operator+(basic_string<_CharT, _Traits, _Alloc>&& __lhs,
// [build]       |     ^~~~~~~~
// [build] /usr/include/c++/13/bits/basic_string.h:3695:5: note:   template argument deduction/substitution failed:
// [build] /usr/include/c++/13/bits/stl_numeric.h:141:46: note:   mismatched types ‘std::__cxx11::basic_string<_CharT, _Traits, _Allocator>’ and ‘int’
// [build]   141 |         __init = _GLIBCXX_MOVE_IF_20(__init) + *__first;
// [build]       |

int main() {

    N::C a[10];
    std::cout << std::accumulate(a, a + 10, 0) << "\n";

    return 0;
}