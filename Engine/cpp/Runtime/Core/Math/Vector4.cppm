module;

#include <cmath>
#include <format>
#include "Runtime/Platform/intrinsics.h"

export module core.math.types:vector4;
//export import :vectorcommon;
export import :common;

import core.math.constants;
import core.math.functions;
import core.defs;
import core.stdtypes;

export namespace draco::math {
    // assertions
    static_assert(sizeof(Vector4) == 16, "Vector4 must be 16 bytes");
    static_assert(alignof(Vector4) == 16, "Vector4 must be 16-byte aligned");
    static_assert(trivial<Vector4>, "Vector4 must be trivial");
    static_assert(std::is_standard_layout_v<Vector4>, "Vector4 must be standard layout");

    // constructors
    [[nodiscard]] constexpr Vector4::Vector4(const f32 n) noexcept
        : x{n}, y{n}, z{n}, w{n} { }

    [[nodiscard]] constexpr Vector4::Vector4(const f32 x, const f32 y, const f32 z, const f32 w) noexcept
        : x{x}, y{y}, z{z}, w{w} { }

    [[nodiscard]] constexpr Vector4::Vector4(const Vector2& xy) noexcept
        : x{xy.x}, y{xy.y}, z{0.0f}, w{0.0f} { }

    [[nodiscard]] constexpr Vector4::Vector4(const Vector2& xy, const f32 z, const f32 w) noexcept
        : x{xy.x}, y{xy.y}, z{z}, w{w} { }

    [[nodiscard]] constexpr Vector4::Vector4(const f32 x, const Vector2& yz, const f32 w) noexcept
        : x{x}, y{yz.x}, z{yz.y}, w{w} { }

    [[nodiscard]] constexpr Vector4::Vector4(const f32 x, const f32 y, const Vector2& zw) noexcept
        : x{x}, y{y}, z{zw.x}, w{zw.y} { }

    [[nodiscard]] constexpr Vector4::Vector4(const Vector2& xy, const Vector2& zw) noexcept
        : x{xy.x}, y{xy.y}, z{zw.x}, w{zw.y} { }

    [[nodiscard]] constexpr Vector4::Vector4(const Vector3& xyz, const f32 w) noexcept
        : x{xyz.x}, y{xyz.y}, z{xyz.z}, w{w} { }

    [[nodiscard]] constexpr Vector4::Vector4(const f32 x, const Vector3& yzw) noexcept
        : x{x}, y{yzw.x}, z{yzw.y}, w{yzw.z} { }
    
    // static
    [[nodiscard]] constexpr Vector4 Vector4::xAxis(const f32 x) noexcept {
        return { x, 0.0f, 0.0f, 0.0f };
    }

    [[nodiscard]] constexpr Vector4 Vector4::yAxis(const f32 y) noexcept {
        return { 0.0f, y, 0.0f, 0.0f };
    }

    [[nodiscard]] constexpr Vector4 Vector4::zAxis(const f32 z) noexcept {
        return { 0.0f, 0.0f, z, 0.0f };
    }

    [[nodiscard]] constexpr Vector4 Vector4::wAxis(const f32 w) noexcept {
        return { 0.0f, 0.0f, 0.0f, w };
    }

    // element access
    [[nodiscard]] constexpr f32& Vector4::operator[](const i32 i) noexcept {
        if consteval {
            return select(i, x, y, z, w);
        } else { return (&x)[i]; }
    }

    [[nodiscard]] constexpr const f32& Vector4::operator[](const i32 i) const noexcept {
        if consteval {
            return select(i, x, y, z, w);
        } else { return (&x)[i]; }
    }

    // swizzle
    [[nodiscard]] constexpr Vector2 Vector4::operator[](const i32 i0, const i32 i1) const noexcept {
        if consteval {
            return { select(i0, x, y, z, w), select(i1, x, y, z, w) };
        } else {
            return { (&x)[i0], (&x)[i1] };
        }
    }

