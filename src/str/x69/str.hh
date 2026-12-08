#pragma once

// ┌──────────────────────────────────────────────────────────────┐
// │ special thanks to facebook's folly::FBString.                │
// │                                                              │
// │ SSO mode uses every bytes of heap string struct using union. │
// │ this was achievable thanks to the very clever memory layout. │
// │                                                              │
// │ for more, watch https://www.youtube.com/watch?v=kPR8h4-qZdk. │
// └──────────────────────────────────────────────────────────────┘

#include <bit>
#include <ios>
#include <array>
#include <tuple>
#include <ranges>
#include <memory>
#include <vector>
#include <variant>
#include <utility>
#include <istream>
#include <ostream>
#include <fstream>
#include <iterator>
#include <optional>
#include <iostream>
#include <algorithm>
#include <type_traits>

#include "../alias.hh"

// inline auto operator>>(std::istream& is, char32_t code) noexcept -> std::istream&;
   inline auto operator<<(std::ostream& os, char32_t code) noexcept -> std::ostream&;

namespace x69
{
	template <typename F, // forward declaration :(
	          typeᵃʳᵍˢ A = std::allocator> class str;
	template <typename F                 > class txt;

	/*──────────────────────────────────────────────────────────────────────────/#┐*/
	NEW_TYPE(codeᵖᵗ, char32_t, constexpr auto lower() const noexcept -> codeᵖᵗ; /*│*/
	                           constexpr auto title() const noexcept -> codeᵖᵗ; /*│*/
	                           constexpr auto upper() const noexcept -> codeᵖᵗ; /*│*/
	                                                                            /*│*/
	                           using cstr_ref = const char32_t(&)[1];           /*│*/
	                           using cstr_mut = /*&*/ char32_t(&)[1];           /*│*/
	                                                                            /*│*/
	                           constexpr operator cstr_ref() const noexcept;    /*│*/
	                           constexpr operator cstr_mut() /*&*/ noexcept;    /*│*/);
	/*──────────────────────────────────────────────────────────────────────────/#┘*/

