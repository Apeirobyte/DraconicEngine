module;

#include <cmath>
#include <algorithm>
#include <format>

export module core.math.types:vectorcommon;
export import :defs;
export import :internal;
export import :vector2;
export import :vector3;
export import :vector4;

import core.math.constants;
import core.math.functions;
import core.defs;
import core.stdtypes;

namespace draco::math {
	template <is_vector TVector>
	using VecOp = ComponentOperation<TVector>::template args<const TVector&>;
	template <is_vector TVector>
	using VecFltOp = ComponentOperation<TVector>::template args<const TVector&, const f32>;
	template <is_vector TVector>
	using FltVecOp = ComponentOperation<TVector>::template args<const f32, const TVector&>;
	template <is_vector TVector>
	using VecVecOp = ComponentOperation<TVector>::template args<const TVector&, const TVector&>;
	template <is_vector TVector>
	using VecVecFltOp = ComponentOperation<TVector>::template args<const TVector&, const TVector&, const f32>;
	template <is_vector TVector>
	using VecFltVecOp = ComponentOperation<TVector>::template args<const TVector&, const f32, const TVector&>;
	template <is_vector TVector>
	using FltVecVecOp = ComponentOperation<TVector>::template args<const f32, const TVector&, const TVector&>;
	template <is_vector TVector>
	using VecFltFltOp = ComponentOperation<TVector>::template args<const TVector&, const f32, const f32>;
	template <is_vector TVector>
	using FltVecFltOp = ComponentOperation<TVector>::template args<const f32, const TVector&, const f32>;
	template <is_vector TVector>
	using FltFltVecOp = ComponentOperation<TVector>::template args<const f32, const f32, const TVector&>;
	template <is_vector TVector>
	using VecVecVecOp = ComponentOperation<TVector>::template args<const TVector&, const TVector&, const TVector&>;
}

