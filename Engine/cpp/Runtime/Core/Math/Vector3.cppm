module;

#include <cmath>
#include <format>

export module core.math.types:vector3;
//export import :vectorcommon;
export import :common;

import core.math.constants;
import core.math.functions;
import core.defs;
import core.stdtypes;

export namespace draco::math {
    // assertions
    static_assert(sizeof(Vector3) == 16, "Vector3 must be 16 bytes");
    static_assert(alignof(Vector3) == 16, "Vector3 must be 16-byte aligned");
    static_assert(trivial<Vector3>, "Vector3 must be trivial");
    static_assert(std::is_standard_layout_v<Vector3>, "Vector3 must be standard layout");

    // constructors
    [[nodiscard]] constexpr Vector3::Vector3(const f32 n) noexcept
        : x{n}, y{n}, z{n} { }

    [[nodiscard]] constexpr Vector3::Vector3(const f32 x, const f32 y, const f32 z) noexcept
        : x{x}, y{y}, z{z} { }

    [[nodiscard]] constexpr Vector3::Vector3(const Vector2& xy, const f32 z) noexcept
        : x{xy.x}, y{xy.y}, z{z} { }

    [[nodiscard]] constexpr Vector3::Vector3(const f32 x, const Vector2& yz) noexcept
        : x{x}, y{yz.x}, z{yz.y} { }

    [[nodiscard]] constexpr Vector3::Vector3(const Vector4& xyz) noexcept
        : x{xyz.x}, y{xyz.y}, z{xyz.z} { }
    
    // static
    [[nodiscard]] constexpr Vector3 Vector3::xAxis(const f32 x) noexcept {
        return { x, 0.0f, 0.0f };
    }

    [[nodiscard]] constexpr Vector3 Vector3::yAxis(const f32 y) noexcept {
        return { 0.0f, y, 0.0f };
    }

    [[nodiscard]] constexpr Vector3 Vector3::zAxis(const f32 z) noexcept {
        return { 0.0f, 0.0f, z };
    }

    [[nodiscard]] Vector3 Vector3::spherical(const f32 azimuth, const f32 inclination, const f32 radius) noexcept {
        const f32 sin_incl = radius * std::sin(inclination);
        return { sin_incl * std::cos(azimuth), radius * std::cos(inclination), sin_incl * std::sin(azimuth) };
    }

    [[nodiscard]] Vector3 Vector3::cylindrical(const f32 angle, const f32 radius, const f32 height) noexcept {
        return { radius * std::cos(angle), height, radius * std::sin(angle) };
    }

    // element access
    [[nodiscard]] constexpr f32& Vector3::operator[](const i32 i) noexcept {
        if consteval {
            return select(i, x, y, z);
        } else { return (&x)[i]; }
    }

    [[nodiscard]] constexpr const f32& Vector3::operator[](const i32 i) const noexcept {
        if consteval {
            return select(i, x, y, z);
        } else { return (&x)[i]; }
    }

    // swizzle
    [[nodiscard]] constexpr Vector2 Vector3::operator[](const i32 i0, const i32 i1) const noexcept {
        if consteval {
            return { select(i0, x, y, z), select(i1, x, y, z) };
        } else {
            return { (&x)[i0], (&x)[i1] };
        }
    }

