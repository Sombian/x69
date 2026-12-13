#pragma once

//──────────────────"
#include "x69/str.hh"
//──────────────────"

#pragma    region str

template <typename F, typeᵃʳᵍˢ A> constexpr x69::str<F, A>::str(auto&& init) noexcept requires requires { txt {init}; } : str()
{
	*this = init; // from txt<Fˀ>, and anything thereof; for more, see txt<?>
}

template <typename F, typeᵃʳᵍˢ A> constexpr x69::str<F, A>::str::str() noexcept
#ifndef NDEBUG
: small {0}
#endif//NDEBUG
{
	if constexpr (std::endian::native != std::endian::little)
	{
		small[ 0 ] =        0;
		bytes[RMB] = MAX << 1;
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		small[ 0 ] =        0;
		bytes[RMB] = MAX << 0;
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr x69::str<F, A>::str::~str() noexcept
{
	if (_mode() != SSO)
	{
		const auto size {large.last - large.head};

		std::allocator_traits<decltype(useᵐᵉᵐˀ)>
		::deallocate(useᵐᵉᵐˀ, large.head, size);
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr x69::str<F, A>::str(const str& lval) noexcept : str()
{
	if (this == &lval) [[unlikely]] return;

	 spare(lval.size());
	_SSO23(lval.size());

	detail::copy<F, F>(_head(), lval._head(),
	                            lval._tail());
}

template <typename F, typeᵃʳᵍˢ A> constexpr x69::str<F, A>::str(/*&*/ str&& rval) noexcept : str()
{
	if (this == &rval) [[unlikely]] return;

	std::swap(     bytes,
	          rval.bytes);
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator=(const str& lval) noexcept -> str&
{
	if (this == &lval) [[unlikely]] return *this;

	 spare(lval.size());
	_SSO23(lval.size());

	detail::copy<F, F>(_head(), lval._head(),
	                            lval._tail());

	return *this;
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator=(/*&*/ str&& rval) noexcept -> str&
{
	if (this == &rval) [[unlikely]] return *this;

	std::swap(     bytes,
	          rval.bytes);

	return *this;
}

template <typename F, typeᵃʳᵍˢ A> template <long N> constexpr auto x69::str<F, A>::it() const noexcept -> std::tuple
<
	std::conditional_t<!F::is_variable && !F::is_stateful, const str&, windowᶠⁱⁿ<N>>, usz // sometimes &self is sufficient
>
{
	return super::template it<N>();
}

template <typename F, typeᵃʳᵍˢ A> template <long N> constexpr auto x69::str<F, A>::it() /*&*/ noexcept -> std::tuple
<
	std::conditional_t<!F::is_variable && !F::is_stateful, /*&*/ str&, windowᵐᵘᵗ<N>>, usz // sometimes &self is sufficient
>
{
	return {{{_head(), _tail()}, this}, 0};
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](usz rhs) const noexcept -> handleᶠⁱⁿ<'L'>
{
	return super::operator[](rhs);
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](usz rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'L'>
{
	return {super::operator[](rhs), this};
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](use rhs) const noexcept -> handleᶠⁱⁿ<'R'>
{
	return super::operator[](rhs);
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](use rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'R'>
{
	return {super::operator[](rhs), this};
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](rtl rhs) const noexcept -> handleᶠⁱⁿ<'R'>
{
	return super::operator[](rhs);
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator[](rtl rhs) /*&*/ noexcept -> handleᵐᵘᵗ<'R'>
{
	return {super::operator[](rhs), this};
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator=(auto&& rhs)& noexcept -> str& requires requires { txt {rhs}; }
{
	[this]<typename Fˀ>(txt<Fˀ> inˀ)
	{
		const auto commit = [this](const typename Fˀ::unit* rhs0,
		                           const typename Fˀ::unit* rhsN)
		{
			const auto rhsL {detail::ΔCU<F, Fˀ>(rhs0,
			                                    rhsN)};

			spare(rhsL);

			detail::copy<F, Fˀ>(_head(), rhs0,
			                             rhsN);

			_SSO23(rhsL);
		};

		if constexpr (std::is_same_v<F, Fˀ>)
		{
			if (_head() <= inˀ.head && inˀ.head <= _tail())
			{
				const str tmp {inˀ};

				commit(tmp._head(),
				       tmp._tail());
			}
			else [[likely]] // RHS is not a substr of LHS
			{
				commit(inˀ.head,
				       inˀ.tail);
			}
		}
		if constexpr (!std::is_same_v<F, Fˀ>)
		{
			commit(inˀ.head,
			       inˀ.tail);
		}
	}
	(txt {rhs});

	return *this;
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::operator+=(auto&& rhs)& noexcept -> str& requires requires { txt {rhs}; }
{
	[this]<typename Fˀ>(txt<Fˀ> inˀ)
	{
		const auto commit = [this](const typename Fˀ::unit* rhs0,
		                           const typename Fˀ::unit* rhsN)
		{
			const auto sumL {super::size() + detail::ΔCU<F, Fˀ>(rhs0,
			                                                    rhsN)};

			// amortized O(1)
			if (space() < sumL) [[likely]] // 99%..?
			{
				spare(std::max(sumL, space() * 2));
			}

			detail::copy<F, Fˀ>(_tail(), rhs0,
			                             rhsN);

			_SSO23(sumL);
		};

		if constexpr (std::is_same_v<F, Fˀ>)
		{
			if (_head() <= inˀ.head && inˀ.head <= _tail())
			{
				const str tmp {inˀ};

				commit(tmp._head(),
				       tmp._tail());
			}
			else [[likely]] // RHS is not a substr of LHS
			{
				commit(inˀ.head,
				       inˀ.tail);
			}
		}
		if constexpr (!std::is_same_v<F, Fˀ>)
		{
			commit(inˀ.head,
			       inˀ.tail);
		}
	}
	(txt {rhs});

	return *this;
}

#pragma endregion str
#pragma    region str::SSO23

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_mode() const noexcept -> mode
{
	if constexpr (std::endian::native != std::endian::little)
	{
		// given (v := 0b10000000'11000000'11110000)
		// ┌───[byte]────┬───[byte]────┬───[byte]────┐
		// │ 10'00'00'00 │ 11'00'00'00 │ 11'11'00'00 │
		// └─↑─────────↑─┴─────────────┴─────────────┘
		//   MSB       LSB
		return static_cast<mode>(bytes[RMB] & 0b00000001);
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		// given (v := 0b10000000'11000000'11110000)
		// ┌───[byte]────┬───[byte]────┬───[byte]────┐
		// │ 11'11'00'00 │ 11'00'00'00 │ 10'00'00'00 │
		// └─↑─────────↑─┴─────────────┴─────────────┘
		//   MSB       LSB
		return static_cast<mode>(bytes[RMB] & 0b10000000);
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_head() const noexcept -> const unit*
{
	return const_cast<str&>(*this)._head();
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_head() /*&*/ noexcept -> /*&*/ unit*
{
	typedef std::decay_t<decltype(*bytes     )> short_t;
	typedef std::decay_t<decltype( large.meta)> extra_t;

	if constexpr (std::endian::native != std::endian::little)
	{
		return _mode() == SSO ? &small     [0]
		                      : &large.head[0];
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		return _mode() == SSO ? &small     [0]
		                      : &large.head[0];
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_tail() const noexcept -> const unit*
{
	return const_cast<str&>(*this)._tail();
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_tail() /*&*/ noexcept -> /*&*/ unit*
{
	typedef std::decay_t<decltype(*bytes     )> short_t;
	typedef std::decay_t<decltype( large.meta)> extra_t;

	if constexpr (std::endian::native != std::endian::little)
	{
		return _mode() == SSO ? &small     [MAX - (bytes[RMB] >> 1)]
		                      : &large.head[      (large.meta >> 1)];
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		constexpr short_t S {short_t {1} << (sizeof(short_t) * 8 - 1)};
		constexpr extra_t L {extra_t {1} << (sizeof(extra_t) * 8 - 1)};

		return _mode() == SSO ? &small     [MAX - (bytes[RMB] & ~S)]
		                      : &large.head[      (large.meta & ~L)];
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::_SSO23(usz inˀ) noexcept -> void
{
	typedef std::decay_t<decltype(*bytes     )> short_t;
	typedef std::decay_t<decltype( large.meta)> extra_t;

	if constexpr (std::endian::native != std::endian::little)
	{
		const auto tag {static_cast<short_t>(MAX - inˀ)};

		/**/ if (_mode() == SSO)
		{
			small     [inˀ] = 0; bytes[RMB] = (static_cast<short_t>(tag) << 1) | SSO;
		}
		else if (_mode() == STD)
		{
			large.head[inˀ] = 0; large.meta = (static_cast<extra_t>(inˀ) << 1) | STD;
		}
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		constexpr usz S {(sizeof(short_t) - 0) * 8};
		constexpr usz L {(sizeof(extra_t) - 1) * 8};

		const auto tag {static_cast<short_t>(MAX - inˀ)};

		/**/ if (_mode() == SSO)
		{
			small     [inˀ] = 0; bytes[RMB] = (static_cast<short_t>(SSO) << S) | tag;
		}
		else if (_mode() == STD)
		{
			large.head[inˀ] = 0; large.meta = (static_cast<extra_t>(STD) << L) | inˀ;
		}
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::space(/* ? */) const noexcept -> usz
{
	typedef std::decay_t<decltype(*bytes     )> short_t;
	typedef std::decay_t<decltype( large.meta)> extra_t;

	if constexpr (std::endian::native != std::endian::little)
	{
		return _mode() == SSO ? MAX // or _tail() - _head()
		                      : large.last - large.head - 1;
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		return _mode() == SSO ? MAX // or _tail() - _head()
		                      : large.last - large.head - 1;
	}
}

template <typename F, typeᵃʳᵍˢ A> constexpr auto x69::str<F, A>::spare(usz inˀ) /*&*/ noexcept -> void
{
	typedef std::decay_t<decltype(*bytes     )> short_t;
	typedef std::decay_t<decltype( large.meta)> extra_t;

	if constexpr (std::endian::native != std::endian::little)
	{
		if (inˀ <= MAX || inˀ <= space()) { return; }

		const auto null_terminator_v {inˀ + 1 + '\0'};

		unit* dest {std::allocator_traits<decltype(useᵐᵉᵐˀ)>
		            ::allocate(useᵐᵉᵐˀ, null_terminator_v)};

		const unit* old0 {_head()};
		const unit* oldN {_tail()};

		detail::copy<F, F>(dest, old0,
		                         oldN);

		const auto tag {oldN - old0};

		if (_mode() != SSO) [[likely]]
		{
			const auto size {large.last - large.head};

			std::allocator_traits<decltype(useᵐᵉᵐˀ)>
			::deallocate(useᵐᵉᵐˀ, large.head, size);
		}

		large.head = (dest                    )            ;
		large.last = (dest + null_terminator_v)            ;
		large.meta = (static_cast<extra_t>(tag) << 1) | STD;
	}
	if constexpr (std::endian::native == std::endian::little)
	{
		if (inˀ <= MAX || inˀ <= space()) { return; }

		const auto null_terminator_v {inˀ + 1 + '\0'};

		unit* dest {std::allocator_traits<decltype(useᵐᵉᵐˀ)>
		            ::allocate(useᵐᵉᵐˀ, null_terminator_v)};

		const unit* old0 {_head()};
		const unit* oldN {_tail()};

		detail::copy<F, F>(dest, old0,
		                         oldN);

		const auto tag {oldN - old0};

		if (_mode() != SSO) [[likely]]
		{
			const auto size {large.last - large.head};

			std::allocator_traits<decltype(useᵐᵉᵐˀ)>
			::deallocate(useᵐᵉᵐˀ, large.head, size);
		}

		// constexpr usz S {(sizeof(short_t) - 0) * 8};
		   constexpr usz L {(sizeof(extra_t) - 1) * 8};

		large.head = (dest                    )            ;
		large.last = (dest + null_terminator_v)            ;
		large.meta = (static_cast<extra_t>(STD) << L) | tag;
	}
}

#pragma endregion str::SSO23
#pragma    region str::handle

template <typename F, typeᵃʳᵍˢ A> template <char S> constexpr auto x69::str<F, A>::handleᵐᵘᵗ<S>::operator=(code rhs)&& noexcept -> handleᵐᵘᵗ&
{
	if constexpr (S == 'L')
	{
		auto& ptr {super::obj(this, &handleᶠⁱⁿ<S>::ptr)};

		if (ptr == nullptr) [[unlikely]] { return *this; }

		const auto dirᵖᵗʳ {F::next(ptr)};
		const auto dirʳʰˢ {F::size(rhs)};

		const unit* beg {src->_head()};
		const unit* end {src->_tail()};

		/**/ if (dirᵖᵗʳ < dirʳʰˢ)
		{
			// beg <:--{off}--:> ptr
			// ↓                 ↓
			// ┌────────┬────────┬─>>>─┬────────┬────────┐
			// │ <head> │ buffer │ ??? │ buffer │ <tail> │
			// ├────────┼────────┼─────┴────────┴───┬────┴───┐
			// │ <head> │ buffer │ ({RHS}) │ buffer │ <tail> │
			// └────────┴────────┴───>>>───┴────────┴────────┘
			// ↑                 ↑
			// beg <:--{off}--:> ptr

			if (src->space() < src->size() - dirᵖᵗʳ
			                               + dirʳʰˢ)
			{
				const auto off {ptr - beg};

				src->spare(src->size() * 2);

				beg = src->_head();
				end = src->_tail();
				// apply offset
				ptr = beg + off;
			}
		}
		else if (dirᵖᵗʳ > dirʳʰˢ)
		{
			// beg <:--{off}--:> ptr
			// ↓                 ↓
			// ┌────────┬────────┬───>>>───┬────────┬────────┐
			// │ <head> │ buffer │ ({???}) │ buffer │ <tail> │
			// ├────────┼────────┼─────┬───┴────┬───┴────┬───┘
			// │ <head> │ buffer │ RHS │ buffer │ <tail> │
			// └────────┴────────┴─>>>─┴────────┴────────┘
			// ↑                 ↑
			// beg <:--{off}--:> ptr
		}
		// const_cast is safe in this context
		unit*& out {const_cast<unit*&>(ptr)};

		if (dirᵖᵗʳ - dirʳʰˢ != 0) [[likely]]
		{
			detail::copy<F, F>(out + dirʳʰˢ, out + dirᵖᵗʳ, end);
			// update RMB
			src->_SSO23(src->size() - dirᵖᵗʳ
			                        + dirʳʰˢ);
		}
		F::encode(rhs, out, +dirʳʰˢ);

		return *this;
	}
	if constexpr (S == 'R')
	{
		auto*& ptr {super::obj(this, &handleᶠⁱⁿ<S>::ptr)};

		if (ptr == nullptr) [[unlikely]] { return *this; }

		const auto dirᵖᵗʳ {F::back(ptr)};
		const auto dirʳʰˢ {F::size(rhs)};

		const unit* beg {src->_head()};
		const unit* end {src->_tail()};

		/**/ if (0 < dirʳʰˢ + dirᵖᵗʳ)
		{
			//                         ptr <:--{off}--:> end
			//                         ↓                 ↓
			// ┌────────┬────────┬─<<<─┬────────┬────────┐
			// │ <head> │ buffer │ ??? │ buffer │ <tail> │
			// ├────────┼────────┼─────┴───┬────┴───┬────┴───┐
			// │ <head> │ buffer │ ({RHS}) │ buffer │ <tail> │
			// └────────┴────────┴───>>>───┴────────┴────────┘
			//                             ↑                 ↑
			//                             ptr <:--{off}--:> end

			if (src->space() < src->size() + dirᵖᵗʳ
			                               + dirʳʰˢ)
			{
				const auto off {end - ptr};

				src->spare(src->size() * 2);

				beg = src->_head();
				end = src->_tail();
				// apply offset
				ptr = end - off;
			}
		}
		else if (0 > dirʳʰˢ + dirᵖᵗʳ)
		{
			//                             ptr <:--{off}--:> end
			//                             ↓                 ↓
			// ┌────────┬────────┬───<<<───┬────────┬────────┐
			// │ <head> │ buffer │ ({???}) │ buffer │ <tail> │
			// ├────────┼────────┼─────┬───┴────┬───┴────────┘
			// │ <head> │ buffer │ RHS │ buffer │ <tail> │
			// └────────┴────────┴─>>>─┴────────┴────────┘
			//                         ↑                 ↑
			//                         ptr <:--{off}--:> end
		}
		// const_cast is safe in this context
		unit*& out {const_cast<unit*&>(ptr)};

		if (dirᵖᵗʳ + dirʳʰˢ != 0) [[likely]]
		{
			detail::copy<F, F>(out + dirᵖᵗʳ + dirʳʰˢ, out, end);
			// update RMB
			src->_SSO23(src->size() + dirᵖᵗʳ
			                        + dirʳʰˢ);
			ptr = out + dirᵖᵗʳ
			          + dirʳʰˢ;
		}
		F::encode(rhs, out, -dirʳʰˢ);

		return *this;
	}
}

#pragma endregion str::handle
#pragma    region str::window

template <typename F, typeᵃʳᵍˢ A> template <long N> constexpr auto x69::str<F, A>::windowᵐᵘᵗ<N>::operator[](usz rhs) noexcept -> handleᵃˡᵗ<'L'>
{
	return {{windowᶠⁱⁿ<N>::operator[](rhs), src}, this};
}

template <typename F, typeᵃʳᵍˢ A> template <long N> constexpr auto x69::str<F, A>::windowᵐᵘᵗ<N>::operator[](use rhs) noexcept -> handleᵃˡᵗ<'R'>
{
	return {{windowᶠⁱⁿ<N>::operator[](rhs), src}, this};
}

template <typename F, typeᵃʳᵍˢ A> template <long N> constexpr auto x69::str<F, A>::windowᵐᵘᵗ<N>::operator[](rtl rhs) noexcept -> handleᵃˡᵗ<'R'>
{
	return {{windowᶠⁱⁿ<N>::operator[](rhs), src}, this};
}

#pragma endregion win::window
#pragma    region win::handle

template <typename F, typeᵃʳᵍˢ A> template <long N> template <char S> constexpr auto x69::str<F, A>::windowᵐᵘᵗ<N>::handleᵃˡᵗ<S>::operator=(code rhs)&& noexcept -> handleᵃˡᵗ&
{
	if constexpr (S == 'L')
	{
		auto& ptr {super::obj(this, &handleᶠⁱⁿ<S>::ptr)};

		if (ptr == nullptr) [[unlikely]] { return *this; }

		auto& beg {super::obj(src, &windowᶠⁱⁿ<N>::beg)};
		auto& end {super::obj(src, &windowᶠⁱⁿ<N>::end)};

		auto dirᵖᵗʳ {F::next(ptr)};
		auto dirʳʰˢ {F::size(rhs)};

		std::move(*this).handleᵐᵘᵗ<S>::operator=(rhs);

		// if shift occurs
		if (dirᵖᵗʳ - dirʳʰˢ != 0)
		{
			const usz dif (ptr - beg);

			// where := [0 < ptr]
			//          [0 < rhs]
			//          [0 < rhs]

			beg = src->src->_head();
			end = src->src->_tail();

			for (auto& [key, off] : super::obj(src, &windowᶠⁱⁿ<N>::logsᴸ))
			{
				if (off != 0 && dif < off) { off = off - dirᵖᵗʳ + dirʳʰˢ; }
			}
		}

		return *this;
	}
	if constexpr (S == 'R')
	{
		auto& ptr {super::obj(this, &handleᶠⁱⁿ<S>::ptr)};

		if (ptr == nullptr) [[unlikely]] { return *this; }

		auto& beg {super::obj(src, &windowᶠⁱⁿ<N>::beg)};
		auto& end {super::obj(src, &windowᶠⁱⁿ<N>::end)};

		auto dirᵖᵗʳ {F::back(ptr)};
		auto dirʳʰˢ {F::size(rhs)};

		std::move(*this).handleᵐᵘᵗ<S>::operator=(rhs);

		// if shift occurs
		if (dirᵖᵗʳ + dirʳʰˢ != 0)
		{
			const usz dif (end - ptr);

			// where := [0 > ptr]
			//          [0 > rhs]
			//          [0 < rhs]

			beg = src->src->_head();
			end = src->src->_tail();

			for (auto& [key, off] : super::obj(src, &windowᶠⁱⁿ<N>::logsᴿ))
			{
				if (off != 0 && off < dif) { off = off + dirᵖᵗʳ - dirʳʰˢ; }
			}
		}

		return *this;
	}
}

#pragma endregion win::handle
