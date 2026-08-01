#include <cstdio>
#include <iomanip>
#include <ios>
#include <iostream>
#include <chrono>
#include <ostream>

#include "../include/gr-math/gmath.hpp"

class FunctionTimer
{
public:
    FunctionTimer(const std::string& name) :
        m_name(name),
        m_start(std::chrono::steady_clock::now())
    {}

    ~FunctionTimer()
    {
        auto end =
                std::chrono::steady_clock::now();

            auto duration =
                std::chrono::duration<double, std::milli>(
                    end - m_start);

            std::cout
                << m_name
                << ": "
                << std::fixed
                << std::setprecision(3)
                << duration.count()
                << " ms\n";
    }


private:
    std::chrono::steady_clock::time_point m_start;

    std::string m_name;
};

bool gluInvertMatrix(const float m[16], float invOut[16])
{
    float inv[16], det;
    int i;

    inv[0] = m[5]  * m[10] * m[15] - 
             m[5]  * m[11] * m[14] - 
             m[9]  * m[6]  * m[15] + 
             m[9]  * m[7]  * m[14] +
             m[13] * m[6]  * m[11] - 
             m[13] * m[7]  * m[10];

    inv[4] = -m[4]  * m[10] * m[15] + 
              m[4]  * m[11] * m[14] + 
              m[8]  * m[6]  * m[15] - 
              m[8]  * m[7]  * m[14] - 
              m[12] * m[6]  * m[11] + 
              m[12] * m[7]  * m[10];

    inv[8] = m[4]  * m[9] * m[15] - 
             m[4]  * m[11] * m[13] - 
             m[8]  * m[5] * m[15] + 
             m[8]  * m[7] * m[13] + 
             m[12] * m[5] * m[11] - 
             m[12] * m[7] * m[9];

    inv[12] = -m[4]  * m[9] * m[14] + 
               m[4]  * m[10] * m[13] +
               m[8]  * m[5] * m[14] - 
               m[8]  * m[6] * m[13] - 
               m[12] * m[5] * m[10] + 
               m[12] * m[6] * m[9];

    inv[1] = -m[1]  * m[10] * m[15] + 
              m[1]  * m[11] * m[14] + 
              m[9]  * m[2] * m[15] - 
              m[9]  * m[3] * m[14] - 
              m[13] * m[2] * m[11] + 
              m[13] * m[3] * m[10];

    inv[5] = m[0]  * m[10] * m[15] - 
             m[0]  * m[11] * m[14] - 
             m[8]  * m[2] * m[15] + 
             m[8]  * m[3] * m[14] + 
             m[12] * m[2] * m[11] - 
             m[12] * m[3] * m[10];

    inv[9] = -m[0]  * m[9] * m[15] + 
              m[0]  * m[11] * m[13] + 
              m[8]  * m[1] * m[15] - 
              m[8]  * m[3] * m[13] - 
              m[12] * m[1] * m[11] + 
              m[12] * m[3] * m[9];

    inv[13] = m[0]  * m[9] * m[14] - 
              m[0]  * m[10] * m[13] - 
              m[8]  * m[1] * m[14] + 
              m[8]  * m[2] * m[13] + 
              m[12] * m[1] * m[10] - 
              m[12] * m[2] * m[9];

    inv[2] = m[1]  * m[6] * m[15] - 
             m[1]  * m[7] * m[14] - 
             m[5]  * m[2] * m[15] + 
             m[5]  * m[3] * m[14] + 
             m[13] * m[2] * m[7] - 
             m[13] * m[3] * m[6];

    inv[6] = -m[0]  * m[6] * m[15] + 
              m[0]  * m[7] * m[14] + 
              m[4]  * m[2] * m[15] - 
              m[4]  * m[3] * m[14] - 
              m[12] * m[2] * m[7] + 
              m[12] * m[3] * m[6];

    inv[10] = m[0]  * m[5] * m[15] - 
              m[0]  * m[7] * m[13] - 
              m[4]  * m[1] * m[15] + 
              m[4]  * m[3] * m[13] + 
              m[12] * m[1] * m[7] - 
              m[12] * m[3] * m[5];

    inv[14] = -m[0]  * m[5] * m[14] + 
               m[0]  * m[6] * m[13] + 
               m[4]  * m[1] * m[14] - 
               m[4]  * m[2] * m[13] - 
               m[12] * m[1] * m[6] + 
               m[12] * m[2] * m[5];

    inv[3] = -m[1] * m[6] * m[11] + 
              m[1] * m[7] * m[10] + 
              m[5] * m[2] * m[11] - 
              m[5] * m[3] * m[10] - 
              m[9] * m[2] * m[7] + 
              m[9] * m[3] * m[6];

    inv[7] = m[0] * m[6] * m[11] - 
             m[0] * m[7] * m[10] - 
             m[4] * m[2] * m[11] + 
             m[4] * m[3] * m[10] + 
             m[8] * m[2] * m[7] - 
             m[8] * m[3] * m[6];

    inv[11] = -m[0] * m[5] * m[11] + 
               m[0] * m[7] * m[9] + 
               m[4] * m[1] * m[11] - 
               m[4] * m[3] * m[9] - 
               m[8] * m[1] * m[7] + 
               m[8] * m[3] * m[5];

    inv[15] = m[0] * m[5] * m[10] - 
              m[0] * m[6] * m[9] - 
              m[4] * m[1] * m[10] + 
              m[4] * m[2] * m[9] + 
              m[8] * m[1] * m[6] - 
              m[8] * m[2] * m[5];

    det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];

    if (det == 0)
        return false;

    det = 1.0 / det;

    for (i = 0; i < 16; i++)
        invOut[i] = inv[i] * det;

    return true;
}

