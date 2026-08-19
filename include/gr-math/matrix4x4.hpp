#pragma once

#include "mat4x4_operator.inl"

/* Fica mais facil de enter
[0][0]->[0]     [0][1]->[1]     [0][2]->[2]     [0][3]->[3]
[1][0]->[4]     [1][1]->[5]     [1][2]->[6]     [1][3]->[7]
[2][0]->[8]     [2][1]->[9]     [2][2]->[10]    [2][3]->[11]
[3][0]->[12]    [3][1]->[13]    [3][2]->[14]    [3][3]->[15]
*/

template <typename T>
struct type_traits<mat4<T>>
{
    static constexpr mat4<T> identity =
    {
        {
            { T(1),  T(0),  T(0), T(0) },
            { T(0),  T(1),  T(0), T(0) },
            { T(0),  T(0),  T(1), T(0) },
            { T(0),  T(0),  T(0), T(1) }
        }
    };

    static constexpr mat4<T> zero =
    {
        {
            { T(0),  T(0),  T(0), T(0) },
            { T(0),  T(0),  T(0), T(0) },
            { T(0),  T(0),  T(0), T(0) },
            { T(0),  T(0),  T(0), T(0) }
        }
    };
};


