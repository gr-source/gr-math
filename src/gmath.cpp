#include "gmath.hpp"
#include <algorithm>

/* ========== cross ========== */
template <>
Vector3 Math::cross(const Vector3& rhs, const Vector3& lhs) {
    return {
        (rhs.y * lhs.z) - (rhs.z * lhs.y),
        (rhs.z * lhs.x) - (rhs.x * lhs.z),
        (rhs.x * lhs.y) - (rhs.y * lhs.x)
    };
}

/* ========== dot product ========== */
template <>
f32 Math::dot(const Vector2 &rhs, const Vector2 &lhs) noexcept
{
    return rhs.x * lhs.x + rhs.y * lhs.y;
}

template <>
f32 Math::dot(const Vector3 &rhs, const Vector3 &lhs) noexcept
{
    return rhs.x * lhs.x + rhs.y * lhs.y + rhs.z * lhs.z;
}

template <>
f32 Math::dot(const Vector4 &rhs, const Vector4 &lhs) noexcept
{
    return rhs.x * lhs.x + rhs.y * lhs.y + rhs.z * lhs.z + rhs.w * lhs.w;
}

template <>
f32 Math::dot(const Quaternion &rhs, const Quaternion &lhs) noexcept
{
    return rhs.w * lhs.w + rhs.x * lhs.x + rhs.y * lhs.y + rhs.z * lhs.z;
}

/* ========== distance ========== */
template <>
f32 Math::distance(const Vector3& lhs, const Vector3& rhs) {
    return magnitude(rhs - lhs);
}

/* ========== min ========== */
/*
Vector3 Math::min(const Vector3& rhs, const Vector3& lhs) noexcept
{
    return Math::magnitudeSqrt(rhs);
    return {
        rhs.x < lhs.x ? rhs.x : lhs.x,
        rhs.y < lhs.y ? rhs.y : lhs.y,
        rhs.z < lhs.z ? rhs.z : lhs.z
    };
}
*/

/* ========== max ========== */
/*
Vector3 Math::max(const Vector3& rhs, const Vector3& lhs) noexcept
{
    return {
        rhs.x > lhs.x ? rhs.x : lhs.x,
        rhs.y > lhs.y ? rhs.y : lhs.y,
        rhs.z > lhs.z ? rhs.z : lhs.z
    };
}
*/

/* ========== abs ========== */
template <>
Vector3 Math::abs(const Vector3& rhs)
{
    return {std::abs(rhs.x), std::abs(rhs.y), std::abs(rhs.z)};
}

/* ========== Matrix ========== */
template <>
Matrix4x4 Math::translate(const Vector3& vector)
{
    Matrix4x4 result = type_traits<Matrix4x4>::identity;

    result[3][0] = vector.x;
    result[3][1] = vector.y;
    result[3][2] = vector.z;

    return result;
}

template <>
Matrix3x3 Math::translate(const Vector2& vector)
{
    Matrix3x3 result = type_traits<Matrix3x3>::identity;

    result[2][0] = vector.x;
    result[2][1] = vector.y;

    return result;
}

template <>
Matrix4x4 Math::rotate(const Quaternion& q) noexcept
{
    Matrix4x4 result = type_traits<Matrix4x4>::identity;

    f32 w = q.w;
    f32 x = q.x;
    f32 y = q.y;
    f32 z = q.z;

    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;

    f32 xy = x * y;
    f32 xz = x * z;
    f32 yz = y * z;

    f32 wx = w * x;
    f32 wy = w * y;
    f32 wz = w * z;

    // Coluna 0 (eixo X)
    result[0][0] = (1.0f - 2.0f * (yy + zz));
    result[0][1] = (2.0f * (xy + wz));
    result[0][2] = (2.0f * (xz - wy));
    result[0][3] = 0.0f;


    // Coluna 1 (eixo Y)
    result[1][0] = (2.0f * (xy - wz));
    result[1][1] = (1.0f - 2.0f * (xx + zz));
    result[1][2] = (2.0f * (yz + wx));
    result[1][3] = 0.0f;


    // Coluna 2 (eixo Z)
    result[2][0] = (2.0f * (xz + wy));
    result[2][1] = (2.0f * (yz - wx));
    result[2][2] = (1.0f - 2.0f * (xx + yy));
    result[2][3] = 0.0f;

    return result;
}

template <>
Matrix3x3 Math::rotate(const Quaternion& q) noexcept
{
    Matrix3x3 result = type_traits<Matrix3x3>::identity;
    
    result[0][0] = 1.0f - 2.0f * ((q.y * q.y) + (q.z * q.z));
    result[0][1] = 2.0f * ((q.x * q.y) + (q.z * q.w));

    result[1][0] = 2.0f * ((q.x * q.y) - (q.z * q.w));
    result[1][1] = 1.0f - 2.0f * ((q.x * q.x) + (q.z * q.z));
    return result;
}

