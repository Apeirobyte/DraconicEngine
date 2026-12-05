module;

#include <type_traits>
#include <utility>

export module core.math.types:internal;
import :defs;
import core.defs;

namespace draco::math {
    template <typename T>
    concept is_vector = requires(T v) {
        { T()[0] };
		{ T::size };
    };

    template <typename TVector>
    struct ComponentOperation {
        template <auto _ = 0>
		using TComponent = std::remove_reference_t<decltype(TVector()[0])>;

        static constexpr TComponent<> arg_value(const TVector& arg, const i32 i) { return arg[i]; }
        static constexpr TComponent<> arg_value(const TComponent<>& arg, const i32 i) { return arg; }

        template <typename Indices>
        struct func_impl;
    
        template <usize... I>
        struct func_impl<std::index_sequence<I...>> {
            using type = TComponent<>(*)(TComponent<I>...);
        };
    
        template <usize count>
        using func = func_impl<std::make_index_sequence<count>>::type;

        template<typename... TArgs>
        struct args {
            template <func<sizeof...(TArgs)> func>
            static constexpr TVector call(TArgs... args) {
                TVector result;
                for (i32 i = 0; i < TVector::size; ++i) {
                    result[i] = func(arg_value(args, i)...);
                }
                return result;
            }
        };
    };

	template<typename T>
	consteval const T& select(const i32 i, const T& v1, const T& v2) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			default: throw "Index out of range";
		}
	}
	
	template<typename T>
	consteval T& select(const i32 i, T& v1, T& v2) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			default: throw "Index out of range";
		}
	}
	
	template<typename T>
	consteval const T& select(const i32 i, const T& v1, const T& v2, const T& v3) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			case 2:  return v3;
			default: throw "Index out of range";
		}
	}
	
	template<typename T>
	consteval T& select(const i32 i, T& v1, T& v2, T& v3) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			case 2:  return v3;
			default: throw "Index out of range";
		}
	}
	
	template<typename T>
	consteval const T& select(const i32 i, const T& v1, const T& v2, const T& v3, const T& v4) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			case 2:  return v3;
			case 3:  return v4;
			default: throw "Index out of range";
		}
	}
	
	template<typename T>
	consteval T& select(const i32 i, T& v1, T& v2, T& v3, T& v4) {
		switch (i) {
			case 0:  return v1;
			case 1:  return v2;
			case 2:  return v3;
			case 3:  return v4;
			default: throw "Index out of range";
		}
	}
}