    [[nodiscard]] constexpr Vector3 Vector4::operator[](const i32 i0, const i32 i1, const i32 i2) const noexcept {
        if consteval {
            return { select(i0, x, y, z, w), select(i1, x, y, z, w), select(i2, x, y, z, w) };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2] };
        }
    }

    [[nodiscard]] constexpr Vector4 Vector4::operator[](const i32 i0, const i32 i1, const i32 i2, const i32 i3) const noexcept {
        if consteval {
            return { select(i0, x, y, z, w), select(i1, x, y, z, w), select(i2, x, y, z, w), select(i3, x, y, z, w)  };
        } else {
            return { (&x)[i0], (&x)[i1], (&x)[i2], (&x)[i3] };
        }
    }

    // operators
    constexpr Vector4& Vector4::operator+=(const Vector4& other) noexcept {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
        return *this;
    }

    constexpr Vector4& Vector4::operator+=(const f32 other) noexcept {
        x += other;
        y += other;
        z += other;
        w += other;
        return *this;
    }

    constexpr Vector4& Vector4::operator-=(const Vector4& other) noexcept {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;
        return *this;
    }

    constexpr Vector4& Vector4::operator-=(const f32 other) noexcept {
        x -= other;
        y -= other;
        z -= other;
        w -= other;
        return *this;
    }

    constexpr Vector4& Vector4::operator*=(const Vector4& other) noexcept {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        w *= other.w;
        return *this;
    }

    constexpr Vector4& Vector4::operator*=(const f32 other) noexcept {
        x *= other;
        y *= other;
        z *= other;
        w *= other;
        return *this;
    }

    constexpr Vector4& Vector4::operator/=(const Vector4& other) noexcept {
        x /= other.x;
        y /= other.y;
        z /= other.z;
        w /= other.w;
        return *this;
    }

    constexpr Vector4& Vector4::operator/=(const f32 other) noexcept {
        const f32 inv = 1.0f / other;
        x *= inv;
        y *= inv;
        z *= inv;
        w *= inv;
        return *this;
    }

    constexpr Vector4& Vector4::operator=(const f32 other) noexcept {
        x = other;
        y = other;
        z = other;
        w = other;
        return *this;
    }

    [[nodiscard]] constexpr Vector4 Vector4::operator+() const noexcept {
        return { x, y, z, w };
    }

    [[nodiscard]] constexpr Vector4 Vector4::operator-() const noexcept {
        return { -x, -y, -z, -w };
    }
    
    [[nodiscard]] constexpr Vector4 operator+(const Vector4& a, const Vector4& b) noexcept {
        return { a.x+b.x, a.y+b.y, a.z+b.z, a.w+b.w };
    }

    [[nodiscard]] constexpr Vector4 operator+(const Vector4& a, const f32 b) noexcept {
        return { a.x+b, a.y+b, a.z+b, a.w+b };
    }

    [[nodiscard]] constexpr Vector4 operator+(const f32 a, const Vector4& b) noexcept {
        return b+a;
    }

    [[nodiscard]] constexpr Vector4 operator-(const Vector4& a, const Vector4& b) noexcept {
        return { a.x-b.x, a.y-b.y, a.z-b.z, a.w-b.w };
    }

    [[nodiscard]] constexpr Vector4 operator-(const Vector4& a, const f32 b) noexcept {
        return { a.x-b, a.y-b, a.z-b, a.w-b };
    }

    [[nodiscard]] constexpr Vector4 operator-(const f32 a, const Vector4& b) noexcept {
        return { a-b.x, a-b.y, a-b.z, a-b.w };
    }

    [[nodiscard]] constexpr Vector4 operator*(const Vector4& a, const Vector4& b) noexcept {
        return { a.x*b.x, a.y*b.y, a.z*b.z, a.w*b.w };
    }

    [[nodiscard]] constexpr Vector4 operator*(const Vector4& a, const f32 b) noexcept {
        return { a.x*b, a.y*b, a.z*b, a.w*b };
    }

    [[nodiscard]] constexpr Vector4 operator*(const f32 a, const Vector4& b) noexcept {
        return b*a;
    }

    [[nodiscard]] constexpr Vector4 operator/(const Vector4& a, const Vector4& b) noexcept {
        return { a.x/b.x, a.y/b.y, a.z/b.z, a.w/b.w };
    }
    
    [[nodiscard]] constexpr Vector4 operator/(const Vector4& a, const f32 b) noexcept {
        return a * (1.0f / b);
    }
    
    [[nodiscard]] constexpr Vector4 operator/(const f32 a, const Vector4& b) noexcept {
        return { a/b.x, a/b.y, a/b.z, a/b.w };
    }

    // functions
    
    // Returns dot product
    [[nodiscard]] constexpr f32 dot(const Vector4& a, const Vector4& b) noexcept {
        if !consteval {
            #if ARCH_X64
                // There's only 4 floats, so SSE is what we will use.
                // If there's a situation with multiple dot calls, we can setup a
                // way to call 8 / 16 / 32 floats, but over-head could upset gains.
                // Be sure it occurs commonly enough to matter here.
                // Shuffle-first reduction worked best here.
                __m128 va = _mm_load_ps(&a.x);
                __m128 vb = _mm_load_ps(&b.x);

                __m128 m = _mm_mul_ps(va, vb);

                __m128 shuf = _mm_movehdup_ps(m);
                __m128 sum  = _mm_add_ps(m, shuf);

                shuf = _mm_movehl_ps(shuf, sum);
                sum = _mm_add_ss(sum, shuf);

                return _mm_cvtss_f32(sum);
            #elif ARCH_ARM64
                const float32x4_t va = vld1q_f32(&a.x);
                const float32x4_t vb = vld1q_f32(&b.x);

                return vaddvq_f32(vmulq_f32(va, vb));
            #endif
        }

        return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;
    }
} // namespace draco::math

export namespace std {
    template<> struct formatter<draco::math::Vector4> : formatter<draco::f32> {
        auto format(const draco::math::Vector4& v, format_context& ctx) const {
            ctx.advance_to(format_to(ctx.out(), "{{"));

            for (draco::i32 i = 0; i < 4; ++i) {
                if (i) ctx.advance_to(format_to(ctx.out(), ", "));
                ctx.advance_to(formatter<draco::f32>::format(v[i], ctx));
            }

            return format_to(ctx.out(), "}}");
        }
    };
}
