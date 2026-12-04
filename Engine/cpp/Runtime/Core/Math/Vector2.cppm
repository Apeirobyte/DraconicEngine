module;

#include <cmath>
#include <format>

export module core.math.types:vector2;
//export import :vectorcommon;
export import :common;

import core.math.constants;
import core.math.functions;
import core.defs;
import core.stdtypes;

export namespace draco::math {
    // assertions
    static_assert(sizeof(Vector2) == 8, "Vector2 must be 8 bytes");
    static_assert(alignof(Vector2) == 8, "Vector2 must be 8-byte aligned");
    static_assert(trivial<Vector2>, "Vector2 must be trivial");
    static_assert(std::is_standard_layout_v<Vector2>, "Vector2 must be standard layout");

    // constructors
    [[nodiscard]] constexpr Vector2::Vector2(const f32 n) noexcept
        : x{n}, y{n} { }
    
    [[nodiscard]] constexpr Vector2::Vector2(const f32 x, const f32 y) noexcept
        : x{x}, y{y} { }
        
    [[nodiscard]] constexpr Vector2::Vector2(const Vector3& xy) noexcept
        : x{xy.x}, y{xy.y} { }

    [[nodiscard]] constexpr Vector2::Vector2(const Vector4& xy) noexcept
        : x{xy.x}, y{xy.y} { }
    
    // static
    [[nodiscard]] constexpr Vector2 Vector2::xAxis(const f32 x) noexcept {
        return { x, 0.0f };
    }

    [[nodiscard]] constexpr Vector2 Vector2::yAxis(const f32 y) noexcept {
        return { 0.0f, y };
    }

    [[nodiscard]] Vector2 Vector2::polar(const f32 angle, const f32 radius) noexcept {
        return { radius * std::cos(angle), radius * std::sin(angle) };
    }
    
    // element access
    [[nodiscard]] constexpr f32& Vector2::operator[](const i32 i) noexcept {
        if consteval {
            return select(i, x, y);
        } else {
            return (&x)[i];
        }
    }

    [[nodiscard]] constexpr const f32& Vector2::operator[](const i32 i) const noexcept {
        if consteval {
            return select(i, x, y);
        } else {
            return (&x)[i];
        }
    }

    // swizzle
    [[nodiscard]] constexpr Vector2 Vector2::operator[](const i32 i0, const i32 i1) const noexcept {
        if consteval {
            return { select(i0, x, y), select(i1, x, y) };
        } else {
            return { (&x)[i0], (&x)[i1] };
        }
    }

    [[nodiscard]] constexpr Vector3 Vector2::operator[](const i32 i0, const i32 i1, const i32 i2) const noexcept {
        if consteval {
            return { select(i0, x, y), select(i1, x, y), select(i2, x, y) };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2] };
        }
    }

    [[nodiscard]] constexpr Vector4 Vector2::operator[](const i32 i0, const i32 i1, const i32 i2, const i32 i3) const noexcept {
        if consteval {
            return { select(i0, x, y), select(i1, x, y), select(i2, x, y), select(i3, x, y) };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2], (&x)[i3] };
        }
    }

    // operators
    constexpr Vector2& Vector2::operator+=(const Vector2& other) noexcept {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr Vector2& Vector2::operator+=(const f32 other) noexcept {
        x += other;
        y += other;
        return *this;
    }

    constexpr Vector2& Vector2::operator-=(const Vector2& other) noexcept {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    constexpr Vector2& Vector2::operator-=(const f32 other) noexcept {
        x -= other;
        y -= other;
        return *this;
    }

    constexpr Vector2& Vector2::operator*=(const Vector2& other) noexcept {
        x *= other.x;
        y *= other.y;
        return *this;
    }

    constexpr Vector2& Vector2::operator*=(const f32 other) noexcept {
        x *= other;
        y *= other;
        return *this;
    }

    constexpr Vector2& Vector2::operator/=(const Vector2& other) noexcept {
        x /= other.x;
        y /= other.y;
        return *this;
    }

    constexpr Vector2& Vector2::operator/=(const f32 other) noexcept {
        const f32 inv = 1.0f / other;
        x *= inv;
        y *= inv;
        return *this;
    }

    constexpr Vector2& Vector2::operator=(const f32 other) noexcept {
        x = other;
        y = other;
        return *this;
    }

    [[nodiscard]] constexpr Vector2 Vector2::operator+() const noexcept {
        return { x, y };
    }

    [[nodiscard]] constexpr Vector2 Vector2::operator-() const noexcept {
        return { -x, -y };
    }
    
    [[nodiscard]] constexpr Vector2 operator+(const Vector2& a, const Vector2& b) noexcept {
        return { a.x+b.x, a.y+b.y };
    }

    [[nodiscard]] constexpr Vector2 operator+(const Vector2& a, const f32 b) noexcept {
        return { a.x+b, a.y+b };
    }

    [[nodiscard]] constexpr Vector2 operator+(const f32 a, const Vector2& b) noexcept {
        return b+a;
    }

    [[nodiscard]] constexpr Vector2 operator-(const Vector2& a, const Vector2& b) noexcept {
        return { a.x-b.x, a.y-b.y };
    }

    [[nodiscard]] constexpr Vector2 operator-(const Vector2& a, const f32 b) noexcept {
        return { a.x-b, a.y-b };
    }

    [[nodiscard]] constexpr Vector2 operator-(const f32 a, const Vector2& b) noexcept {
        return { a-b.x, a-b.y };
    }

    [[nodiscard]] constexpr Vector2 operator*(const Vector2& a, const Vector2& b) noexcept {
        return { a.x*b.x, a.y*b.y };
    }

    [[nodiscard]] constexpr Vector2 operator*(const Vector2& a, const f32 b) noexcept {
        return { a.x*b, a.y*b };
    }

    [[nodiscard]] constexpr Vector2 operator*(const f32 a, const Vector2& b) noexcept {
        return b*a;
    }

    [[nodiscard]] constexpr Vector2 operator/(const Vector2& a, const Vector2& b) noexcept {
        return { a.x/b.x, a.y/b.y };
    }
    
    [[nodiscard]] constexpr Vector2 operator/(const Vector2& a, const f32 b) noexcept {
        return a * (1.0f / b);
    }
    
    [[nodiscard]] constexpr Vector2 operator/(const f32 a, const Vector2& b) noexcept {
        return { a/b.x, a/b.y };
    }

    // functions

    // Returns dot product
    [[nodiscard]] constexpr f32 dot(const Vector2& a, const Vector2& b) noexcept {
        return a.x*b.x + a.y*b.y;
    }
}

export namespace std {
    template<> struct formatter<draco::math::Vector2> : formatter<draco::f32> {
        auto format(const draco::math::Vector2& v, format_context& ctx) const {
            ctx.advance_to(format_to(ctx.out(), "{{"));
            ctx.advance_to(formatter<draco::f32>::format(v.x, ctx));
            ctx.advance_to(format_to(ctx.out(), ", "));
            ctx.advance_to(formatter<draco::f32>::format(v.y, ctx));
            return format_to(ctx.out(), "}}");
        }
    };
}