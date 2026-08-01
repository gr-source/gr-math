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

template<typename T>
void PrintMatrix(const mat4<T>& m)
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            std::cout
                << m[col][row]
                << "\t";
        }

        std::cout << '\n';
    }
}

std::ostream& operator <<(std::ostream& os, const Vector3& v)
{
    os << v.x << " " << v.y << " " << v.z;
    return os;
}

std::istream& operator >>(std::istream& is, Vector3& v)
{
    is >> v.x >> v.y >> v.z;
    return is;
}

int main()
{
    Matrix4x4 childLocalModel =
        Math::CreateTRS(
                { 3.0f, 4.0f, 5.0f },
                type_traits<Quaternion>::identity,
                { 7.0f, 8.0f, 9.0f }
            );


    Matrix4x4 parentWorldModel =
        Math::CreateTRS(
                { 4.0f, 2.0f, 9.0f },
                type_traits<Quaternion>::identity,
                { 1.0f, 1.0f, 8.0f }
            );


    Matrix4x4 worldChildModel =
        parentWorldModel * childLocalModel;

    std::cout << "===== Child Local =====" << std::endl;
    PrintMatrix(childLocalModel);

    std::cout << "===== Parent World Model =====" << std::endl;
    PrintMatrix(parentWorldModel);

    std::cout << "===== Child Local =====" << std::endl;
    PrintMatrix(worldChildModel);
}



