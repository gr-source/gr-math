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

std::ostream& operator<<(std::ostream& os, const Vector4& v)
{
    os << std::fixed << std::setprecision(3);

    os << std::setw(12) << v.x
       << std::setw(12) << v.y
       << std::setw(12) << v.z
       << std::setw(12) << v.w;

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
                << "\n";
    }

    std::cout << "\n";
}

int main()
{
    Vector3 start = {39.0f, 89.0f, 10.0f};
    Vector3 end = {98.0f, 9.0f, 185.0f};

    std::cout << "Other: " << Math::cross(start, end) << std::endl;
    return 0;
}



