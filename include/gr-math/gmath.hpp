#pragma once

#include <cmath>

#include "types.hpp"

#include "matrix3x3.hpp"
#include "matrix4x4.hpp"

#include "quaternion.hpp"

#include "vector.hpp"
#include "vector2.hpp"
#include "vector3.hpp"
#include "vector4.hpp"

#include "color.h"
#include "rect.h"

#include <stdlib.h>

namespace Math
{
    template <typename T>
    T rand(const T &max, const T &min) noexcept;

    /* converte graus para radianos */
    template <typename T>
    constexpr T rad(T degrees) noexcept;

    /* convert radianos para graus */
    template <typename T>
    constexpr T degree(T rad) noexcept;

    template <typename T>
    T cross(const T& rhs, const T& lhs);

    template <typename T>
    f32 dot(const T &rhs, const T& lhs) noexcept;

    template <typename T>
    f32 magnitudeSqrt(const T &v) noexcept;

    template <typename T>
    f32 magnitude(const T &v) noexcept;

    template <typename T>
    T normalize(const T& v) noexcept;

    template <typename T>
    f32 distance(const T &lhs, const T &rhs);

    template <typename T>
    const T& min(const T& lhs, const T& rhs) noexcept;

    template <typename T>
    const T& max(const T& lhs, const T& rhs) noexcept;

    template <typename T>
    T mix(const T& rhs, const T& lhs, f32 f) noexcept;

    template <typename T>
    T lerp(const T& rhs, const T& lhs, f32 t) noexcept;

    template <typename T>
    T abs(const T& rhs);

    template <typename T, typename V>
    T translate(const V& vector);

    template <typename T>
    T rotate(const Quaternion& q) noexcept;

    template <typename T, typename V>
    T scale(const V& vector);

    Matrix4x4 CreateTRS(const Vector3 &position, const Quaternion &rotate, const Vector3 &scale);

    Matrix3x3 CreateTRS(const Vector2 &position, const Quaternion &rotate, const Vector2 &scale);

    /* perspectiva calcula a view com profundidade de um plano de fundo, ideal pra render 3d
    * @param far plano distante
    * @param near plano proximo
    */
    Matrix4x4 perspective(f32 fovy, f32 aspect, f32 near, f32 far);

    /* orthographic calcula a view sem fundo Ideal para render 2d
    * @param far plano distante
    * @param near plano proximo
    */
    Matrix4x4 orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);

    Matrix4x4 lookAt(const Vector3& eye, const Vector3& center, const Vector3& upward);

    /*********** Quaternion ***********/
    Quaternion Mat4ToQuat(const Matrix4x4& mat);

    Quaternion lookRotation(const Vector3& forward, const Vector3& up);

    Quaternion angleAxis(f32 angle, const Vector3& axis);

    Quaternion euler(const Vector3& axis);

    Quaternion slerp(const Quaternion& lhs, const Quaternion& rhs, f32 t);

    Vector3 eulerAngles(const Quaternion &lhs);

    template <typename T>
    T inverse(const T& v);

    template <typename T>
    inline constexpr void decompose(
        const mat4<T>& mat,
        vector3<T>& position,
        quaternion<T>& rotation,
        vector3<T>& scale) noexcept;
};

template <typename T>
inline T Math::rand(const T &max, const T &min) noexcept
{
    return  (max - min) * (((T(std::rand())) / T(RAND_MAX))) + min;
}

template <typename T>
inline constexpr T Math::rad(T degrees) noexcept
{
    return degrees * (T(M_PI) / T(180));
}

template <typename T>
inline constexpr T Math::degree(T rad) noexcept
{
    return rad * (180.0f / M_PI);
}

// mag
template <typename V>
inline f32 Math::magnitudeSqrt(const V& v) noexcept
{
    return dot(v, v);
}

template <typename V>
inline f32 Math::magnitude(const V& v) noexcept
{
    return std::sqrt(magnitudeSqrt(v));
}

template <typename V>
inline V Math::normalize(const V& v) noexcept
{
    f32 magSq = magnitudeSqrt(v);
    if (magSq > 1e-10f)
    {
        f32 invMag = 1.0f / std::sqrt(magSq);
        return v * invMag;
    }
    return type_traits<V>::zero;
}

