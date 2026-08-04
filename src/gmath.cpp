#include "gmath.hpp"

#include <algorithm>

/* ========== distance ========== */
template <>
f32 Math::distance(const Vector3& lhs, const Vector3& rhs)
{
    return length(rhs - lhs);
}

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
Quaternion Math::lookRotation(const Vector3& forward, const Vector3& up)
{
    const Vector3 right = Math::normalize(Math::cross(forward, up));
    const Vector3 upward = Math::normalize(Math::cross(right, forward));

    Matrix4x4 result = type_traits<Matrix4x4>::identity;
    result[0][0] = right.x;
    result[0][1] = right.y;
    result[0][2] = right.z;
    
    result[1][0] = upward.x;
    result[1][1] = upward.y;
    result[1][2] = upward.z;

    result[2][0] = -forward.x;
    result[2][1] = -forward.y;
    result[2][2] = -forward.z;

    return Mat4ToQuat(result);
}

Quaternion Math::Mat4ToQuat(
        const Matrix4x4 &mat)
{
    f32 trace = mat[0][0] + mat[1][1] + mat[2][2];

    Quaternion q = type_traits<Quaternion>::identity;

    if (trace > 0)
    {
        f32 s = sqrtf(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (mat[1][2] - mat[2][1]) / s;
        q.y = (mat[2][0] - mat[0][2]) / s;
        q.z = (mat[0][1] - mat[1][0]) / s;
    } else if ((mat[0][0] > mat[1][1]) && (mat[0][0] > mat[2][2]))
    {
        f32 s = sqrtf(1.0f + mat[0][0] - mat[1][1] - mat[2][2]) * 2.0f;
        q.w = (mat[1][2] - mat[2][1]) / s;
        q.x = 0.25f * s;
        q.y = (mat[0][1] + mat[1][0]) / s;
        q.z = (mat[0][2] + mat[2][0]) / s;
    } else if (mat[1][1] > mat[2][2])
    {
        f32 s = sqrtf(1.0f + mat[1][1] - mat[0][0] - mat[2][2]) * 2.0f;
        q.w = (mat[2][0] - mat[0][2]) / s;
        q.x = (mat[0][1] + mat[1][0]) / s;
        q.y = 0.25f * s;
        q.z = (mat[1][2] + mat[2][1]) / s;
    } else
    {
        f32 s = sqrtf(1.0f + mat[2][2] - mat[0][0] - mat[1][1]) * 2.0f;
        q.w = (mat[0][1] - mat[1][0]) / s;
        q.x = (mat[0][2] + mat[2][0]) / s;
        q.y = (mat[1][2] + mat[2][1]) / s;
        q.z = 0.25f * s;
    }
    return q;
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
    Vector3 angles;

    // X - Pitch
    float sinX = 2.0f * (q.w * q.x + q.y * q.z);
    float cosX = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);

    angles.x = std::atan2(sinX, cosX);


    // Y - Yaw
    float sinY = 2.0f * (q.w * q.y - q.z * q.x);

    sinY = std::clamp(sinY, -1.0f, 1.0f);

    angles.y = std::asin(sinY);


    // Z - Roll
    float sinZ = 2.0f * (q.w * q.z + q.x * q.y);
    float cosZ = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);

    angles.z = std::atan2(sinZ, cosZ);

    return angles;
}