	#define CODER_AND_DECODER(_unit, _is_variable,                          \
	                                 _is_stateful)                          \
	{                                                                       \
	    static constexpr bool is_variable {_is_variable};                   \
	    static constexpr bool is_stateful {_is_stateful};                   \
	                                                                        \
	    NEW_TYPE(stride, i8);                                               \
	                                                                        \
	    typedef _unit codeᵘᵗ;                                               \
	                                                                        \
	    static constexpr auto /* 𝑓 → code point → abs(len) */               \
	    size([[maybe_unused]] const codeᵖᵗ& code) noexcept -> stride;       \
	    static constexpr auto /* 𝑓 → { buffer } → pos(len) */               \
	    next([[maybe_unused]] const codeᵘᵗ* data) noexcept -> stride;       \
	    static constexpr auto /* 𝑓 → { buffer } → neg(len) */               \
	    back([[maybe_unused]] const codeᵘᵗ* data) noexcept -> stride;       \
	                                                                        \
	    static constexpr auto /* 𝑓 → a code point into { buffer }. */       \
	    encode(const codeᵖᵗ& in, codeᵘᵗ* out, stride dir) noexcept -> void; \
	    static constexpr auto /* 𝑓 → { buffer } into a code point */        \
	    decode(const codeᵘᵗ* in, codeᵖᵗ& out, stride dir) noexcept -> void; \
	}                                                                       \

	// https://en.wikipedia.org/wiki/ASCII
	struct ASCII final
	CODER_AND_DECODER(char, false, false);

	// https://en.wikipedia.org/wiki/UTF-8
	struct UTF_8 final
	CODER_AND_DECODER(char8_t, true, false);

	// https://en.wikipedia.org/wiki/UTF-16
	struct UTF_16 final
	CODER_AND_DECODER(char16_t, true, false);

	// https://en.wikipedia.org/wiki/UTF-32
	struct UTF_32 final
	CODER_AND_DECODER(char32_t, false, false);

	namespace API
	{
		template <typename _, typename F> class cstr
		{
			// shorthand; CODEC's code unit
			typedef typename F::codeᵘᵗ unit;

			template <char S>        class handle;
			template <char S> friend class handle;

			template <char S>        class cursor;
			template <char S> friend class cursor;

			template <long N>        class window;
			template <long N> friend class window;

			// befriend every instantiation thereof of...
			template <typename, typename> friend class cstr;

			constexpr auto _head() const noexcept -> const unit*;
			constexpr auto _tail() const noexcept -> const unit*;

			template <typename... Tᴺ> // befriend concat<?..> := cstr<?>
				requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...)
			friend class /**/ concat; // befriend concat<?..> := cstr<?>

		public:

			// 𝑓 → number of __code unit__(s), excluding {null-term}.
			constexpr auto size() const noexcept -> usize;
			// 𝑓 → number of __code point__(s), excluding {null-term}.
			constexpr auto length() const noexcept -> usize;

			// 𝑓 → (whether or not := bool) it starts w/ {parameter}.
			constexpr auto starts_w(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; };
			// 𝑓 → (whether or not := bool) it contains {parameter}.
			constexpr auto contains(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; };
			// 𝑓 → (whether or not := bool) it ends w/ {parameter}.
			constexpr auto ends_w(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; };

			// 𝑓 → list of __slice__, of which is a product of split(s).
			constexpr auto split(auto&& inˀ) const noexcept -> std::vector<txt<F>> requires requires { txt {inˀ}; };
			// 𝑓 → list of __slice__, of which is a product of match(s).
			constexpr auto match(auto&& inˀ) const noexcept -> std::vector<txt<F>> requires requires { txt {inˀ}; };

			// 𝑓 → __slice__, of which is a product of substring.
			constexpr auto substr(usize start, usize until) const noexcept -> txt<F>;
			constexpr auto substr(usize start, magic until) const noexcept -> txt<F>;
			constexpr auto substr(usize start, clamp until) const noexcept -> txt<F>;
			constexpr auto substr(clamp start, magic until) const noexcept -> txt<F>;
			constexpr auto substr(clamp start, clamp until) const noexcept -> txt<F>;

			// 𝑓 → code point aware left-to-right iterator.
			constexpr auto begin() const noexcept -> cursor<'L'>;
			constexpr auto end() const noexcept -> cursor<'L'>;

			// 𝑓 → code point aware right-to-left iterator.
			constexpr auto rbegin() const noexcept -> cursor<'R'>;
			constexpr auto rend() const noexcept -> cursor<'R'>;

			// 𝑓 → MRU impl, suitable for look-{before/ahead}.
			template <long N = 3> constexpr auto it() const noexcept -> std::tuple // uniform API
			<
				std::conditional_t<!F::is_variable && !F::is_stateful, const _&, window<N>>, usize
			>;
			template <long N = 3> constexpr auto it() /*&*/ noexcept -> std::tuple // uniform API
			<
				std::conditional_t<!F::is_variable && !F::is_stateful, /*&*/ _&, window<N>>, usize
			>;

			constexpr auto operator[](usize rhs) const noexcept -> handle<'L'>;
			constexpr auto operator[](magic rhs) const noexcept -> handle<'R'>;
			constexpr auto operator[](clamp rhs) const noexcept -> handle<'R'>;

			constexpr auto operator==(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; };
			constexpr auto operator!=(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; };

		private:

			template <char S> class handle
			{
				const unit* ptr;

			public:

				friend _; // {🔓}
				constexpr handle
				(
					decltype(ptr) _ptr
				)
				noexcept : ptr {_ptr} {}

				constexpr operator codeᵖᵗ() const&& noexcept; // explicit '\0'

				constexpr auto operator==(codeᵖᵗ rhs) const&& noexcept -> bool;
				constexpr auto operator!=(codeᵖᵗ rhs) const&& noexcept -> bool;

				// constexpr auto operator=(codeᵖᵗ rhs)&& noexcept -> handle&;
			};

			template <char S> class cursor
			{
				const unit* ptr;

			public:

				using iterator_category = std::bidirectional_iterator_tag;
				using iterator_concept = std::bidirectional_iterator_tag;
				using difference_type = std::ptrdiff_t;
				using value_type = codeᵖᵗ;
				using reference = codeᵖᵗ;

				// stl compat := {default_initializable}
				constexpr  cursor() noexcept = default;
				constexpr ~cursor() noexcept = default;

				friend _; // {🔓}
				constexpr cursor
				(
					const unit* _ptr
				)
				noexcept : ptr {_ptr} {}

				constexpr auto operator*() const noexcept -> value_type;

				constexpr auto operator++(   ) noexcept -> cursor&;
				constexpr auto operator--(   ) noexcept -> cursor&;
				constexpr auto operator++(int) noexcept -> cursor;
				constexpr auto operator--(int) noexcept -> cursor;

				constexpr auto operator==(const cursor& rhs) const noexcept -> bool;
				constexpr auto operator!=(const cursor& rhs) const noexcept -> bool;
			};

			template <long N> class window
			{
				const unit* beg;
				const unit* end;

				WORD mapᴸ {NxN};
				WORD mapᴿ {NxN};

				struct logᴸ { usize key {0};
				              usize off {0}; } logsᴸ[N];
				struct logᴿ { usize key {0};
				              usize off {0}; } logsᴿ[N];

			public:

				friend _; // {🔓}
				constexpr window
				(
					decltype(beg) _beg,
					decltype(end) _end
				)
				noexcept : beg {_beg},
				           end {_end} {}

				constexpr auto operator[](usize rhs) noexcept -> handle<'L'>;
				constexpr auto operator[](magic rhs) noexcept -> handle<'R'>;
				constexpr auto operator[](clamp rhs) noexcept -> handle<'R'>;

			private:

				// ```
				// where N(3) = │ 0 1 1 │ where N(4) = │ 0 1 1 1 │
				//              │ 0 0 1 │              │ 0 0 1 1 │
				//              │ 0 0 0 │              │ 0 0 0 1 │
				//                                     │ 0 0 0 0 │
				// ```
				static constexpr auto NxN {[]
				{
					WORD out {0};

					for (usize y {0}; y < N; ++y)
					{
						for (usize x {0}; x < N; ++x)
						{
							if (x < y)
							{
								const auto off {y * N + x};

								out /**/ |= WORD {1} << off;
							}
						}
					}
					return out;
				}
				()};

				// given __N__ = __3__
				// ```
				// mask[0] = │ 1 1 1 │ mask[1] = │ 0 0 0 │ mask[2] = │ 0 0 0 │
				//           │ 0 0 0 │           │ 1 1 1 │           │ 0 0 0 │
				//           │ 0 0 0 │           │ 0 0 0 │           │ 1 1 1 │
				// ```
				static constexpr auto ROWᴺ {[]
				{
					std::array<WORD, N> out {0};

					for (usize i {0}; i < N; ++i)
					{
						for (usize x {0}; x < N; ++x)
						{
							const auto off {i * N + x};

							out[i] |= WORD {1} << off;
						}
					}
					return out;
				}
				()};

				// given __N__ = __3__
				// ```
				// mask[0] = │ 0 1 1 │ mask[1] = │ 1 0 1 │ mask[2] = │ 1 1 0 │
				//           │ 0 1 1 │           │ 1 0 1 │           │ 1 1 0 │
				//           │ 0 1 1 │           │ 1 0 1 │           │ 1 1 0 │
				// ```
				static constexpr auto COLᴺ {[]
				{
					std::array<WORD, N> out {0};

					for (usize i {0}; i < N; ++i)
					{
						for (usize x {0}; x < N; ++x)
						{
							for (usize y {0}; y < N; ++y)
							{
								if (x == i) { continue; }

								const auto off {y * N + x};

								out[i] |= WORD {1} << off;
							}
						}
					}
					return out;
				}
				()};

				static_assert(0 < N && N * N <= sizeof(WORD) * 8, "[1, 32]");

				// returns → [MRU...LRU] in std::array
				constexpr auto _ranksᴸ() const noexcept -> std::array<u8, N>;
				// returns → [MRU...LRU] in std::array
				constexpr auto _ranksᴿ() const noexcept -> std::array<u8, N>;
			};

		protected:

			template <char S> using cursor_t = cursor<S>;
			template <char S> using handle_t = handle<S>;
			template <long N> using window_t = window<N>;

			template <typename Tˢʳᶜ,
			          typename Tᵒᵘᵗ>
			inline static constexpr auto use(const auto* obj, Tᵒᵘᵗ Tˢʳᶜ::*ptr) noexcept -> const Tᵒᵘᵗ& requires // jailbreak
			(
				std::is_base_of_v<Tˢʳᶜ, std::remove_cvref_t<decltype(*obj)>> && std::is_member_object_pointer_v<Tᵒᵘᵗ Tˢʳᶜ::*>
			)
			{
				return static_cast<const Tˢʳᶜ*>(obj)->*ptr;
			};

			template <typename Tˢʳᶜ,
			          typename Tᵒᵘᵗ>
			inline static constexpr auto use(/*&*/ auto* obj, Tᵒᵘᵗ Tˢʳᶜ::*ptr) noexcept -> /*&*/ Tᵒᵘᵗ& requires // jailbreak
			(
				std::is_base_of_v<Tˢʳᶜ, std::remove_cvref_t<decltype(*obj)>> && std::is_member_object_pointer_v<Tᵒᵘᵗ Tˢʳᶜ::*>
			)
			{
				return static_cast</*&*/ Tˢʳᶜ*>(obj)->*ptr;
			};
		};

		template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) class concat
		{
			typedef std::conditional_t<sizeof...(Tᴺ) <= std::numeric_limits<u8>::max(), u8,
			        std::conditional_t<sizeof...(Tᴺ) <= std::numeric_limits<u16>::max(), u16,
			        std::conditional_t<sizeof...(Tᴺ) <= std::numeric_limits<u32>::max(), u32,
			        std::conditional_t<sizeof...(Tᴺ) <= std::numeric_limits<u64>::max(), u64,
			// just enough
			usize>>>> slot;

			template <typename T> using ε = std::conditional_t // lifetime
			<
				std::is_rvalue_reference_v<T>, /*&*/ std::remove_cvref_t<T>,
				                               const std::remove_cvref_t<T>&
			>;

			const std::tuple<ε<Tᴺ>...> args;

			const slot MINᴵ;
			const slot MAXᴵ;

			template <char S>        class needle;
			template <char S> friend class needle;

			template <char S>        class handle;
			template <char S> friend class handle;

			template <char S>        class cursor;
			template <char S> friend class cursor;

			template <typename... Tᴹ> // befriend concat<Ts...>..?
			requires (requires (Tᴹ& t) { ::x69::txt {t}; } && ...)
			friend class /**/ concat; // befriend concat<Ts...>..?

		public:

			constexpr concat
			(
				ε<Tᴺ>... _args
			)
			noexcept : args {std::forward<ε<Tᴺ>>(_args)...},
			// [IIFE]
			MINᴵ {[&]
			{
				constexpr const auto N {sizeof...(Tᴺ) * 0};

				slot out;

				[&]<usize... I>(std::index_sequence<I...>)
				{
					([&]<typename Fˀ>(txt<Fˀ> _)
					{
						if (_.size() == 0) return false;

						out = N + I;
						// breakout
						return true;
					}
					(txt {std::get<N + I>(args)}) || ...);
				}
				(std::make_index_sequence<sizeof...(Tᴺ)>{});

				return out;
			}
			()},
			// [IIFE]
			MAXᴵ {[&]
			{
				constexpr const auto N {sizeof...(Tᴺ) - 1};

				slot out;

				[&]<usize... I>(std::index_sequence<I...>)
				{
					([&]<typename Fˀ>(txt<Fˀ> _)
					{
						if (_.size() == 0) return false;

						out = N - I;
						// breakout
						return true;
					}
					(txt {std::get<N - I>(args)}) || ...);
				}
				(std::make_index_sequence<sizeof...(Tᴺ)>{});

				return out;
			}
			()}
			{
				// assert(MINᴵ != MAXᴵ);
			};

			template <typename Fˀ,
			          typeᵃʳᵍˢ Aˀ>
			// flush; materialize
			constexpr operator str<Fˀ, Aˀ>() const noexcept;

			constexpr auto begin() const noexcept -> cursor<'L'>;
			constexpr auto end() const noexcept -> cursor<'L'>;

			constexpr auto rbegin() const noexcept -> cursor<'R'>;
			constexpr auto rend() const noexcept -> cursor<'R'>;

			constexpr auto operator[](usize rhs) const noexcept -> handle<'L'>;
			constexpr auto operator[](magic rhs) const noexcept -> handle<'R'>;
			constexpr auto operator[](clamp rhs) const noexcept -> handle<'R'>;

			constexpr auto operator==(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; };
			template <typename... Tᴹ>
			constexpr auto operator==(const concat<Tᴹ...>& rhs) const noexcept -> bool;

			constexpr auto operator!=(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; };
			template <typename... Tᴹ>
			constexpr auto operator!=(const concat<Tᴹ...>& rhs) const noexcept -> bool;

			constexpr auto operator+(auto&& rhs) const& noexcept -> concat<Tᴺ..., decltype(rhs)> requires requires { txt {rhs}; };
			template <typename... Tᴹ>
			constexpr auto operator+(const concat<Tᴹ...>& rhs) const& noexcept -> concat<Tᴺ..., Tᴹ...>;

			constexpr auto operator+(auto&& rhs) const&& noexcept -> concat<Tᴺ..., decltype(rhs)> requires requires { txt {rhs}; };
			template <typename... Tᴹ>
			constexpr auto operator+(const concat<Tᴹ...>& rhs) const&& noexcept -> concat<Tᴺ..., Tᴹ...>;

			// reverse operator (A == B)
			friend constexpr auto operator==(auto&& lhs, const concat& rhs) noexcept -> bool requires requires { txt {lhs}; } && (!requires { []<typename... Tᴹ>(const concat<Tᴹ...>){}(lhs); })
			{
				return rhs.operator==(lhs);
			}

			// reverse operator (A != B)
			friend constexpr auto operator!=(auto&& lhs, const concat& rhs) noexcept -> bool requires requires { txt {lhs}; } && (!requires { []<typename... Tᴹ>(const concat<Tᴹ...>){}(lhs); })
			{
				return rhs.operator!=(lhs);
			}

			// reverse operator (A + B)
			friend constexpr auto operator+(auto&& lhs, const concat& rhs) noexcept -> concat<decltype(lhs), Tᴺ...> requires requires { txt {lhs}; } && (!requires { []<typename... Tᴹ>(const concat<Tᴹ...>){}(lhs); })
			{
				return std::make_from_tuple<concat<decltype(lhs), Tᴺ...>>(std::tuple_cat(std::forward_as_tuple(lhs), rhs.args));
			}
			friend constexpr auto operator+(auto&& lhs, const concat&& rhs) noexcept -> concat<decltype(lhs), Tᴺ...> requires requires { txt {lhs}; } && (!requires { []<typename... Tᴹ>(const concat<Tᴹ...>){}(lhs); })
			{
				return std::make_from_tuple<concat<decltype(lhs), Tᴺ...>>(std::tuple_cat(std::forward_as_tuple(lhs), rhs.args));
			}

		private:

			constexpr auto _atᴸᵀᴿ(const slot& i, auto&& fn) const noexcept ((std::is_nothrow_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
			-> void requires ((std::is_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...)); // compat; MINᴵ < I < MAXᴵ & fn must accept txt<?>

			constexpr auto _atᴿᵀᴸ(const slot& i, auto&& fn) const noexcept ((std::is_nothrow_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
			-> void requires ((std::is_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...)); // compat; MINᴵ < I < MAXᴵ & fn must accept txt<?>

		private:

			template <char S> class needle
			{
				const concat* src;
				// IDX! into args
				slot ctx; // > 0
				// NOT! half open
				const void* beg;
				const void* end;
				const void* ptr;

			public:

				constexpr needle
				(
					decltype(src) _src,
					decltype(ctx) _ctx,
					decltype(beg) _beg,
					decltype(end) _end,
					decltype(ptr) _ptr
				)
				noexcept : src {_src},
				           ctx {_ctx},
				           beg {_beg},
				           end {_end},
				           ptr {_ptr} {}

				constexpr auto operator*() const noexcept -> codeᵖᵗ;

				constexpr auto operator++(   ) noexcept -> needle&;
				constexpr auto operator--(   ) noexcept -> needle&;
				constexpr auto operator++(int) noexcept -> needle;
				constexpr auto operator--(int) noexcept -> needle;

				constexpr auto operator==(const needle& rhs) const noexcept -> bool;
				constexpr auto operator!=(const needle& rhs) const noexcept -> bool;

			// private:

				template <typename F> constexpr auto _HOᴼ(txt<F> inˀ) noexcept -> void;
				template <typename F> constexpr auto _HOᴺ(txt<F> inˀ) noexcept -> void;

				template <typename F> constexpr auto _CIᴼ(txt<F> inˀ) noexcept -> void;
				template <typename F> constexpr auto _CIᴺ(txt<F> inˀ) noexcept -> void;
			};

			template <char S> class handle
			{
				needle<S> ptr {0, 0, 0, 0, 0};

			public:

				constexpr handle
				(
					decltype(ptr) _ptr
				)
				noexcept : ptr {_ptr} {}

				constexpr operator codeᵖᵗ() const&& noexcept; // getter #1

				constexpr auto operator==(codeᵖᵗ rhs) const&& noexcept -> bool;
				constexpr auto operator!=(codeᵖᵗ rhs) const&& noexcept -> bool;

				// constexpr auto operator=(codeᵖᵗ rhs)&& noexcept -> handle&;
			};

			template <char S> class cursor
			{
				needle<S> ptr {0, 0, 0, 0, 0};

			public:

				using iterator_category = std::bidirectional_iterator_tag;
				using iterator_concept = std::bidirectional_iterator_tag;
				using difference_type = std::ptrdiff_t;
				using value_type = codeᵖᵗ;
				using reference = codeᵖᵗ;

				// stl compat {default_initializable}
				constexpr  cursor() noexcept = default;
				constexpr ~cursor() noexcept = default;

				constexpr cursor
				(
					decltype(ptr) _ptr
				)
				noexcept : ptr {_ptr} {}

				constexpr auto operator*() const noexcept -> value_type;

				constexpr auto operator++(   ) noexcept -> cursor&;
				constexpr auto operator--(   ) noexcept -> cursor&;
				constexpr auto operator++(int) noexcept -> cursor;
				constexpr auto operator--(int) noexcept -> cursor;

				constexpr auto operator==(const cursor& rhs) const noexcept -> bool;
				constexpr auto operator!=(const cursor& rhs) const noexcept -> bool;
			};
		};

		constexpr auto operator+(auto&& lhs,
		                         auto&& rhs) noexcept -> concat<decltype(lhs),
		                                                        decltype(rhs)> requires requires { txt {lhs}; }
		                                                                             && requires { txt {rhs}; }
		{
			return std::make_from_tuple<concat<decltype(lhs), decltype(rhs)>>(std::forward_as_tuple(lhs, rhs));
		}
	}

	template <typename F> class txt final : public API::cstr<txt<F>, F>
	{
		typedef API::cstr<txt, F> super;

		// shorthand; CODEC's code unit
		typedef typename F::codeᵘᵗ unit;

		const unit* head;
		const unit* tail;

		template <typename, typeᵃʳᵍˢ> friend class str      ;
		template <typename          > friend class txt      ;
		template <typename, typename> friend class API::cstr;

		template <typename... Tᴺ> // befriend concat<?..> := cstr<?>
			requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...)
		friend class API::concat; // befriend concat<?..> := cstr<?>

	public:

		constexpr txt
		(
			decltype(head) _head,
			decltype(tail) _tail
		)
		noexcept : head {_head},
		           tail {_tail}
		{
			assert(head <= tail);
		}

		template <usize N>
		// from {cstr}
		constexpr txt // lvalue
		(
			const unit (&init)[N]
		)
		noexcept : txt(&init[N - N],
		               &init[N - 1])
		{
			assert(*tail == '\0');
		}

		template <typeᵃʳᵍˢ A>
		// from {str<F>}
		constexpr txt // lvalue
		(
			const str<F, A>& init
		)
		noexcept : txt(init._head(),
		               init._tail())
		{
			assert(*tail == '\0');
		}

		template <usize N>
		// from {cstr}
		constexpr txt // rvalue
		(
			unit (&&)[N]
		)
		noexcept = delete;

		template <typeᵃʳᵍˢ A>
		// from {str<F>}
		constexpr txt // rvalue
		(
			str<F, A>&&
		)
		noexcept = delete;

		constexpr txt // ASCII
		(
			const char& init
		)
		noexcept requires (std::is_same_v<F, ASCII>) : txt(&init + 0,
		                                                   &init + 1) {}

		constexpr txt // UTF-8
		(
			const char8_t& init
		)
		noexcept requires (std::is_same_v<F, UTF_8>) : txt(&init + 0,
		                                                   &init + 1) {}

		constexpr txt // UTF-16
		(
			const char16_t& init
		)
		noexcept requires (std::is_same_v<F, UTF_16>) : txt(&init + 0,
		                                                    &init + 1) {}

		constexpr txt // UTF-32
		(
			const char32_t& init
		)
		noexcept requires (std::is_same_v<F, UTF_32>) : txt(&init + 0,
		                                                    &init + 1) {}
	};

	template <typename F,
	          typeᵃʳᵍˢ A> class str final : public API::cstr<str<F,
	                                                             A>, F>
	{
		typedef API::cstr<str, F> super;

		// shorthand; CODEC's code unit
		typedef typename F::codeᵘᵗ unit;

		template <char S>        class handleᵐᵘᵗ;
		template <char S> friend class handleᵐᵘᵗ;

		template <long N>        class windowᵐᵘᵗ;
		template <long N> friend class windowᵐᵘᵗ;

		template <typename, typeᵃʳᵍˢ> friend class str      ;
		template <typename          > friend class txt      ;
		template <typename, typename> friend class API::cstr;

		template <typename... Tᴺ> // befriend concat<?..> := cstr<?>
			requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...)
		friend class API::concat; // befriend concat<?..> := cstr<?>

		enum mode : byte
		{
			SSO = std::endian::native == std::endian::little ? 0b00000000
			                                                 : 0b00000000,
			STD = std::endian::native == std::endian::little ? 0b10000000
			                                                 : 0b00000001,
		};

		struct blob final
		{
			unit* head;
			unit* last;
			WORD  meta;
		};

		static constexpr u8 MAX {(sizeof(blob) - 1) / (sizeof(unit))};
		static constexpr u8 RMB {(sizeof(blob) - 1) * (      1     )};

		//┌────────────────────┐
		//│       small        │
		//├──────┬──────┬──────┤
		//│ head │ last │ meta │
		//├──────┴──────┴──────┤
		//│       bytes        │
		//└────────────────────┘

		[[no_unique_address, msvc::no_unique_address]] A<unit> useᵐᵉᵐˀ;

		union
		{
			unit small [sizeof(blob) / sizeof(unit)];
			blob large                              ;
			byte bytes [sizeof(blob) / sizeof(char)];
		};

		constexpr auto _mode() const noexcept -> mode;

		constexpr auto _head() const noexcept -> const unit*;
		constexpr auto _head() /*&*/ noexcept -> /*&*/ unit*;
		constexpr auto _tail() const noexcept -> const unit*;
		constexpr auto _tail() /*&*/ noexcept -> /*&*/ unit*;

		constexpr auto _SSO23(usize inˀ) noexcept -> void;

		template <char S> using handleᶠⁱⁿ = typename super::template handle_t<S>;
		template <char S> using cursorᶠⁱⁿ = typename super::template cursor_t<S>;
		template <long N> using windowᶠⁱⁿ = typename super::template window_t<N>;

	public:

		// CRLF/CR to LF normalization.
		template <template <typename> typename Aˀ> friend auto fileof(auto&& pathˀ) noexcept -> std::optional
		                                                                                        <
		                                                                                        	std::variant
		                                                                                        	<
		                                                                                        		str<UTF_8, Aˀ>
		                                                                                        		,
		                                                                                        		str<UTF_16, Aˀ>
		                                                                                        		,
		                                                                                        		str<UTF_32, Aˀ>
		                                                                                        	>
		                                                                                        >;

		constexpr str(auto&& init) noexcept requires requires { txt {init}; };

		constexpr  str() noexcept;
		constexpr ~str() noexcept;

		constructᶜᵒᵖʸ(str);
		constructᵐᵒᵛᵉ(str);

		assignmentᶜᵒᵖʸ(str);
		assignmentᵐᵒᵛᵉ(str);

		// gets the number of code units it can hold, excluding {null-term}.
		constexpr auto space(/* get */) const noexcept -> usize;
		// sets the number of code units it can hold, excluding {null-term}.
		constexpr auto spare(usize inˀ) /*&*/ noexcept -> void;

		template <long N = 3> constexpr auto it() const noexcept -> std::tuple // uniform API
		<
			std::conditional_t<!F::is_variable && !F::is_stateful, const str&, windowᶠⁱⁿ<N>>, usize
		>;
		template <long N = 3> constexpr auto it() /*&*/ noexcept -> std::tuple // uniform API
		<
			std::conditional_t<!F::is_variable && !F::is_stateful, /*&*/ str&, windowᵐᵘᵗ<N>>, usize
		>;

		constexpr auto operator[](usize rhs) const noexcept -> handleᶠⁱⁿ<'L'>;
		constexpr auto operator[](usize rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'L'>;

		constexpr auto operator[](magic rhs) const noexcept -> handleᶠⁱⁿ<'R'>;
		constexpr auto operator[](magic rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'R'>;

		constexpr auto operator[](clamp rhs) const noexcept -> handleᶠⁱⁿ<'R'>;
		constexpr auto operator[](clamp rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'R'>;

		   constexpr auto operator=(auto&& rhs)& noexcept -> str& requires requires { txt {rhs}; };
		// constexpr auto operator=(auto&& rhs)&& noexcept -> str&& requires requires { txt {rhs}; };
		   constexpr auto operator+=(auto&& rhs)& noexcept -> str& requires requires { txt {rhs}; };
		// constexpr auto operator+=(auto&& rhs)&& noexcept -> str&& requires requires { txt {rhs}; };

	private:

		template <char S> class handleᵐᵘᵗ : public handleᶠⁱⁿ<S>
		{
			str* src;

		public:

			constexpr handleᵐᵘᵗ
			(
				handleᶠⁱⁿ<S> _ctx,
				decltype(src) _src
			)
			noexcept : handleᶠⁱⁿ<S>(_ctx), src {_src} {}

			constexpr auto operator=(codeᵖᵗ rhs)&& noexcept -> handleᵐᵘᵗ&;
		};

		template <char S> class cursorᵐᵘᵗ : public cursorᶠⁱⁿ<S>
		{
			str* src;

		public:

			constexpr cursorᵐᵘᵗ
			(
				cursorᶠⁱⁿ<S> _ctx,
				decltype(src) _src
			)
			noexcept : cursorᶠⁱⁿ<S>(_ctx), src {_src} {}

			// constexpr auto operator=(codeᵖᵗ rhs) noexcept -> handleᵐᵘᵗ&;
		};

		template <long N> class windowᵐᵘᵗ : public windowᶠⁱⁿ<N>
		{
			str* src;

			template <char S>        class handleᵃˡᵗ;
			template <char S> friend class handleᵃˡᵗ;

		public:

			constexpr windowᵐᵘᵗ
			(
				windowᶠⁱⁿ<N> _ctx,
				decltype(src) _src
			)
			noexcept : windowᶠⁱⁿ<N>(_ctx), src {_src} {}

			constexpr auto operator[](usize rhs) noexcept -> handleᵃˡᵗ<'L'>;
			constexpr auto operator[](magic rhs) noexcept -> handleᵃˡᵗ<'R'>;
			constexpr auto operator[](clamp rhs) noexcept -> handleᵃˡᵗ<'R'>;

		private:

			template <char S> class handleᵃˡᵗ : public handleᵐᵘᵗ<S>
			{
				windowᵐᵘᵗ* src;

			public:

				constexpr handleᵃˡᵗ
				(
					handleᵐᵘᵗ<S> _ctx,
					decltype(src) _src
				)
				noexcept : handleᵐᵘᵗ<S>(_ctx), src {_src} {}

				constexpr auto operator=(codeᵖᵗ rhs)&& noexcept -> handleᵃˡᵗ&;
			};
		};
	};

	namespace detail
	{
		template <typename Fᵒᵘᵗ> static constexpr auto ΔCU(const typename Fᵒᵘᵗ::codeᵘᵗ* head,
		                                                   const typename Fᵒᵘᵗ::codeᵘᵗ* tail) noexcept -> usize;

		template <typename Fᵒᵘᵗ> static constexpr auto ΔCP(const typename Fᵒᵘᵗ::codeᵘᵗ* head,
		                                                   const typename Fᵒᵘᵗ::codeᵘᵗ* tail) noexcept -> usize;

		template <typename Fᵒᵘᵗ,
		          typename Fˢʳᶜ> static constexpr auto ΔCU(const typename Fˢʳᶜ::codeᵘᵗ* head,
		                                                   const typename Fˢʳᶜ::codeᵘᵗ* tail) noexcept -> usize;

		template <typename Fᵒᵘᵗ,
		          typename Fˢʳᶜ> static constexpr auto copy(typename Fᵒᵘᵗ::codeᵘᵗ* dest, const typename Fˢʳᶜ::codeᵘᵗ* head,
		                                                                                 const typename Fˢʳᶜ::codeᵘᵗ* tail) noexcept -> usize;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto equal(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto swith(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto ewith(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto holds(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto split(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> std::vector<txt<Fˡʰˢ>>;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto match(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                     const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> std::vector<txt<Fˡʰˢ>>;

		template <typename Fˡʰˢ,
		          typename Fʳʰˢ> static constexpr auto search(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
		                                                      const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN, auto&& fn)
		// info {error-free} & {interface}
		noexcept (std::is_nothrow_invocable_v<decltype(fn), const typename Fʳʰˢ::codeᵘᵗ*,
		                                                    const typename Fʳʰˢ::codeᵘᵗ*>) -> void requires (std::is_invocable_r_v<bool, decltype(fn), const typename Fʳʰˢ::codeᵘᵗ*,
		                                                                                                                                               const typename Fʳʰˢ::codeᵘᵗ*>);

		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize off) noexcept -> decltype(head);
		template <typename Fᵒᵘᵗ> static constexpr auto substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize off) noexcept -> decltype(head);

		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, magic off) noexcept -> decltype(head);
		template <typename Fᵒᵘᵗ> static constexpr auto substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, magic off) noexcept -> decltype(head);

		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp off) noexcept -> decltype(head);
		template <typename Fᵒᵘᵗ> static constexpr auto substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp off) noexcept -> decltype(head);

		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, usize end) noexcept -> txt<Fᵒᵘᵗ>;
		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, magic end) noexcept -> txt<Fᵒᵘᵗ>;
		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, clamp end) noexcept -> txt<Fᵒᵘᵗ>;
		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp beg, magic end) noexcept -> txt<Fᵒᵘᵗ>;
		template <typename Fᵒᵘᵗ> static constexpr auto substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp beg, clamp end) noexcept -> txt<Fᵒᵘᵗ>;
	};

	inline auto operator<<(std::ostream& os, auto&& inˀ) noexcept -> std::ostream& requires
	(
		std::is_nothrow_convertible_v<std::ranges::range_value_t<decltype(inˀ)>, x69::codeᵖᵗ>
	)
	{
		for (x69::codeᵖᵗ x : inˀ) ::operator<<(os, x); return std::forward<decltype(os)>(os);
	}

	template <template <typename> typename Aˀ = std::allocator> static auto fileof(auto&& path) noexcept -> std::optional
	                                                                                                        <
	                                                                                                        	std::variant
	                                                                                                        	<
	                                                                                                        		str<UTF_8, Aˀ>
	                                                                                                        		,
	                                                                                                        		str<UTF_16, Aˀ>
	                                                                                                        		,
	                                                                                                        		str<UTF_32, Aˀ>
	                                                                                                        	>
	                                                                                                        >
	{
		enum encode : u8
		{
			UTF8_STD = (0 << 4) | 0,
			UTF8_BOM = (1 << 4) | 3,
			UTF16_BE = (2 << 4) | 2,
			UTF16_LE = (3 << 4) | 2,
			UTF32_BE = (4 << 4) | 4,
			UTF32_LE = (5 << 4) | 4,
		};

		constexpr auto byte_order_mask = [](std::ifstream& ifs) -> std::tuple<encode, usize>
		{
			char buffer[4];

			ifs.seekg(0, std::ios::beg); // 1. move to the beginning of the file
			ifs.read(&buffer[0], 4); const auto bytes {ifs.gcount()}; ifs.clear();
			ifs.seekg(0, std::ios::beg); // 2. move to the beginning of the file

			switch (bytes)
			{
				case 4: [[unlikely]]
				{
					// 00 00 FE FF
					if (buffer[0] == '\x00'
					    &&
					    buffer[1] == '\x00'
					    &&
					    buffer[2] == '\xFE'
					    &&
					    buffer[3] == '\xFF') [[unlikely]] return {UTF32_BE, UTF32_BE & 0xF};

					// FF FE 00 00
					if (buffer[0] == '\xFF'
					    &&
					    buffer[1] == '\xFE'
					    &&
					    buffer[2] == '\x00'
					    &&
					    buffer[3] == '\x00') [[unlikely]] return {UTF32_LE, UTF32_LE & 0xF};

					[[fallthrough]];
				}
				case 2: [[unlikely]]
				{
					// FE FF
					if (buffer[0] == '\xFE'
					    &&
					    buffer[1] == '\xFF') [[unlikely]] return {UTF16_BE, UTF16_BE & 0xF};

					// FF FE
					if (buffer[0] == '\xFF'
					    &&
					    buffer[1] == '\xFE') [[unlikely]] return {UTF16_LE, UTF16_LE & 0xF};

					[[fallthrough]];
				}
				case 3: [[unlikely]]
				{
					// EF BB BF
					if (buffer[0] == '\xEF'
					    &&
					    buffer[1] == '\xBB'
					    &&
					    buffer[2] == '\xBF') [[unlikely]] return {UTF8_BOM, UTF8_BOM & 0xF};

					[[fallthrough]];
				}
			}
			//     (BOM-less UTF-8 encoding?)
			return {UTF8_STD, UTF8_STD & 0xF};
		};

		constexpr auto nrml_crlf_same = []<typename Fˀ>(std::ifstream& ifs, str<Fˀ, Aˀ>& out)
		{
			typedef typename Fˀ::codeᵘᵗ unitˀ;

			unitˀ buff;

			unitˀ* /*&*/ dest {out._head()};
			unitˀ* const head {out._head()};

			while (ifs.read(reinterpret_cast<char*>(&buff), sizeof(unitˀ)))
			{
				dedupe:
				if (buff == '\r' && (ifs.read(reinterpret_cast<char*>(&buff), sizeof(unitˀ)) ?  buff != '\n'
				                                                                             : *dest != '\n')
				)
				{
					*(dest++) = '\n';
					// fix; '\r' EOF
					if (!ifs.good())
					{
						goto badbit;
					}
					// fix; .."\r\r"
					if (buff == '\r')
					{
						goto dedupe;
					}
				}
				*(dest++) = buff;
			}
			badbit:
			out._SSO23(dest - head);
		};

		constexpr auto nrml_crlf_diff = []<typename Fˀ>(std::ifstream& ifs, str<Fˀ, Aˀ>& out)
		{
			typedef typename Fˀ::codeᵘᵗ unitˀ;

			unitˀ buff;

			unitˀ* /*&*/ dest {out._head()};
			unitˀ* const head {out._head()};

			while (ifs.read(reinterpret_cast<char*>(&buff), sizeof(unitˀ)) && (buff = std::byteswap(buff)))
			{
				dedupe:
				if (buff == '\r' && (ifs.read(reinterpret_cast<char*>(&buff), sizeof(unitˀ)) && (buff = std::byteswap(buff)) ?  buff != '\n'
				                                                                                                             : *dest != '\n')
				)
				{
					*(dest++) = '\n';
					// fix; '\r' EOF
					if (!ifs.good())
					{
						goto badbit;
					}
					// fix; .."\r\r"
					if (buff == '\r')
					{
						goto dedupe;
					}
				}
				*(dest++) = buff;
			}
			badbit:
			out._SSO23(dest - head);
		};

		if (std::ifstream ifs {path, std::ios::binary})
		{
			const auto [BOM, off] {byte_order_mask(ifs)};

			// to the BOM
			ifs.seekg(off, std::ios::beg); const auto beg {ifs.tellg()};
			// to the END
			ifs.seekg(0x0, std::ios::end); const auto end {ifs.tellg()};
			// to the BOM
			ifs.seekg(off, std::ios::beg); const auto max {end - beg};

			switch (BOM)
			{
				case UTF8_STD:
				{
					str<UTF_8, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					/* 📚 endian insensitive */ nrml_crlf_same(ifs, out);

					return out;
				}
				case UTF8_BOM:
				{
					str<UTF_8, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					/* 📚 endian insensitive */ nrml_crlf_same(ifs, out);

					return out;
				}
				case UTF16_LE:
				{
					str<UTF_16, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					if constexpr (std::endian::native == std::endian::little) nrml_crlf_same(ifs, out);
					                                                     else nrml_crlf_diff(ifs, out);

					return out;
				}
				case UTF16_BE:
				{
					str<UTF_16, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					if constexpr (std::endian::native == std::endian::big) nrml_crlf_same(ifs, out);
					                                                  else nrml_crlf_diff(ifs, out);

					return out;
				}
				case UTF32_LE:
				{
					str<UTF_32, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					if constexpr (std::endian::native == std::endian::little) nrml_crlf_same(ifs, out);
					                                                     else nrml_crlf_diff(ifs, out);

					return out;
				}
				case UTF32_BE:
				{
					str<UTF_32, Aˀ> out;

					out.spare(max / sizeof(typename decltype(out)::unit));

					if constexpr (std::endian::native == std::endian::big) nrml_crlf_same(ifs, out);
					                                                  else nrml_crlf_diff(ifs, out);

					return out;
				}
			}
		}
		return std::nullopt;
	}

	#undef CODER_AND_DECODER

	typedef str<ASCII> strˀ;
	typedef str<UTF_8> str8;
	typedef str<UTF_16> str16;
	typedef str<UTF_32> str32;

	typedef txt<ASCII> txtˀ;
	typedef txt<UTF_8> txt8;
	typedef txt<UTF_16> txt16;
	typedef txt<UTF_32> txt32;

	template <usize N> str(const char (&)[N]) -> str<ASCII>;
	template <usize N> str(const char8_t (&)[N]) -> str<UTF_8>;
	template <usize N> str(const char16_t (&)[N]) -> str<UTF_16>;
	template <usize N> str(const char32_t (&)[N]) -> str<UTF_32>;

	template <usize N> txt(const char (&)[N]) -> txt<ASCII>;
	template <usize N> txt(const char8_t (&)[N]) -> txt<UTF_8>;
	template <usize N> txt(const char16_t (&)[N]) -> txt<UTF_16>;
	template <usize N> txt(const char32_t (&)[N]) -> txt<UTF_32>;

	str(const char&) -> str<ASCII>;
	str(const char8_t&) -> str<UTF_8>;
	str(const char16_t&) -> str<UTF_16>;
	str(const char32_t&) -> str<UTF_32>;

	txt(const char&) -> txt<ASCII>;
	txt(const char8_t&) -> txt<UTF_8>;
	txt(const char16_t&) -> txt<UTF_16>;
	txt(const char32_t&) -> txt<UTF_32>;

	#if defined(__clang__)
		[[deprecated("use-after-free")]] txt(char&&) -> txt<ASCII>;
		[[deprecated("use-after-free")]] txt(char8_t&&) -> txt<UTF_8>;
		[[deprecated("use-after-free")]] txt(char16_t&&) -> txt<UTF_16>;
		[[deprecated("use-after-free")]] txt(char32_t&&) -> txt<UTF_32>;
	#elif defined(__GNUC__)
		[[deprecated("use-after-free")]] txt(char&&) -> txt<ASCII>;
		[[deprecated("use-after-free")]] txt(char8_t&&) -> txt<UTF_8>;
		[[deprecated("use-after-free")]] txt(char16_t&&) -> txt<UTF_16>;
		[[deprecated("use-after-free")]] txt(char32_t&&) -> txt<UTF_32>;
	#elif defined(_MSC_VER)
		__declspec(deprecated("use-after-free")) txt(char&&) -> txt<ASCII>;
		__declspec(deprecated("use-after-free")) txt(char8_t&&) -> txt<UTF_8>;
		__declspec(deprecated("use-after-free")) txt(char16_t&&) -> txt<UTF_16>;
		__declspec(deprecated("use-after-free")) txt(char32_t&&) -> txt<UTF_32>;
	#endif
}