template <>
Matrix4x4 Math::scale(const Vector3& vector)
{
    Matrix4x4 result = type_traits<Matrix4x4>::identity;

    result[0][0] = vector.x;
    result[1][1] = vector.y;
    result[2][2] = vector.z;

    return result;
}

template <>
Matrix3x3 Math::scale(const Vector2& vector)
{
    Matrix3x3 result = type_traits<Matrix3x3>::identity;

    result[0][0] = vector.x;
    result[1][1] = vector.y;

    return result;
}

Matrix4x4 Math::CreateTRS(
    const Vector3& position,
    const Quaternion& rotation,
    const Vector3& scale)
{
    Matrix4x4 result = type_traits<Matrix4x4>::identity;

    // Quaternion precisa estar normalizado
    f32 w = rotation.w;
    f32 x = rotation.x;
    f32 y = rotation.y;
    f32 z = rotation.z;

    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;

    f32 xy = x * y;
    f32 xz = x * z;
    f32 yz = y * z;

    f32 wx = w * x;
    f32 wy = w * y;
    f32 wz = w * z;


    // Coluna 0 (eixo X)
    result[0][0] = (1.0f - 2.0f * (yy + zz)) * scale.x;
    result[0][1] = (2.0f * (xy + wz)) * scale.x;
    result[0][2] = (2.0f * (xz - wy)) * scale.x;
    result[0][3] = 0.0f;


    // Coluna 1 (eixo Y)
    result[1][0] = (2.0f * (xy - wz)) * scale.y;
    result[1][1] = (1.0f - 2.0f * (xx + zz)) * scale.y;
    result[1][2] = (2.0f * (yz + wx)) * scale.y;
    result[1][3] = 0.0f;


    // Coluna 2 (eixo Z)
    result[2][0] = (2.0f * (xz + wy)) * scale.z;
    result[2][1] = (2.0f * (yz - wx)) * scale.z;
    result[2][2] = (1.0f - 2.0f * (xx + yy)) * scale.z;
    result[2][3] = 0.0f;


    // Coluna 3 = translação
    result[3][0] = position.x;
    result[3][1] = position.y;
    result[3][2] = position.z;
    result[3][3] = 1.0f;

    return result;
}

Matrix4x4 Math::perspective(f32 fovy, f32 aspect, f32 near, f32 far)
{
    f32 tanHalfFovy = std::tan(fovy / 2.0f);
    
    Matrix4x4 result = type_traits<Matrix4x4>::zero;

    result[0][0] = 1.0f / (aspect * tanHalfFovy);
    result[1][1] = 1.0f / tanHalfFovy;
    result[2][2] = -((far + near) / (far - near));

    result[2][3] = -1.0f;

    result[3][2] = -(2.0f * (far * near) / (far - near));

    return result;
}

Matrix4x4 Math::orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    Matrix4x4 result = type_traits<Matrix4x4>::identity;

    result[0][0] =  2.0f / (right - left);
    result[1][1] =  2.0f / (top   - bottom);
    result[2][2] = -2.0f / (far   - near);

    result[3][0] = -((right + left)   / (right - left));
    result[3][1] = -((top   + bottom) / (top   - bottom));
    result[3][2] = -((far   + near)   / (far   - near));

    return result;
}

// Passei dois dias aqui achando que tava com problema aff, nao tem problema! Te odeio chatgpt, resolvi quando fiz pesquisa
// Eu nao devria usar isso pra cria o CameraSystem
Matrix4x4 Math::lookAt(
        const Vector3& eye,
        const Vector3& center,
        const Vector3& upward
    )
{
    auto forward = Math::normalize(center - eye);
    auto right = Math::normalize(Math::cross(forward, upward));
    auto up = Math::normalize(Math::cross(right, forward));

    Matrix4x4 result = type_traits<Matrix4x4>::identity;
    result[0][0] = right.x;
    result[0][1] = right.y;
    result[0][2] = right.z;
    
    result[1][0] = up.x;
    result[1][1] = up.y;
    result[1][2] = up.z;

    result[2][0] = -forward.x;
    result[2][1] = -forward.y;
    result[2][2] = -forward.z;

    result[3][0] = -Math::dot(right, eye);
    result[3][1] = -Math::dot(up, eye);
    result[3][2] =  Math::dot(forward, eye);
    result[3][3] =  1.0f;

    return result;
}