template <>
Quaternion Math::inverse(const Quaternion& q)
{
    float lengthSq = Math::lengthSq(q);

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

// TODO: Da pra otimizar mas vou fazer um algoritimo pra isso, manualmente é chato
// Eu peguei o code original aqui:: https://stackoverflow.com/questions/1148309/inverting-a-4x4-matrix
// Não vale apena fazer do zero ksksk
template <>
Matrix4x4 Math::inverse(const Matrix4x4& m)
{
    Matrix4x4 inv =
        type_traits<Matrix4x4>::identity;

    inv[0][0] = m[1][1]  * m[2][2] * m[3][3] - 
             m[1][1]  * m[2][3] * m[3][2] - 
             m[2][1]  * m[1][2]  * m[3][3] + 
             m[2][1]  * m[1][3]  * m[3][2] +
             m[3][1] * m[1][2]  * m[2][3] - 
             m[3][1] * m[1][3]  * m[2][2];

    inv[1][0] = -m[1][0]  * m[2][2] * m[3][3] + 
              m[1][0]  * m[2][3] * m[3][2] + 
              m[2][0]  * m[1][2]  * m[3][3] - 
              m[2][0]  * m[1][3]  * m[3][2] - 
              m[3][0] * m[1][2]  * m[2][3] + 
              m[3][0] * m[1][3]  * m[2][2];

    inv[2][0] = m[1][0]  * m[2][1] * m[3][3] - 
             m[1][0]  * m[2][3] * m[3][1] - 
             m[2][0]  * m[1][1] * m[3][3] + 
             m[2][0]  * m[1][3] * m[3][1] + 
             m[3][0] * m[1][1] * m[2][3] - 
             m[3][0] * m[1][3] * m[2][1];

    inv[3][0] = -m[1][0]  * m[2][1] * m[3][2] + 
               m[1][0]  * m[2][2] * m[3][1] +
               m[2][0]  * m[1][1] * m[3][2] - 
               m[2][0]  * m[1][2] * m[3][1] - 
               m[3][0] * m[1][1] * m[2][2] + 
               m[3][0] * m[1][2] * m[2][1];

    inv[0][1] = -m[0][1]  * m[2][2] * m[3][3] + 
              m[0][1]  * m[2][3] * m[3][2] + 
              m[2][1]  * m[0][2] * m[3][3] - 
              m[2][1]  * m[0][3] * m[3][2] - 
              m[3][1] * m[0][2] * m[2][3] + 
              m[3][1] * m[0][3] * m[2][2];

    inv[1][1] = m[0][0]  * m[2][2] * m[3][3] - 
             m[0][0]  * m[2][3] * m[3][2] - 
             m[2][0]  * m[0][2] * m[3][3] + 
             m[2][0]  * m[0][3] * m[3][2] + 
             m[3][0] * m[0][2] * m[2][3] - 
             m[3][0] * m[0][3] * m[2][2];

    inv[2][1] = -m[0][0]  * m[2][1] * m[3][3] + 
              m[0][0]  * m[2][3] * m[3][1] + 
              m[2][0]  * m[0][1] * m[3][3] - 
              m[2][0]  * m[0][3] * m[3][1] - 
              m[3][0] * m[0][1] * m[2][3] + 
              m[3][0] * m[0][3] * m[2][1];

    inv[3][1] = m[0][0]  * m[2][1] * m[3][2] - 
              m[0][0]  * m[2][2] * m[3][1] - 
              m[2][0]  * m[0][1] * m[3][2] + 
              m[2][0]  * m[0][2] * m[3][1] + 
              m[3][0] * m[0][1] * m[2][2] - 
              m[3][0] * m[0][2] * m[2][1];

    inv[0][2] = m[0][1]  * m[1][2] * m[3][3] - 
             m[0][1]  * m[1][3] * m[3][2] - 
             m[1][1]  * m[0][2] * m[3][3] + 
             m[1][1]  * m[0][3] * m[3][2] + 
             m[3][1] * m[0][2] * m[1][3] - 
             m[3][1] * m[0][3] * m[1][2];

    inv[1][2] = -m[0][0]  * m[1][2] * m[3][3] + 
              m[0][0]  * m[1][3] * m[3][2] + 
              m[1][0]  * m[0][2] * m[3][3] - 
              m[1][0]  * m[0][3] * m[3][2] - 
              m[3][0] * m[0][2] * m[1][3] + 
              m[3][0] * m[0][3] * m[1][2];

    inv[2][2] = m[0][0]  * m[1][1] * m[3][3] - 
              m[0][0]  * m[1][3] * m[3][1] - 
              m[1][0]  * m[0][1] * m[3][3] + 
              m[1][0]  * m[0][3] * m[3][1] + 
              m[3][0] * m[0][1] * m[1][3] - 
              m[3][0] * m[0][3] * m[1][1];

    inv[3][2] = -m[0][0]  * m[1][1] * m[3][2] + 
               m[0][0]  * m[1][2] * m[3][1] + 
               m[1][0]  * m[0][1] * m[3][2] - 
               m[1][0]  * m[0][2] * m[3][1] - 
               m[3][0] * m[0][1] * m[1][2] + 
               m[3][0] * m[0][2] * m[1][1];

    inv[0][3] = -m[0][1] * m[1][2] * m[2][3] + 
              m[0][1] * m[1][3] * m[2][2] + 
              m[1][1] * m[0][2] * m[2][3] - 
              m[1][1] * m[0][3] * m[2][2] - 
              m[2][1] * m[0][2] * m[1][3] + 
              m[2][1] * m[0][3] * m[1][2];

    inv[1][3] = m[0][0] * m[1][2] * m[2][3] - 
             m[0][0] * m[1][3] * m[2][2] - 
             m[1][0] * m[0][2] * m[2][3] + 
             m[1][0] * m[0][3] * m[2][2] + 
             m[2][0] * m[0][2] * m[1][3] - 
             m[2][0] * m[0][3] * m[1][2];

    inv[2][3] = -m[0][0] * m[1][1] * m[2][3] + 
               m[0][0] * m[1][3] * m[2][1] + 
               m[1][0] * m[0][1] * m[2][3] - 
               m[1][0] * m[0][3] * m[2][1] - 
               m[2][0] * m[0][1] * m[1][3] + 
               m[2][0] * m[0][3] * m[1][1];

    inv[3][3] = m[0][0] * m[1][1] * m[2][2] - 
              m[0][0] * m[1][2] * m[2][1] - 
              m[1][0] * m[0][1] * m[2][2] + 
              m[1][0] * m[0][2] * m[2][1] + 
              m[2][0] * m[0][1] * m[1][2] - 
              m[2][0] * m[0][2] * m[1][1];

    float det = m[0][0] * inv[0][0] + m[0][1] * inv[1][0] + m[0][2] * inv[2][0] + m[0][3] * inv[3][0];

    if (det == 0.0f)
        return type_traits<Matrix4x4>::identity;

    det = 1.0f / det;

    for (int col = 0; col < 4; col++)
        inv[col] *= det;

    return inv;
}

// https://en.wikipedia.org/wiki/Transpose
template <>
Matrix4x4 Math::transpose(const Matrix4x4& m)
{
    Matrix4x4 result;
    for (int col=0;col<4;col++)
    {
        for (int row=0;row<4;row++)
        {
            result[col][row] = m[row][col];
        }
    }
    return result;
}

