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
    vector3<T> cross(const vector3<T>& lhs, const vector3<T>& rhs) noexcept;

    template <typename T>
    T dot(const vector2<T>& lhs, const vector2<T>& rhs) noexcept;

    template <typename T>
    T dot(const vector3<T>& lhs, const vector3<T>& rhs) noexcept;

    template <typename T>
    T dot(const vector4<T>& lhs, const vector4<T>& rhs) noexcept;

    template <typename T>
    T dot(const quaternion<T>& lhs, const quaternion<T>& rhs) noexcept;

    template <typename T>
    f32 lengthSq(const T &v) noexcept;

    template <typename T>
    f32 length(const T &v) noexcept;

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
    const T& lerp(const T& rhs, const T& lhs, f32 t) noexcept;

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
    Quaternion lookRotation(const Vector3& forward, const Vector3& up);

    Quaternion Mat4ToQuat(
            const Matrix4x4 &mat);

    Quaternion angleAxis(f32 angle, const Vector3& axis);

    Quaternion euler(const Vector3& axis);

    Quaternion slerp(const Quaternion& lhs, const Quaternion& rhs, f32 t);

    Vector3 eulerAngles(const Quaternion& q);

    template <typename T>
    T inverse(const T& m);

    template <typename T>
    T transpose(const T& m);

    template <typename T>
    void decompose(
        const mat4<T>& mat,
        vector3<T>& position,
        quaternion<T>& rotation,
        vector3<T>& scale) noexcept;

    template <typename T>
    vector3<T> transform_point(const mat4<T>& lhs, const vector3<T>& rhs) noexcept;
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

// Fonte: https://en.wikipedia.org/wiki/Cross_product
template <typename T>
inline vector3<T> Math::cross(const vector3<T>& lhs, const vector3<T>& rhs) noexcept
{
    return {
        lhs.y * rhs.z - lhs.z * rhs.y,
        lhs.z * rhs.x - lhs.x * rhs.z,
        lhs.x * rhs.y - lhs.y * rhs.x
    };
}

/* ========== dot product ========== */
template <typename T>
inline T Math::dot(const vector2<T>& lhs, const vector2<T>& rhs) noexcept
{
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

template <typename T>
inline T Math::dot(const vector3<T>& lhs, const vector3<T>& rhs) noexcept
{
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

template <typename T>
inline T Math::dot(const vector4<T>& lhs, const vector4<T>& rhs) noexcept
{
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z + lhs.w * rhs.w;
}

template <typename T>
inline T Math::dot(const quaternion<T>& lhs, const quaternion<T>& rhs) noexcept
{
    return lhs.w * rhs.w + lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

// mag
template <typename V>
inline f32 Math::lengthSq(const V& v) noexcept
{
    return dot(v, v);
}

template <typename V>
inline f32 Math::length(const V& v) noexcept
{
    return std::sqrt(lengthSq(v));
}

template <typename V>
inline V Math::normalize(const V& v) noexcept
{
    f32 magSq = lengthSq(v);
    if (magSq > 1e-10f)
    {
        f32 invMag = 1.0f / std::sqrt(magSq);
        return v * invMag;
    }
    return type_traits<V>::zero;
}

template <>
inline Quaternion Math::normalize(const Quaternion& q) noexcept
{
    f32 magSq = lengthSq(q);
    if (magSq > 1e-10f)
    {
        f32 invMag = 1.0f / std::sqrt(magSq);
        return q * invMag;
    }
    return type_traits<Quaternion>::identity;
}

/* ========== distance ========== */
template <typename T>
inline f32 Math::distance(const T& lhs, const T& rhs)
{
    return length(rhs - lhs);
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
inline const T& Math::lerp(const T& rhs, const T& lhs, f32 t) noexcept
{
    return lhs + (rhs - lhs) * t;
}

template <typename T>
inline void Math::decompose(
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
    vector4<T> xAxis = mat[0];
    vector4<T> yAxis = mat[1];
    vector4<T> zAxis = mat[2];

    // Scale
    scale.x = Math::length(xAxis);
    scale.y = Math::length(yAxis);
    scale.z = Math::length(zAxis);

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


template <typename T>
inline vector3<T> Math::transform_point(const mat4<T>& lhs, const vector3<T>& rhs) noexcept
{
    return
    {
        lhs[0].x * rhs.x + lhs[1].x * rhs.y + lhs[2].x * rhs.z + lhs[3].x,
        lhs[0].y * rhs.x + lhs[1].y * rhs.y + lhs[2].y * rhs.z + lhs[3].y,
        lhs[0].z * rhs.x + lhs[1].z * rhs.y + lhs[2].z * rhs.z + lhs[3].z
    };
}