export namespace draco::math {
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator+(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<[](f32 a, f32 b){ return a + b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator+(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<[](f32 a, f32 b){ return a + b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator+(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<[](f32 a, f32 b){ return a + b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator-(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<[](f32 a, f32 b){ return a - b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator-(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<[](f32 a, f32 b){ return a - b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator-(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<[](f32 a, f32 b){ return a - b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator*(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<[](f32 a, f32 b){ return a * b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator*(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<[](f32 a, f32 b){ return a * b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator*(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<[](f32 a, f32 b){ return a * b; }>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator/(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<[](f32 a, f32 b){ return a / b; }>(a, b);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator/(const TVector& a, const f32 b) noexcept {
        return a * (1.0f / b);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector operator/(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<[](f32 a, f32 b){ return a / b; }>(a, b);
    }

    // Returns squared magnitude
	template <is_vector TVector>
    [[nodiscard]] constexpr f32 length_sq(const TVector& v) noexcept {
        return dot(v, v);
    }

    // Returns magnitude
	template <is_vector TVector>
    [[nodiscard]] f32 length(const TVector& v) noexcept {
        return std::sqrt(length_sq(v));
    }

    // Return squared distance between two vectors
	template <is_vector TVector>
    [[nodiscard]] constexpr f32 distance_sq(const TVector& a, const TVector& b) noexcept {
        return length_sq(a - b);
    }

    // Returns distance between two vectors
	template <is_vector TVector>
    [[nodiscard]] f32 distance(const TVector& a, const TVector& b) noexcept {
        return length(a - b);
    }

    // Safe normalize, checks length
	template <is_vector TVector>
    [[nodiscard]] TVector normalize(const TVector& v) noexcept {
        const f32 len = length(v);

        return (len > CMP_NORMALIZE_TOLERANCE) ? v / len : TVector();
    }
    
    // Faster normalize, it presupposes vector has non-zero length
    // TODO: add check that v is non-zero on debug builds
	template <is_vector TVector>
    [[nodiscard]] TVector normalize_fast(const TVector& v) noexcept {
        return v / length(v);
    }

    // Returns vector projected onto normal
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector project(const TVector& vector, const TVector& normal) noexcept {
        return normal * (dot(vector, normal) / length_sq(normal));
    }

    // Returns a vector reflected off a plane defined by its normal
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector reflect(const TVector& incoming, const TVector& normal) noexcept {
        return incoming - 2.0f * dot(incoming, normal) * normal;
    }

    // Returns the angle between two vectors
	template <is_vector TVector>
    [[nodiscard]] f32 angle(const TVector& a, const TVector& b) noexcept {
        return std::acos(dot(a, b) / (length(a) * length(b)));
    }

    // Returns linear interpolation between two vectors
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const TVector& from, const TVector& to, const f32 weight) noexcept {
        return VecVecFltOp<TVector>::template call<lerp>(from, to, weight);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const TVector& from, const f32 to, const TVector& weight) noexcept {
        return VecFltVecOp<TVector>::template call<lerp>(from, to, weight);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const f32 from, const TVector& to, const TVector& weight) noexcept {
        return FltVecVecOp<TVector>::template call<lerp>(from, to, weight);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const TVector& from, const f32 to, const f32 weight) noexcept {
        return VecFltFltOp<TVector>::template call<lerp>(from, to, weight);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const f32 from, const TVector& to, const f32 weight) noexcept {
        return FltVecFltOp<TVector>::template call<lerp>(from, to, weight);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const f32 from, const f32 to, const TVector& weight) noexcept {
        return FltFltVecOp<TVector>::template call<lerp>(from, to, weight);
    }
    
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const TVector& from, const TVector& to, const TVector& weight) noexcept {
        return VecVecVecOp<TVector>::template call<lerp>(from, to, weight);
    }

    // Returns component-wise minimum
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<min>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<min>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector min(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<min>(a, b);
    }

    // Returns the vector with the smaller length
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector min_length(const TVector& a, const TVector& b) noexcept {
        return length_sq(a) < length_sq(b) ? a : b;
    }

    // Returns a vector in the same direction whose length is bounded above by the given value.
	template <is_vector TVector>
    [[nodiscard]] TVector min_length(const TVector& a, const f32 b) noexcept {
        const f32 len_sq = length_sq(a);
        
        if (len_sq > b * b) {
            return a * (b / std::sqrt(len_sq));
        } else {
            return a;
        }
    }

	template <is_vector TVector>
    [[nodiscard]] TVector min_length(const f32 a, const TVector& b) noexcept {
        return min_length(b, a);
    }

    // Returns component-wise maximum
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<max>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<max>(a, b);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector max(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<max>(a, b);
    }

    // Returns the vector with the larger length
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector max_length(const TVector& a, const TVector& b) noexcept {
        return length_sq(a) > length_sq(b) ? a : b;
    }

    // Returns a vector in the same direction whose length is bounded below by the given value. Returns the 0 vector if the vector is too small to be normalized.
	template <is_vector TVector>
    [[nodiscard]] TVector max_length(const TVector& a, const f32 b) noexcept {
        const f32 len_sq = length_sq(a);
        
        if (len_sq <= CMP_NORMALIZE_TOLERANCE2) {
            return TVector();
        } else if (len_sq < b * b) {
            return a * (b / std::sqrt(len_sq));
        } else {
            return a;
        }
    }

	template <is_vector TVector>
    [[nodiscard]] TVector max_length(const f32 a, const TVector& b) noexcept {
        return max_length(b, a);
    }

    // Clamps each component of x to the range [x_min, x_max]. Presupposes x_min <= x_max.
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const TVector& x_min, const TVector& x_max) noexcept {
        return VecVecVecOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

	template <is_vector TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const f32 x_min, const f32 x_max) noexcept {
        return VecFltFltOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

    // Clamps the length of the vector to the range [x_min, x_max]. Presupposes x_min <= x_max. Returns the 0 vector if the vector is too small to be normalized.
	template <is_vector TVector>
    [[nodiscard]] TVector clamp_length(const TVector& v, const f32 x_min, const f32 x_max) noexcept {
        const f32 len_sq = length_sq(v);
        
        if (len_sq <= CMP_NORMALIZE_TOLERANCE2) {
            return TVector();
        } else if (len_sq < x_min * x_min) {
            return v * (x_min / std::sqrt(len_sq));
        } else if (len_sq > x_max * x_max) {
            return v * (x_max / std::sqrt(len_sq));
        } else {
            return v;
        }
    }

    // Returns component-wise absolute value
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector abs(const TVector& v) noexcept {
        return VecOp<TVector>::template call<abs>(v);
    }

    // Returns component-wise floor
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector floor(const TVector& v) noexcept {
        return VecOp<TVector>::template call<floor>(v);
    }

    // Returns component-wise ceiling
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector ceil(const TVector& v) noexcept {
        return VecOp<TVector>::template call<ceil>(v);
    }

    // Returns component-wise truncation
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector trunc(const TVector& v) noexcept {
        return VecOp<TVector>::template call<trunc>(v);
    }

    // Returns component-wise round
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector round(const TVector& v) noexcept {
        return VecOp<TVector>::template call<round>(v);
    }

    // Returns component-wise sign. Note that -0 still returns 0
	template <is_vector TVector>
    [[nodiscard]] constexpr TVector sign(const TVector& v) noexcept {
        return VecOp<TVector>::template call<sign>(v);
    }

    // Returns true if the vectors are approximately equal
	template <is_vector TVector>
    [[nodiscard]] constexpr bool approx_eq(const TVector& a, const TVector& b) noexcept {
        return distance_sq(a, b) < CMP_EPSILON2;
    }
}

export namespace std {
    template <draco::math::is_vector TVector>
    struct formatter<TVector> : formatter<draco::f32> {
        auto format(const TVector& v, format_context& ctx) const {
            ctx.advance_to(format_to(ctx.out(), "{{"));

            for (draco::i32 i = 0; i < TVector::size; ++i) {
                if (i) ctx.advance_to(format_to(ctx.out(), ", "));
                ctx.advance_to(formatter<draco::f32>::format(v[i], ctx));
            }

            return format_to(ctx.out(), "}}");
        }
    };
}