#pragma once

#define NOMINMAX

#include "../imgui/imgui.h"
#include <cmath>
#include <Windows.h>
#include <stdint.h>

#define PI 3.141592653589793f
#define ISZERO(v) !(v.x && v.y && v.z)

namespace window_res {
    inline int width;
    inline int height;
}

typedef struct _VIEW_MATRIX_T {
    float matrix[4][4];
    float* operator[](int index) {
        return matrix[index];
    }
} VIEW_MATRIX, *PVIEWMATRIX;

struct Vec2 {
    float x, y;

    inline Vec2 operator+(Vec2 other)
    {
        return { x + other.x, y + other.y };
    }

    inline Vec2 operator-(Vec2 other)
    {
        return { x - other.x, y - other.y };
    }

    inline Vec2 operator*(float factor) {
        return { x * factor, y * factor };
    }

    inline ImVec2 toImVec2() 
    {
        return ImVec2(x, y);
    }

    inline float length() {
        return sqrt(pow(x, 2) + pow(y, 2));
    }

    inline Vec2 normalize() {
        float len = length();
        if (len > 0) {
            x = x / len;
            y = y / len;
        }
        return { x, y };
    }

    inline Vec2 rotate(float theta) {
        float th = theta * (PI / 180.0f);
        Vec2 col1(cosf(th), sinf(th));
        Vec2 col2(-sinf(th), cosf(th));
        return { x * col1.x + y * col1.y, x * col2.x + y*col2.y };
    }
};

struct Vec3 {
    float x, y, z;

    inline float length() {
        return sqrt(pow(x,2) + pow(y,2) + pow(z,2));
    }

    inline float getDistance(Vec3 const& other) {
        return Vec3{ x - other.x, y - other.y, z - other.z }.length();
    }

    inline Vec3 operator-(Vec3 const& op2) {
        return Vec3{ x - op2.x, y - op2.y, z - op2.z };
    }

    inline Vec3 operator+(Vec3 op2) {
        return Vec3{ x + op2.x, y + op2.y, z + op2.z };
    }
    
    inline Vec3 const& operator/(float divisor) {
        return Vec3{ x/divisor, y/divisor, z/divisor };
    }

    inline Vec3 const& operator*(float factor) {
        return Vec3{ x*factor, y*factor, z*factor };
    }

    inline bool const& operator==(Vec3& other) {
        return ((x == other.x) && (y == other.y) && (z == other.z));
    }

    inline Vec3 const& toAngles() {
        return Vec3{
            //sin is opposite/hypot 
            -atanf(z/hypot(x, y))*(180.0f/PI),
            //tan is op/adj
            atan2f(y,x)*(180.0f/PI),
            0.0f
        };
    }

    inline Vec3 const& fromAngles() {
        float pitch = x * (PI / 180.0f);
        float yaw = y * (PI / 180.0f);
        return Vec3{
            cos(yaw) * cos(pitch),
            sin(yaw) * cos(pitch),
            sin(pitch)
        };
    }

    bool world2screen(VIEW_MATRIX& vMatrix, _Out_ Vec2* out) {
        float X, Y, W, screenx, screeny;
        X = vMatrix[0][0]*x + vMatrix[0][1]*y + vMatrix[0][2]*z + vMatrix[0][3];
        Y = vMatrix[1][0]*x + vMatrix[1][1]*y + vMatrix[1][2]*z + vMatrix[1][3];
        W = vMatrix[3][0]*x + vMatrix[3][1]*y + vMatrix[3][2]*z + vMatrix[3][3];

        X /= W;
        Y /= W;

        screenx = window_res::width;
        screeny = window_res::height;

        out->x = screenx*(1 + X)*0.5;
        out->y = screeny*(1 - Y)*0.5;
    
        if (W < 0.01f || (out->x > screenx || out->x < 0) || (out->y > screeny ||out->y < 0)) return false;

        return true;
    }

    inline Vec3 normalize()
    {
        Vec3 vec;
        float lenght = this->length();

        if (lenght) {
            vec.x = x / lenght;
            vec.y = y / lenght;
            vec.z = z / lenght;
        }
        else {
            vec.x = vec.y = 0.f;
            vec.z = 1.0f;
        }
        return vec;
    }
};

inline ImColor floatToColor(float* v)
{
    return ImColor(v[0], v[1], v[2], v[3]);
}

inline Vec3 crossProduct(const Vec3& a, const Vec3& b) {
    return Vec3{a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

inline float Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec2 toVec2(ImVec2 vec) {
    return { vec.x, vec.y };
}