template <typename T>
inline const T& Math::min(const T& lhs, const T& rhs) noexcept
{
    return (rhs < lhs) ? rhs : lhs;
}

template <typename T>
inline const T& Math::max(const T& lhs, const T& rhs) noexcept
{
    return (lhs < rhs) ? rhs : lhs;
}

template <typename T>
inline T Math::mix(const T& rhs, const T& lhs, f32 f) noexcept
{
    return (1.0f - f) * rhs + f * lhs;
}

template <typename T>
inline T Math::lerp(const T& rhs, const T& lhs, f32 t) noexcept
{
    return lhs + (rhs - lhs) * t;
}


template <typename T>
inline constexpr void decompose(
        const mat4<T>& mat,
        vector3<T>& position,
        quaternion<T>& rotation,
        vector3<T>& scale) noexcept
{
    auto col0 = mat[0];
    auto col1 = mat[1];
    auto col2 = mat[2];
    auto col3 = mat[3];

    position =
        { mat[3][0], mat[3][1], mat[3][2] };

    scale =
    {
        magnitude(col0),
        magnitude(col1),
        magnitude(col2)
    };

    col0 /= scale.x;
    col1 /= scale.y;
    col2 /= scale.z;


    Matrix4x4 m =
    {
        {
            {col0.x,   col0.y,   col0.z,   0.0f},
            {col1.x,   col1.y,   col1.z,   0.0f},
            {col2.x,   col2.y,   col2.z,   0.0f},
            {0.0f,     0.0f,     0.0f,     0.0f},
        }
    };

    rotation = Math::normalize<Quaternion>(Math::Mat4ToQuat(m));
}


template <typename T>
inline constexpr void Math::decompose(
    const mat4<T>& mat,
    vector3<T>& position,
    quaternion<T>& rotation,
    vector3<T>& scale) noexcept
{
    // Translation
    position.x = mat[3][0];
    position.y = mat[3][1];
    position.z = mat[3][2];

    // Extract basis vectors
    Vector4 xAxis = mat[0];
    Vector4 yAxis = mat[1];
    Vector4 zAxis = mat[2];

    // Scale
    scale.x = Math::magnitude(xAxis);
    scale.y = Math::magnitude(yAxis);
    scale.z = Math::magnitude(zAxis);

    // Avoid division by zero
    if (scale.x != T(0))
        xAxis /= scale.x;
    if (scale.y != T(0))
        yAxis /= scale.y;
    if (scale.z != T(0))
        zAxis /= scale.z;

    // Math::Mat4ToQuat
    const T m00 = xAxis.x;
    const T m01 = xAxis.y;
    const T m02 = xAxis.z;

    const T m10 = yAxis.x;
    const T m11 = yAxis.y;
    const T m12 = yAxis.z;

    const T m20 = zAxis.x;
    const T m21 = zAxis.y;
    const T m22 = zAxis.z;

    const T trace = m00 + m11 + m22;

    // W
    if (trace > T(0))
    {
        T s = sqrt(trace + T(1)) * T(2);

        rotation.w = T(0.25) * s;
        rotation.x = (m12 - m21) / s;
        rotation.y = (m20 - m02) / s;
        rotation.z = (m01 - m10) / s;
    }
    else if (m00 > m11 && m00 > m22) // X
    {
        T s = sqrt(T(1) + m00 - m11 - m22) * T(2);

        rotation.w = (m12 - m21) / s;
        rotation.x = T(0.25) * s;
        rotation.y = (m01 + m10) / s;
        rotation.z = (m02 + m20) / s;
    }
    else if (m11 > m22) // Y
    {
        T s = sqrt(T(1) + m11 - m00 - m22) * T(2);

        rotation.w = (m20 - m02) / s;
        rotation.x = (m01 + m10) / s;
        rotation.y = T(0.25) * s;
        rotation.z = (m12 + m21) / s;
    }
    else // Z
    {
        T s = sqrt(T(1) + m22 - m00 - m11) * T(2);

        rotation.w = (m01 - m10) / s;
        rotation.x = (m02 + m20) / s;
        rotation.y = (m12 + m21) / s;
        rotation.z = T(0.25) * s;
    }

    rotation = Math::normalize(rotation);
}