#include "impl/📦.hh"
#include "impl/str.hh"
#include "impl/txt.hh"

#include "impl/🧲/UTF8.hh"
#include "impl/🧲/UTF16.hh"
#include "impl/🧲/UTF32.hh"
#include "impl/🧲/ASCII.hh"

template <typename F> struct std::hash<x69::txt<F>>
{
	std::size_t operator()(const x69::str<F>& txt) const noexcept
	{
		[[maybe_unused]] constexpr std::uint64_t K {0x517CC1B727220A95ULL};

		std::uint64_t hash {0};

		for (char32_t x : txt)
		{
			// self.hash = self.hash.rotate_left(5).bitxor(i).wrapping_mul(K)
			hash = (std::rotl(hash, 5) ^ static_cast<std::uint64_t>(x)) * K;
		}
		return hash; // thx 🦀
	}
};

template <typename F,
          typeᵃʳᵍˢ A> struct std::hash<x69::str<F,
                                                A>>
{
	std::size_t operator()(const x69::str<F,
	                                      A>& str) const noexcept
	{
		[[maybe_unused]] constexpr std::uint64_t K {0x517CC1B727220A95ULL};

		std::uint64_t hash {0};

		for (char32_t x : str)
		{
			// self.hash = self.hash.rotate_left(5).bitxor(i).wrapping_mul(K)
			hash = (std::rotl(hash, 5) ^ static_cast<std::uint64_t>(x)) * K;
		}
		return hash; // thx 🦀
	}
};

