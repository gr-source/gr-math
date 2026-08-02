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
    Vector3 euler =
            { 0.0f, 89.0f, 89.0f };

    std::cout << euler << std::endl;

    euler.x = Math::rad(euler.x);
    euler.y = Math::rad(euler.y);
    euler.z = Math::rad(euler.z);

    std::cout << "Rad: " << euler << std::endl;

    Quaternion rotation =
        Math::euler(
                euler
            );

    auto degress = Math::eulerAngles(rotation);
    std::cout << degress << std::endl;

    degress.x = Math::degree(degress.x);
    degress.y = Math::degree(degress.y);
    degress.z = Math::degree(degress.z);

    std::cout << degress << std::endl;

    return 0;
}



