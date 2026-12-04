module;

#include <cmath>
#include <algorithm>

export module core.math.types:vectorcommon;
export import :common;
export import :vector2;
export import :vector3;
export import :vector4;

import core.math.constants;
import core.math.functions;
import core.defs;
import core.stdtypes;

namespace draco::math {
	template <internal::is_vector TVector>
	using VecOp = internal::ComponentOperation<TVector>::template args<const TVector&>;
	template <internal::is_vector TVector>
	using VecFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32>;
	template <internal::is_vector TVector>
	using FltVecOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&>;
	template <internal::is_vector TVector>
	using VecVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&>;
	template <internal::is_vector TVector>
	using VecVecFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&, const f32>;
	template <internal::is_vector TVector>
	using VecFltVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32, const TVector&>;
	template <internal::is_vector TVector>
	using FltVecVecOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&, const TVector&>;
	template <internal::is_vector TVector>
	using VecFltFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32, const f32>;
	template <internal::is_vector TVector>
	using FltVecFltOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&, const f32>;
	template <internal::is_vector TVector>
	using FltFltVecOp = internal::ComponentOperation<TVector>::template args<const f32, const f32, const TVector&>;
	template <internal::is_vector TVector>
	using VecVecVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&, const TVector&>;
}

export namespace draco::math {
    // Returns squared magnitude
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr f32 length_sq(const TVector& v) noexcept {
        return dot(v, v);
    }

	template f32 length_sq(const Vector2& v);
	template f32 length_sq(const Vector3& v);
	template f32 length_sq(const Vector4& v);

    // Returns magnitude
	template <internal::is_vector TVector>
    [[nodiscard]] f32 length(const TVector& v) noexcept {
        return std::sqrt(length_sq(v));
    }

	template f32 length(const Vector2& v);
	template f32 length(const Vector3& v);
	template f32 length(const Vector4& v);

    // Return squared distance between two vectors
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr f32 distance_sq(const TVector& a, const TVector& b) noexcept {
        return length_sq(a - b);
    }

	template f32 distance_sq(const Vector2& a, const Vector2& b);
	template f32 distance_sq(const Vector3& a, const Vector3& b);
	template f32 distance_sq(const Vector4& a, const Vector4& b);

    // Returns distance between two vectors
	template <internal::is_vector TVector>
    [[nodiscard]] f32 distance(const TVector& a, const TVector& b) noexcept {
        return length(a - b);
    }

	template f32 distance(const Vector2& a, const Vector2& b);
	template f32 distance(const Vector3& a, const Vector3& b);
	template f32 distance(const Vector4& a, const Vector4& b);

    // Safe normalize, checks length
	template <internal::is_vector TVector>
    [[nodiscard]] TVector normalize(const TVector& v) noexcept {
        const f32 len = length(v);

        return (len > CMP_NORMALIZE_TOLERANCE) ? v / len : TVector();
    }

	template Vector2 normalize(const Vector2& v);
	template Vector3 normalize(const Vector3& v);
	template Vector4 normalize(const Vector4& v);
    
    // Faster normalize, it presupposes vector has non-zero length
    // TODO: add check that v is non-zero on debug builds
	template <internal::is_vector TVector>
    [[nodiscard]] TVector normalize_fast(const TVector& v) noexcept {
        return v / length(v);
    }

	template Vector2 normalize_fast(const Vector2& v);
	template Vector3 normalize_fast(const Vector3& v);
	template Vector4 normalize_fast(const Vector4& v);

    // Returns vector projected onto normal
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector project(const TVector& vector, const TVector& normal) noexcept {
        return normal * (dot(vector, normal) / length_sq(normal));
    }

	template Vector2 project(const Vector2& vector, const Vector2& normal);
	template Vector3 project(const Vector3& vector, const Vector3& normal);
	template Vector4 project(const Vector4& vector, const Vector4& normal);

    // Returns a vector reflected off a plane defined by its normal
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector reflect(const TVector& incoming, const TVector& normal) noexcept {
        return incoming - 2.0f * dot(incoming, normal) * normal;
    }

