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
	template <typename TVector>
	using VecFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32>;
	template <typename TVector>
	using FltVecOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&>;
	template <typename TVector>
	using VecVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&>;
	template <typename TVector>
	using VecVecFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&, const f32>;
	template <typename TVector>
	using VecFltVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32, const TVector&>;
	template <typename TVector>
	using FltVecVecOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&, const TVector&>;
	template <typename TVector>
	using VecFltFltOp = internal::ComponentOperation<TVector>::template args<const TVector&, const f32, const f32>;
	template <typename TVector>
	using FltVecFltOp = internal::ComponentOperation<TVector>::template args<const f32, const TVector&, const f32>;
	template <typename TVector>
	using FltFltVecOp = internal::ComponentOperation<TVector>::template args<const f32, const f32, const TVector&>;
	template <typename TVector>
	using VecVecVecOp = internal::ComponentOperation<TVector>::template args<const TVector&, const TVector&, const TVector&>;
}

export namespace draco::math {
    // Returns component-wise minimum
	template <typename TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const Vector2& a, const Vector2& b);
	template Vector3 min(const Vector3& a, const Vector3& b);
	template Vector4 min(const Vector4& a, const Vector4& b);

	template <typename TVector>
    [[nodiscard]] constexpr TVector min(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const Vector2& a, const f32 b);
	template Vector3 min(const Vector3& a, const f32 b);
	template Vector4 min(const Vector4& a, const f32 b);

	template <typename TVector>
    [[nodiscard]] constexpr TVector min(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<min>(a, b);
    }

	template Vector2 min(const f32 a, const Vector2& b);
	template Vector3 min(const f32 a, const Vector3& b);
	template Vector4 min(const f32 a, const Vector4& b);

    // Returns component-wise maximum
	template <typename TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const TVector& b) noexcept {
        return VecVecOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const Vector2& a, const Vector2& b);
	template Vector3 max(const Vector3& a, const Vector3& b);
	template Vector4 max(const Vector4& a, const Vector4& b);

	template <typename TVector>
    [[nodiscard]] constexpr TVector max(const TVector& a, const f32 b) noexcept {
        return VecFltOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const Vector2& a, const f32 b);
	template Vector3 max(const Vector3& a, const f32 b);
	template Vector4 max(const Vector4& a, const f32 b);

	template <typename TVector>
    [[nodiscard]] constexpr TVector max(const f32 a, const TVector& b) noexcept {
        return FltVecOp<TVector>::template call<max>(a, b);
    }

	template Vector2 max(const f32 a, const Vector2& b);
	template Vector3 max(const f32 a, const Vector3& b);
	template Vector4 max(const f32 a, const Vector4& b);

    // Clamps each component of x to the range [x_min, x_max]. Presupposes x_min <= x_max.
	template <typename TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const TVector& x_min, const TVector& x_max) noexcept {
        return VecVecVecOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

	template Vector2 clamp(const Vector2& x, const Vector2& x_min, const Vector2& x_max);
	template Vector3 clamp(const Vector3& x, const Vector3& x_min, const Vector3& x_max);
	template Vector4 clamp(const Vector4& x, const Vector4& x_min, const Vector4& x_max);

	template <typename TVector>
    [[nodiscard]] constexpr TVector clamp(const TVector& x, const f32 x_min, const f32 x_max) noexcept {
        return VecFltFltOp<TVector>::template call<clamp>(x, x_min, x_max);
    }

	template Vector2 clamp(const Vector2& x, const f32 x_min, const f32 x_max);
	template Vector3 clamp(const Vector3& x, const f32 x_min, const f32 x_max);
	template Vector4 clamp(const Vector4& x, const f32 x_min, const f32 x_max);
}