inline auto operator<<(std::ostream& os, char32_t code) noexcept -> std::ostream&
{
	char8_t buffer[4] {0, 0, 0, 0}; auto stride {x69::UTF_8::size(code)};

	x69::UTF_8::encode(code, reinterpret_cast<char8_t*>(buffer), stride);

	return os.write(reinterpret_cast<char*>(buffer), stride); // safe..?
}

inline auto operator>>(std::istream& is, x69::codeᵖᵗ code) noexcept -> std::istream&
{
	return is >> static_cast<char32_t>(code); // delegates to 'char32_t'
}

inline auto operator<<(std::ostream& os, x69::codeᵖᵗ code) noexcept -> std::ostream&
{
	return os << static_cast<char32_t>(code); // delegates to 'char32_t'
}

constexpr auto operator ""_str(const char* ptr, x69::usize len) noexcept -> x69::strˀ
{
	return {x69::txtˀ {ptr, ptr + len}};
}

constexpr auto operator ""_txt(const char* ptr, x69::usize len) noexcept -> x69::txtˀ
{
	return {ptr, ptr + len};
}

constexpr auto operator ""_str(const char8_t* ptr, x69::usize len) noexcept -> x69::str8
{
	return {x69::txt8 {ptr, ptr + len}};
}

constexpr auto operator ""_txt(const char8_t* ptr, x69::usize len) noexcept -> x69::txt8
{
	return {ptr, ptr + len};
}

constexpr auto operator ""_str(const char16_t* ptr, x69::usize len) noexcept -> x69::str16
{
	return {x69::txt16 {ptr, ptr + len}};
}

constexpr auto operator ""_txt(const char16_t* ptr, x69::usize len) noexcept -> x69::txt16
{
	return {ptr, ptr + len};
}

constexpr auto operator ""_str(const char32_t* ptr, x69::usize len) noexcept -> x69::str32
{
	return {x69::txt32 {ptr, ptr + len}};
}

constexpr auto operator ""_txt(const char32_t* ptr, x69::usize len) noexcept -> x69::txt32
{
	return {ptr, ptr + len};
}