	template Vector2 reflect(const Vector2& incoming, const Vector2& normal);
	template Vector3 reflect(const Vector3& incoming, const Vector3& normal);
	template Vector4 reflect(const Vector4& incoming, const Vector4& normal);

    // Returns the angle between two vectors
	template <internal::is_vector TVector>
    [[nodiscard]] f32 angle(const TVector& a, const TVector& b) noexcept {
        return std::acos(dot(a, b) / (length(a) * length(b)));
    }

	template f32 angle(const Vector2& a, const Vector2& b);
	template f32 angle(const Vector3& a, const Vector3& b);
	template f32 angle(const Vector4& a, const Vector4& b);

    // Returns linear i32erpolation between two vectors
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector lerp(const TVector& from, const TVector& to, const f32 weight) noexcept {
        return VecVecFltOp<TVector>::template call<lerp>(from, to, weight);
    }

	template Vector2 lerp(const Vector2& from, const Vector2& to, const f32 weight);
	template Vector3 lerp(const Vector3& from, const Vector3& to, const f32 weight);
	template Vector4 lerp(const Vector4& from, const Vector4& to, const f32 weight);

    // Returns component-wise minimum
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const Vector2& a, const Vector2& b);
	template Vector3 min(const Vector3& a, const Vector3& b);
	template Vector4 min(const Vector4& a, const Vector4& b);

	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const Vector2& a, const f32 b);
	template Vector3 min(const Vector3& a, const f32 b);
	template Vector4 min(const Vector4& a, const f32 b);

	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector min(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const f32 a, const Vector2& b);
	template Vector3 min(const f32 a, const Vector3& b);
	template Vector4 min(const f32 a, const Vector4& b);

    // Returns the vector with the smaller length
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector min_length(const TVector& a, const TVector& b) noexcept {
        return length_sq(a) < length_sq(b) ? a : b;
    }

	template Vector2 min_length(const Vector2& a, const Vector2& b);
	template Vector3 min_length(const Vector3& a, const Vector3& b);
	template Vector4 min_length(const Vector4& a, const Vector4& b);

    // Returns a vector in the same direction whose length is bounded above by the given value.
	template <internal::is_vector TVector>
    [[nodiscard]] TVector min_length(const TVector& a, const f32 b) noexcept {
        const f32 len_sq = length_sq(a);
        
        if (len_sq > b * b) {
            return a * (b / std::sqrt(len_sq));
        } else {
            return a;
        }
    }

	template Vector2 min_length(const Vector2& a, const f32 b);
	template Vector3 min_length(const Vector3& a, const f32 b);
	template Vector4 min_length(const Vector4& a, const f32 b);

	template <internal::is_vector TVector>
    [[nodiscard]] TVector min_length(const f32 a, const TVector& b) noexcept {
        return min_length(b, a);
    }

	template Vector2 min_length(const f32 a, const Vector2& b);
	template Vector3 min_length(const f32 a, const Vector3& b);
	template Vector4 min_length(const f32 a, const Vector4& b);

    // Returns component-wise maximum
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const Vector2& a, const Vector2& b);
	template Vector3 max(const Vector3& a, const Vector3& b);
	template Vector4 max(const Vector4& a, const Vector4& b);

	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const Vector2& a, const f32 b);
	template Vector3 max(const Vector3& a, const f32 b);
	template Vector4 max(const Vector4& a, const f32 b);

	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector max(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const f32 a, const Vector2& b);
	template Vector3 max(const f32 a, const Vector3& b);
	template Vector4 max(const f32 a, const Vector4& b);

    // Returns the vector with the larger length
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector max_length(const TVector& a, const TVector& b) noexcept {
        return length_sq(a) > length_sq(b) ? a : b;
    }

	template Vector2 max_length(const Vector2& a, const Vector2& b);
	template Vector3 max_length(const Vector3& a, const Vector3& b);
	template Vector4 max_length(const Vector4& a, const Vector4& b);

    // Returns a vector in the same direction whose length is bounded below by the given value. Returns the 0 vector if the vector is too small to be normalized.
	template <internal::is_vector TVector>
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

	template Vector2 max_length(const Vector2& a, const f32 b);
	template Vector3 max_length(const Vector3& a, const f32 b);
	template Vector4 max_length(const Vector4& a, const f32 b);

	template <internal::is_vector TVector>
    [[nodiscard]] TVector max_length(const f32 a, const TVector& b) noexcept {
        return max_length(b, a);
    }

	template Vector2 max_length(const f32 a, const Vector2& b);
	template Vector3 max_length(const f32 a, const Vector3& b);
	template Vector4 max_length(const f32 a, const Vector4& b);

    // Clamps each component of x to the range [x_min, x_max]. Presupposes x_min <= x_max.
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const TVector& x_min, const TVector& x_max) noexcept {
        return VecVecVecOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

	template Vector2 clamp(const Vector2& x, const Vector2& x_min, const Vector2& x_max);
	template Vector3 clamp(const Vector3& x, const Vector3& x_min, const Vector3& x_max);
	template Vector4 clamp(const Vector4& x, const Vector4& x_min, const Vector4& x_max);

	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const f32 x_min, const f32 x_max) noexcept {
        return VecFltFltOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

	template Vector2 clamp(const Vector2& x, const f32 x_min, const f32 x_max);
	template Vector3 clamp(const Vector3& x, const f32 x_min, const f32 x_max);
	template Vector4 clamp(const Vector4& x, const f32 x_min, const f32 x_max);

    // Clamps the length of the vector to the range [x_min, x_max]. Presupposes x_min <= x_max. Returns the 0 vector if the vector is too small to be normalized.
	template <internal::is_vector TVector>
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

	template Vector2 clamp_length(const Vector2& v, const f32 x_min, const f32 x_max);
	template Vector3 clamp_length(const Vector3& v, const f32 x_min, const f32 x_max);
	template Vector4 clamp_length(const Vector4& v, const f32 x_min, const f32 x_max);

    // Returns component-wise absolute value
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector abs(const TVector& v) noexcept {
        return VecOp<TVector>::template call<abs>(v);
    }

	template Vector2 abs(const Vector2& v);
	template Vector3 abs(const Vector3& v);
	template Vector4 abs(const Vector4& v);

    // Returns component-wise floor
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector floor(const TVector& v) noexcept {
        return VecOp<TVector>::template call<floor>(v);
    }

	template Vector2 floor(const Vector2& v);
	template Vector3 floor(const Vector3& v);
	template Vector4 floor(const Vector4& v);

    // Returns component-wise ceiling
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector ceil(const TVector& v) noexcept {
        return VecOp<TVector>::template call<ceil>(v);
    }

	template Vector2 ceil(const Vector2& v);
	template Vector3 ceil(const Vector3& v);
	template Vector4 ceil(const Vector4& v);

    // Returns component-wise truncation
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector trunc(const TVector& v) noexcept {
        return VecOp<TVector>::template call<trunc>(v);
    }

	template Vector2 trunc(const Vector2& v);
	template Vector3 trunc(const Vector3& v);
	template Vector4 trunc(const Vector4& v);

    // Returns component-wise round
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector round(const TVector& v) noexcept {
        return VecOp<TVector>::template call<round>(v);
    }

	template Vector2 round(const Vector2& v);
	template Vector3 round(const Vector3& v);
	template Vector4 round(const Vector4& v);

    // Returns component-wise sign. Note that -0 still returns 0
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr TVector sign(const TVector& v) noexcept {
        return VecOp<TVector>::template call<sign>(v);
    }

	template Vector2 sign(const Vector2& v);
	template Vector3 sign(const Vector3& v);
	template Vector4 sign(const Vector4& v);

    // Returns true if the vectors are approximately equal
	template <internal::is_vector TVector>
    [[nodiscard]] constexpr bool approx_eq(const TVector& a, const TVector& b) noexcept {
        return distance_sq(a, b) < CMP_EPSILON2;
    }

	template bool approx_eq(const Vector2& a, const Vector2& b);
	template bool approx_eq(const Vector3& a, const Vector3& b);
	template bool approx_eq(const Vector4& a, const Vector4& b);
}