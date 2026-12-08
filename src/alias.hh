#pragma once

#include <cassert>
#include <cstdint>
#include <cstddef>

#include <type_traits>

namespace x69
{
	// std::size_t
	typedef intptr_t isize;
	typedef uintptr_t usize;

	// floating point
	typedef float f32;
	typedef double f64;

	// signed integer
	typedef std::int8_t i8;
	typedef std::int16_t i16;
	typedef std::int32_t i32;
	typedef std::int64_t i64;

	// unsigned integer
	typedef std::uint8_t u8;
	typedef std::uint16_t u16;
	typedef std::uint32_t u32;
	typedef std::uint64_t u64;

	// for LLDB debugger
	typedef unsigned long long WORD;
	typedef unsigned      char byte;

	static_assert(sizeof(i8) == 1);
	static_assert(sizeof(i16) == 2);
	static_assert(sizeof(i32) == 4);
	static_assert(sizeof(i64) == 8);

	static_assert(sizeof(u8) == 1);
	static_assert(sizeof(u16) == 2);
	static_assert(sizeof(u32) == 4);
	static_assert(sizeof(u64) == 8);

	static_assert(sizeof(f32) == 4);
	static_assert(sizeof(f64) == 8);

#ifdef POISON
	#if defined(__clang__)
		// #pragma clang poison size_t
		// #pragma clang poison int8_t
		// #pragma clang poison int16_t
		// #pragma clang poison int32_t
		// #pragma clang poison int64_t
		// #pragma clang poison uint8_t
		// #pragma clang poison uint16_t
		// #pragma clang poison uint32_t
		// #pragma clang poison uint64_t
	#elif defined(__GNUC__)
		// #pragma GCC poison size_t
		// #pragma GCC poison int8_t
		// #pragma GCC poison int16_t
		// #pragma GCC poison int32_t
		// #pragma GCC poison int64_t
		// #pragma GCC poison uint8_t
		// #pragma GCC poison uint16_t
		// #pragma GCC poison uint32_t
		// #pragma GCC poison uint64_t
	#elif defined(_MSC_VER)
		// #pragma warning(error : 4995)
		// #pragma deprecated(size_t)
		// #pragma deprecated(int8_t)
		// #pragma deprecated(int16_t)
		// #pragma deprecated(int32_t)
		// #pragma deprecated(int64_t)
		// #pragma deprecated(uint8_t)
		// #pragma deprecated(uint16_t)
		// #pragma deprecated(uint32_t)
		// #pragma deprecated(uint64_t)
	#endif
#endif

	#define typeᵃʳᵍˢ template <typename...> typename

	#define constructᶜᵒᵖʸ(_T) constexpr _T(const _T& lval) noexcept
	#define constructᵐᵒᵛᵉ(_T) constexpr _T(/*&*/ _T&& rval) noexcept

	#define assignmentᶜᵒᵖʸ(_T) constexpr auto operator=(const _T& lval) noexcept -> _T&
	#define assignmentᵐᵒᵛᵉ(_T) constexpr auto operator=(/*&*/ _T&& rval) noexcept -> _T&

	#define NEW_TYPE(_name, _type, ...) struct _name final : public new_t<_name, _type> \
	{                                                                                   \
	    /* ~ inherit constructor(s) ~ */                                                \
	    using new_t<_name, _type>::new_t;                                               \
	    /*┌*\───────────────────────\*┐*/                                               \
	    /*│*/      __VA_ARGS__      /*│*/                                               \
	    /*└*\───────────────────────\*┘*/                                               \
	}                                                                                   \