std::ostream& operator <<(std::ostream& os, const Vector3& v)
{
    os << v.x << "\t" << v.y << "\t" << v.z;
    return os;
}

std::istream& operator >>(std::istream& is, Vector3& v)
{
    is >> v.x >> v.y >> v.z;
    return is;
}

std::ostream& operator <<(std::ostream& os, const Vector4& v)
{
    os << v.x << "\t" << v.y << "\t" << v.z << "\t" << v.w;
    return os;
}

std::istream& operator >>(std::istream& is, Vector4& v)
{
    is >> v.x >> v.y >> v.z >> v.w;
    return is;
}

std::ostream& operator <<(std::ostream& os, const Quaternion& q)
{
    os << q.w << "\t" << q.x << "\t" << q.y << "\t" << q.z;
    return os;
}

std::istream& operator >>(std::istream& is, Quaternion& q)
{
    is >> q.w >> q.x >> q.y >> q.z;
    return is;
}

template<typename T>
void PrintMatrix(const mat4<T>& m)
{
    for (int col = 0; col < 4; col++)
    {
            std::cout
                << m[col]
                << "\t\n";
    }

    std::cout << "\n";
}

Matrix4x4 CreateTRS(const Vector3& t, const Quaternion& r, const Vector3& s)
{
    std::cout << "T: " << t << std::endl;
    std::cout << "R: " << r << std::endl;
    std::cout << "S: " << s << std::endl;
    return Math::CreateTRS(
                t,
                r,
                s
            );
}

int main()
{
    Quaternion rotation = Math::euler({Math::rad(36.0f), 0.0f, Math::rad(-98.0f)});

    Matrix4x4 modelMatrix =
        Math::CreateTRS({0.0f, 0.0f, 0.0f}, rotation, {1.0f, 1.0f, 1.0f});

    std::cout << "===== Model =====\n";
    PrintMatrix(modelMatrix);

    std::cout << "===== Test =====\n";
    auto mat =
        Math::Mat4ToQuat(modelMatrix);

    std::cout << "Orig: " << rotation << "\n";
    std::cout << "Rot: " << mat << "\n";

    std::cout << "===== Decomponse =====\n";
    Vector3 t;
    Quaternion r;
    Vector3 s;

    Math::decompose(modelMatrix, t, r, s);

    std::cout << "T:\t" << t << std::endl;
    std::cout << "R:\t" << r << std::endl;
    std::cout << "S:\t" << s << std::endl;

    return 0;
}