/*********** Quaternion ***********/
Quaternion Math::Mat4ToQuat(const Matrix4x4 &lhs) {
    f32 trace = lhs[0][0] + lhs[1][1] + lhs[2][2];

    Quaternion q = type_traits<Quaternion>::identity;

    if (trace > 0) {
        f32 s = std::sqrt(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (lhs[2][1] - lhs[1][2]) / s;
        q.y = (lhs[0][2] - lhs[2][0]) / s;
        q.z = (lhs[1][0] - lhs[0][1]) / s;
    } else if ((lhs[0][0] > lhs[1][1]) && (lhs[0][0] > lhs[2][2])) {
        f32 s = std::sqrt(1.0f + lhs[0][0] - lhs[1][1] - lhs[2][2]) * 2.0f;
        q.w = (lhs[2][1] - lhs[1][2]) / s;
        q.x = 0.25f * s;
        q.y = (lhs[0][1] + lhs[1][0]) / s;
        q.z = (lhs[0][2] + lhs[2][0]) / s;
    } else if (lhs[1][1] > lhs[2][2]) {
        f32 s = std::sqrt(1.0f + lhs[1][1] - lhs[0][0] - lhs[2][2]) * 2.0f;
        q.w = (lhs[0][2] - lhs[2][0]) / s;
        q.x = (lhs[0][1] + lhs[1][0]) / s;
        q.y = 0.25f * s;
        q.z = (lhs[1][2] + lhs[2][1]) / s;
    } else {
        f32 s = std::sqrt(1.0f + lhs[2][2] - lhs[0][0] - lhs[1][1]) * 2.0f;
        q.w = (lhs[1][0] - lhs[0][1]) / s;
        q.x = (lhs[0][2] + lhs[2][0]) / s;
        q.y = (lhs[1][2] + lhs[2][1]) / s;
        q.z = 0.25f * s;
    }
    return q;
}

Quaternion Math::lookRotation(const Vector3& forward, const Vector3& up) {
    auto right = Math::normalize(Math::cross(forward, up));
    auto upward = Math::normalize(Math::cross(right, forward));

    Matrix4x4 result = type_traits<Matrix4x4>::identity;
    result[0][0] = right.x;
    result[1][0] = right.y;
    result[2][0] = right.z;

    result[0][1] = upward.x;
    result[1][1] = upward.y;
    result[2][1] = upward.z;

    result[0][2] = -forward.x;
    result[1][2] = -forward.y;
    result[2][2] = -forward.z;

    return Mat4ToQuat(result);
}

Quaternion Math::angleAxis(f32 angle, const Vector3& axis)
{
    f32 halfAngle = angle * 0.5f;
    f32 s = sin(halfAngle);
    
    return { 
        cosf(halfAngle),
        axis.x * s,
        axis.y * s,
        axis.z * s
    };
}

Quaternion Math::euler(const Vector3& euler)
{
    float cx = cos(euler.x * 0.5f);
    float sx = sin(euler.x * 0.5f);

    float cy = cos(euler.y * 0.5f);
    float sy = sin(euler.y * 0.5f);

    float cz = cos(euler.z * 0.5f);
    float sz = sin(euler.z * 0.5f);

    Quaternion q;

    q.w = cx * cy * cz + sx * sy * sz;
    q.x = sx * cy * cz - cx * sy * sz;
    q.y = cx * sy * cz + sx * cy * sz;
    q.z = cx * cy * sz - sx * sy * cz;

    return normalize(q);
}

Quaternion Math::slerp(const Quaternion& lhs, const Quaternion& rhs, f32 t) {
	Quaternion result = lhs;
	f32 c = Math::dot(lhs, rhs);
	if (c < 0.0f) {
		c = -c;
		result = -result;
	}
    
	f32 phi = std::acos(c);
	if (phi > 0.001f) {
		f32 s = std::sin(phi);
		return result * (std::sin((1.0f - t) * phi) / s) + rhs * (std::sin(t * phi) / s);
	}
	return result;
}

Vector3 Math::eulerAngles(const Quaternion& q)
{
    Quaternion lhs = Math::normalize(q);

    Vector3 angles;

    // X - Pitch
    float sinX = 2.0f * (lhs.w * lhs.x + lhs.y * lhs.z);
    float cosX = 1.0f - 2.0f * (lhs.x * lhs.x + lhs.y * lhs.y);

    angles.x = Math::degree(std::atan2(sinX, cosX));


    // Y - Yaw
    float sinY = 2.0f * (lhs.w * lhs.y - lhs.z * lhs.x);

    sinY = std::clamp(sinY, -1.0f, 1.0f);

    angles.y = Math::degree(std::asin(sinY));


    // Z - Roll
    float sinZ = 2.0f * (lhs.w * lhs.z + lhs.x * lhs.y);
    float cosZ = 1.0f - 2.0f * (lhs.y * lhs.y + lhs.z * lhs.z);

    angles.z = Math::degree(std::atan2(sinZ, cosZ));


    return angles;
}


template <>
Quaternion Math::inverse(const Quaternion& q)
{
    float lengthSq = Math::magnitudeSqrt(q);

    if (lengthSq == 0.0f)
        return type_traits<Quaternion>::identity;

    float invLengthSq = 1.0f / lengthSq;

    return {
         q.w * invLengthSq
        -q.x * invLengthSq,
        -q.y * invLengthSq,
        -q.z * invLengthSq
    };
}