	template <typename _, typename T> requires std::is_fundamental_v<T> class alignas(T) new_t
	{
		template <typename I, typename U> requires std::is_fundamental_v<U> friend class new_t;

		// new type value member
		std::remove_cvref_t<T> ε;

	public:

		constexpr new_t
		(
			decltype(ε) _ε
		)
		noexcept : ε {_ε} {}

		constexpr  new_t() noexcept = default;
		constexpr ~new_t() noexcept = default;

		   constexpr operator const T&() const noexcept { return ε; }
		// constexpr operator /*&*/ T&() /*&*/ noexcept { return ε; }

		constexpr auto operator!() const noexcept -> bool requires requires { !ε; } { return (!ε); }
		constexpr auto operator+() const noexcept -> _    requires requires { +ε; } { return (+ε); }
		constexpr auto operator-() const noexcept -> _    requires requires { -ε; } { return (-ε); }
		constexpr auto operator~() const noexcept -> _    requires requires { ~ε; } { return (~ε); }

		constexpr auto operator++(int) noexcept -> _ requires requires { ε++; } { const _ copy {ε}; ++ε; return copy; }
		constexpr auto operator--(int) noexcept -> _ requires requires { ε--; } { const _ copy {ε}; --ε; return copy; }

		constexpr auto operator++(   ) noexcept -> _& requires requires { ++ε; } { ++ε; return static_cast<_&>(*this); }
		constexpr auto operator--(   ) noexcept -> _& requires requires { --ε; } { --ε; return static_cast<_&>(*this); }

		// (T {:?} T) → T

		constexpr auto operator<(_ rhs) const noexcept -> bool { return ε < rhs.ε; }
		constexpr auto operator>(_ rhs) const noexcept -> bool { return ε > rhs.ε; }

		constexpr auto operator==(_ rhs) const noexcept -> bool { return ε == rhs.ε; }
		constexpr auto operator!=(_ rhs) const noexcept -> bool { return ε != rhs.ε; }
		constexpr auto operator<=(_ rhs) const noexcept -> bool { return ε <= rhs.ε; }
		constexpr auto operator>=(_ rhs) const noexcept -> bool { return ε >= rhs.ε; }

		constexpr auto operator+(_ rhs) const noexcept -> _ { return _(ε + rhs.ε); }
		constexpr auto operator-(_ rhs) const noexcept -> _ { return _(ε - rhs.ε); }
		constexpr auto operator*(_ rhs) const noexcept -> _ { return _(ε * rhs.ε); }
		constexpr auto operator/(_ rhs) const noexcept -> _ { return _(ε / rhs.ε); }
		constexpr auto operator%(_ rhs) const noexcept -> _ { return _(ε % rhs.ε); }
		constexpr auto operator&(_ rhs) const noexcept -> _ { return _(ε & rhs.ε); }
		constexpr auto operator|(_ rhs) const noexcept -> _ { return _(ε | rhs.ε); }
		constexpr auto operator^(_ rhs) const noexcept -> _ { return _(ε ^ rhs.ε); }

		constexpr auto operator<<(_ rhs) const noexcept -> _ { return _(ε << rhs.ε); }
		constexpr auto operator>>(_ rhs) const noexcept -> _ { return _(ε >> rhs.ε); }

		// (T {:=} T) → T

		constexpr auto operator+=(_ rhs) noexcept -> _& { ε += rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator-=(_ rhs) noexcept -> _& { ε -= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator*=(_ rhs) noexcept -> _& { ε *= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator/=(_ rhs) noexcept -> _& { ε /= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator%=(_ rhs) noexcept -> _& { ε %= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator&=(_ rhs) noexcept -> _& { ε &= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator|=(_ rhs) noexcept -> _& { ε |= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator^=(_ rhs) noexcept -> _& { ε ^= rhs.ε; return static_cast<_&>(*this); }

		constexpr auto operator<<=(_ rhs) noexcept -> _& { ε <<= rhs.ε; return static_cast<_&>(*this); }
		constexpr auto operator>>=(_ rhs) noexcept -> _& { ε >>= rhs.ε; return static_cast<_&>(*this); }

		// (T {:?} ?) → T

		constexpr auto operator<(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε < rhs; } { return ε < rhs; }
		constexpr auto operator>(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε > rhs; } { return ε > rhs; }

		constexpr auto operator==(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε == rhs; } { return ε == rhs; }
		constexpr auto operator!=(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε != rhs; } { return ε != rhs; }
		constexpr auto operator<=(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε <= rhs; } { return ε <= rhs; }
		constexpr auto operator>=(auto rhs) const noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε >= rhs; } { return ε >= rhs; }

		constexpr auto operator+(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε + rhs; } { return _(ε + rhs); }
		constexpr auto operator-(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε - rhs; } { return _(ε - rhs); }
		constexpr auto operator*(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε * rhs; } { return _(ε * rhs); }
		constexpr auto operator/(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε / rhs; } { return _(ε / rhs); }
		constexpr auto operator%(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε % rhs; } { return _(ε % rhs); }
		constexpr auto operator&(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε & rhs; } { return _(ε & rhs); }
		constexpr auto operator|(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε | rhs; } { return _(ε | rhs); }
		constexpr auto operator^(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε ^ rhs; } { return _(ε ^ rhs); }

		constexpr auto operator<<(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε << rhs; } { return _(ε << rhs); }
		constexpr auto operator>>(auto rhs) const noexcept -> _ requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε >> rhs; } { return _(ε >> rhs); }

		// (T {:=} ?) → T

		constexpr auto operator+=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε += rhs; } { ε += rhs; return static_cast<_&>(*this); }
		constexpr auto operator-=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε -= rhs; } { ε -= rhs; return static_cast<_&>(*this); }
		constexpr auto operator*=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε *= rhs; } { ε *= rhs; return static_cast<_&>(*this); }
		constexpr auto operator/=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε /= rhs; } { ε /= rhs; return static_cast<_&>(*this); }
		constexpr auto operator%=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε %= rhs; } { ε %= rhs; return static_cast<_&>(*this); }
		constexpr auto operator&=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε &= rhs; } { ε &= rhs; return static_cast<_&>(*this); }
		constexpr auto operator|=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε |= rhs; } { ε |= rhs; return static_cast<_&>(*this); }
		constexpr auto operator^=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε ^= rhs; } { ε ^= rhs; return static_cast<_&>(*this); }

		constexpr auto operator<<=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε <<= rhs; } { ε <<= rhs; return static_cast<_&>(*this); }
		constexpr auto operator>>=(auto rhs) noexcept -> _& requires (!std::is_same_v<std::remove_cvref_t<decltype(rhs)>, _>) && requires { ε >>= rhs; } { ε >>= rhs; return static_cast<_&>(*this); }

		// (? {:?} T) → ?

		friend constexpr auto operator<(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs < rhs.ε; } { return lhs < rhs.ε; }
		friend constexpr auto operator>(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs > rhs.ε; } { return lhs > rhs.ε; }

		friend constexpr auto operator==(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs == rhs.ε; } { return lhs == rhs.ε; }
		friend constexpr auto operator!=(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs != rhs.ε; } { return lhs != rhs.ε; }
		friend constexpr auto operator<=(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs <= rhs.ε; } { return lhs <= rhs.ε; }
		friend constexpr auto operator>=(auto lhs, _ rhs) noexcept -> bool requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs >= rhs.ε; } { return lhs >= rhs.ε; }

		friend constexpr auto operator+(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs + rhs.ε; } { return lhs + rhs.ε; }
		friend constexpr auto operator-(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs - rhs.ε; } { return lhs - rhs.ε; }
		friend constexpr auto operator*(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs * rhs.ε; } { return lhs * rhs.ε; }
		friend constexpr auto operator/(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs / rhs.ε; } { return lhs / rhs.ε; }
		friend constexpr auto operator%(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs % rhs.ε; } { return lhs % rhs.ε; }
		friend constexpr auto operator&(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs & rhs.ε; } { return lhs & rhs.ε; }
		friend constexpr auto operator|(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs | rhs.ε; } { return lhs | rhs.ε; }
		friend constexpr auto operator^(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs ^ rhs.ε; } { return lhs ^ rhs.ε; }

		friend constexpr auto operator<<(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs << rhs.ε; } { return lhs << rhs.ε; }
		friend constexpr auto operator>>(auto lhs, _ rhs) noexcept -> decltype(lhs) requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _>) && requires { lhs >> rhs.ε; } { return lhs >> rhs.ε; }

		// (? {:=} T) → ?

		friend constexpr auto operator+=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs += rhs.ε; }) { lhs += rhs.ε; return lhs; }
		friend constexpr auto operator-=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs -= rhs.ε; }) { lhs -= rhs.ε; return lhs; }
		friend constexpr auto operator*=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs *= rhs.ε; }) { lhs *= rhs.ε; return lhs; }
		friend constexpr auto operator/=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs /= rhs.ε; }) { lhs /= rhs.ε; return lhs; }
		friend constexpr auto operator%=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs %= rhs.ε; }) { lhs %= rhs.ε; return lhs; }
		friend constexpr auto operator&=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs &= rhs.ε; }) { lhs &= rhs.ε; return lhs; }
		friend constexpr auto operator|=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs |= rhs.ε; }) { lhs |= rhs.ε; return lhs; }
		friend constexpr auto operator^=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs ^= rhs.ε; }) { lhs ^= rhs.ε; return lhs; }

		friend constexpr auto operator<<=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs <<= rhs.ε; }) { lhs <<= rhs.ε; return lhs; }
		friend constexpr auto operator>>=(auto& lhs, _ rhs) noexcept -> decltype(lhs)& requires (!std::is_same_v<std::remove_cvref_t<decltype(lhs)>, _> && requires { lhs >>= rhs.ε; }) { lhs >>= rhs.ε; return lhs; }
	};

	enum class magic : byte
	{
		N, // of {iterable}
	};

	inline namespace sentinel
	{
		NEW_TYPE(clamp, usize);

		constexpr auto operator-([[maybe_unused]] magic lhs,
		                         [[maybe_unused]] usize rhs) noexcept -> clamp { return clamp {rhs}; }

		constexpr auto operator-([[maybe_unused]] clamp lhs,
		                         [[maybe_unused]] usize rhs) noexcept -> clamp { return {lhs + rhs}; }
	}
}