    [[nodiscard]] constexpr Vector3 Vector3::operator[](const i32 i0, const i32 i1, const i32 i2) const noexcept {
        if consteval {
            return { select(i0, x, y, z), select(i1, x, y, z), select(i2, x, y, z) };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2] };
        }
    }

    [[nodiscard]] constexpr Vector4 Vector3::operator[](const i32 i0, const i32 i1, const i32 i2, const i32 i3) const noexcept {
        if consteval {
            return { select(i0, x, y, z), select(i1, x, y, z), select(i2, x, y, z), select(i3, x, y, z)  };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2], (&x)[i3] };
        }
    }

    // operators
    constexpr Vector3& Vector3::operator+=(const Vector3& other) noexcept {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    constexpr Vector3& Vector3::operator+=(const f32 other) noexcept {
        x += other;
        y += other;
        z += other;
        return *this;
    }

    constexpr Vector3& Vector3::operator-=(const Vector3& other) noexcept {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    constexpr Vector3& Vector3::operator-=(const f32 other) noexcept {
        x -= other;
        y -= other;
        z -= other;
        return *this;
    }

    constexpr Vector3& Vector3::operator*=(const Vector3& other) noexcept {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }

    constexpr Vector3& Vector3::operator*=(const f32 other) noexcept {
        x *= other;
        y *= other;
        z *= other;
        return *this;
    }

    constexpr Vector3& Vector3::operator/=(const Vector3& other) noexcept {
        x /= other.x;
        y /= other.y;
        z /= other.z;
        return *this;
    }

    constexpr Vector3& Vector3::operator/=(const f32 other) noexcept {
        const f32 inv = 1.0f / other;
        x *= inv;
        y *= inv;
        z *= inv;
        return *this;
    }

    constexpr Vector3& Vector3::operator=(const f32 other) noexcept {
        x = other;
        y = other;
        z = other;
        return *this;
    }

    [[nodiscard]] constexpr Vector3 Vector3::operator+() const noexcept {
        return { x, y, z };
    }

    [[nodiscard]] constexpr Vector3 Vector3::operator-() const noexcept {
        return { -x, -y, -z };
    }
    
    [[nodiscard]] constexpr Vector3 operator+(const Vector3& a, const Vector3& b) noexcept {
        return { a.x+b.x, a.y+b.y, a.z+b.z };
    }

    [[nodiscard]] constexpr Vector3 operator+(const Vector3& a, const f32 b) noexcept {
        return { a.x+b, a.y+b, a.z+b };
    }

    [[nodiscard]] constexpr Vector3 operator+(const f32 a, const Vector3& b) noexcept {
        return b+a;
    }

    [[nodiscard]] constexpr Vector3 operator-(const Vector3& a, const Vector3& b) noexcept {
        return { a.x-b.x, a.y-b.y, a.z-b.z };
    }

    [[nodiscard]] constexpr Vector3 operator-(const Vector3& a, const f32 b) noexcept {
        return { a.x-b, a.y-b, a.z-b };
    }

    [[nodiscard]] constexpr Vector3 operator-(const f32 a, const Vector3& b) noexcept {
        return { a-b.x, a-b.y, a-b.z };
    }

    [[nodiscard]] constexpr Vector3 operator*(const Vector3& a, const Vector3& b) noexcept {
        return { a.x*b.x, a.y*b.y, a.z*b.z };
    }

    [[nodiscard]] constexpr Vector3 operator*(const Vector3& a, const f32 b) noexcept {
        return { a.x*b, a.y*b, a.z*b };
    }

    [[nodiscard]] constexpr Vector3 operator*(const f32 a, const Vector3& b) noexcept {
        return b*a;
    }

    [[nodiscard]] constexpr Vector3 operator/(const Vector3& a, const Vector3& b) noexcept {
        return { a.x/b.x, a.y/b.y, a.z/b.z };
    }
    
    [[nodiscard]] constexpr Vector3 operator/(const Vector3& a, const f32 b) noexcept {
        return a * (1.0f / b);
    }
    
    [[nodiscard]] constexpr Vector3 operator/(const f32 a, const Vector3& b) noexcept {
        return { a/b.x, a/b.y, a/b.z };
    }

    // functions

    // Returns dot product
    [[nodiscard]] constexpr f32 dot(const Vector3& a, const Vector3& b) noexcept {
        return a.x*b.x + a.y*b.y + a.z*b.z;
    }

    // Returns cross product
    [[nodiscard]] constexpr Vector3 cross(const Vector3& a, const Vector3& b) noexcept {
        return { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x };
    }
}

export namespace std {
    template<> struct formatter<draco::math::Vector3> : formatter<draco::f32> {
        auto format(const draco::math::Vector3& v, format_context& ctx) const {
            ctx.advance_to(format_to(ctx.out(), "{{"));

            for (draco::i32 i = 0; i < 3; ++i) {
                if (i) ctx.advance_to(format_to(ctx.out(), ", "));
                ctx.advance_to(formatter<draco::f32>::format(v[i], ctx));
            }

            return format_to(ctx.out(), "}}");
        }
    };
}