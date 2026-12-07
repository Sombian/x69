#pragma once

//──────────────────"
#include "x69/str.hh"
//──────────────────"

#pragma    region cstr

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::_head() const noexcept -> const unit*
{
	/**/ if constexpr (!requires { decltype(&cstr::_head) /*cast?*/ {&_::_head}; })
	{
		return static_cast<const _&>(*this)._head();
	}
	else if constexpr (requires { {_::head} -> std::convertible_to<const unit*>; })
	{
		return static_cast<const _&>(*this).head;
	}
	else static_assert(false, "cannot get &head");
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::_tail() const noexcept -> const unit*
{
	/**/ if constexpr (!requires { decltype(&cstr::_tail) /*cast?*/ {&_::_tail}; })
	{
		return static_cast<const _&>(*this)._tail();
	}
	else if constexpr (requires { {_::tail} -> std::convertible_to<const unit*>; })
	{
		return static_cast<const _&>(*this).tail;
	}
	else static_assert(false, "cannot get &tail");
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::size() const noexcept -> usize
{
	return detail::ΔCU<F>(_head(), _tail());
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::length() const noexcept -> usize
{
	return detail::ΔCP<F>(_head(), _tail());
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::starts_w(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> inˀ)
	{
		return detail::swith<F, Fˀ>(    _head(),     _tail(),
		                            inˀ._head(), inˀ._tail());
	}
	(txt {inˀ});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::contains(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> inˀ)
	{
		return detail::holds<F, Fˀ>(    _head(),     _tail(),
		                            inˀ._head(), inˀ._tail());
	}
	(txt {inˀ});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::ends_w(auto&& inˀ) const noexcept -> bool requires requires { txt {inˀ}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> inˀ)
	{
		return detail::ewith<F, Fˀ>(    _head(),     _tail(),
		                            inˀ._head(), inˀ._tail());
	}
	(txt {inˀ});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::split(auto&& inˀ) const noexcept -> std::vector<txt<F>> requires requires { txt {inˀ}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> inˀ)
	{
		return detail::split<F, Fˀ>(    _head(),     _tail(),
		                            inˀ._head(), inˀ._tail());
	}
	(txt {inˀ});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::match(auto&& inˀ) const noexcept -> std::vector<txt<F>> requires requires { txt {inˀ}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> inˀ)
	{
		return detail::match<F, Fˀ>(    _head(),     _tail(),
		                            inˀ._head(), inˀ._tail());
	}
	(txt {inˀ});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::substr(usize start, usize until) const noexcept -> txt<F>
{
	return detail::substr<F>(_head(), _tail(), start, until);
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::substr(usize start, magic until) const noexcept -> txt<F>
{
	return detail::substr<F>(_head(), _tail(), start, until);
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::substr(usize start, clamp until) const noexcept -> txt<F>
{
	return detail::substr<F>(_head(), _tail(), start, until);
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::substr(clamp start, magic until) const noexcept -> txt<F>
{
	return detail::substr<F>(_head(), _tail(), start, until);
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::substr(clamp start, clamp until) const noexcept -> txt<F>
{
	return detail::substr<F>(_head(), _tail(), start, until);
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::begin() const noexcept -> cursor<'L'>
{
	return {_head()};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::end() const noexcept -> cursor<'L'>
{
	return {_tail()};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::rbegin() const noexcept -> cursor<'R'>
{
	return {_tail()};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::rend() const noexcept -> cursor<'R'>
{
	return {_head()};
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::it() const noexcept -> std::tuple
<
	std::conditional_t<!F::is_variable && !F::is_stateful, const _&, window<N>>, usize // sometimes &self is sufficient
>
{
	return {{_head(), _tail()}, 0};
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::it() /*&*/ noexcept -> std::tuple
<
	std::conditional_t<!F::is_variable && !F::is_stateful, /*&*/ _&, window<N>>, usize // sometimes &self is sufficient
>
{
	return {{_head(), _tail()}, 0};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::operator[](usize rhs) const noexcept -> handle<'L'>
{
	return {detail::substr<F>(_head(), _tail(), rhs)};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::operator[](magic rhs) const noexcept -> handle<'R'>
{
	return {detail::substr<F>(_head(), _tail(), rhs)};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::operator[](clamp rhs) const noexcept -> handle<'R'>
{
	return {detail::substr<F>(_head(), _tail(), rhs)};
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::operator==(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> rhs)
	{
		return detail::equal<F, Fˀ>(    _head(),     _tail(),
		                            rhs._head(), rhs._tail());
	}
	(txt {rhs});
}

template <typename _, typename F> constexpr auto x69::API::cstr<_, F>::operator!=(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; }
{
	return [this]<typename Fˀ>([[maybe_unused]] txt<Fˀ> rhs)
	{
		return !detail::equal<F, Fˀ>(    _head(),     _tail(),
		                             rhs._head(), rhs._tail());
	}
	(txt {rhs});
}

#pragma endregion cstr
#pragma    region cstr::handle

template <typename _, typename F> template <char S> constexpr x69::API::cstr<_, F>::handle<S>::operator x69::codeᵖᵗ() const&& noexcept // explicit '\0'
{
	if constexpr (S == 'L')
	{
		if (ptr == nullptr) [[unlikely]] { return '\0'; }

		codeᵖᵗ out;

		auto dir {F::next(ptr)};
		F::decode(ptr, out, dir);

		return out;
	}
	if constexpr (S == 'R')
	{
		if (ptr == nullptr) [[unlikely]] { return '\0'; }

		codeᵖᵗ out;

		auto dir {F::back(ptr)};
		F::decode(ptr, out, dir);

		return out;
	}
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::handle<S>::operator==(codeᵖᵗ rhs) const&& noexcept -> bool
{
	return ptr != nullptr && // always! false
	std::move(*this).operator codeᵖᵗ() == rhs;
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::handle<S>::operator!=(codeᵖᵗ rhs) const&& noexcept -> bool
{
	return ptr != nullptr && // always! false
	std::move(*this).operator codeᵖᵗ() != rhs;
}

#pragma endregion cstr::handle
#pragma    region cstr::cursor

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator*() const noexcept -> value_type
{
	if constexpr (S == 'L')
	{
		if (ptr == nullptr) [[unlikely]] { return '\0'; }

		codeᵖᵗ out;

		auto dir {F::next(ptr)};
		F::decode(ptr, out, dir);

		return out;
	}
	if constexpr (S == 'R')
	{
		if (ptr == nullptr) [[unlikely]] { return '\0'; }

		codeᵖᵗ out;

		auto dir {F::back(ptr)};
		F::decode(ptr, out, dir);

		return out;
	}
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator++(   ) noexcept -> cursor&
{
	if constexpr (S == 'L')
	{
		//    ┌────────────┐
		//    │ 0 < stride │
		//    └────[↓↓]────┘
		ptr += F::next(ptr);

		return *this;
	}
	if constexpr (S == 'R')
	{
		//    ┌────────────┐
		//    │ stride < 0 │
		//    └────[↓↓]────┘
		ptr += F::back(ptr);

		return *this;
	}
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator--(   ) noexcept -> cursor&
{
	if constexpr (S == 'L')
	{
		//    ┌────────────┐
		//    │ stride < 0 │
		//    └────[↓↓]────┘
		ptr += F::back(ptr);

		return *this;
	}
	if constexpr (S == 'R')
	{
		//    ┌────────────┐
		//    │ 0 < stride │
		//    └────[↓↓]────┘
		ptr += F::next(ptr);

		return *this;
	}
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator++(int) noexcept -> cursor
{
	const auto copy {*this};
	              ++(*this);

	return copy;
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator--(int) noexcept -> cursor
{
	const auto copy {*this};
	              --(*this);

	return copy;
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator==(const cursor& rhs) const noexcept -> bool
{
	return ptr == rhs.ptr;
}

template <typename _, typename F> template <char S> constexpr auto x69::API::cstr<_, F>::cursor<S>::operator!=(const cursor& rhs) const noexcept -> bool
{
	return ptr != rhs.ptr;
}

#pragma endregion cstr::cursor
#pragma    region cstr::window

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::window<N>::operator[]([[maybe_unused]] usize rhs) noexcept -> handle<'L'>
{
	if (rhs == usize {0}) [[unlikely]] { return {  beg  }; }
	if (beg == /*&*/ end) [[unlikely]] { return {nullptr}; }

	const auto fmt {_ranksᴸ()};

	const auto MRU {fmt[N - N]};
	const auto LRU {fmt[N - 1]};

	const unit* ptr {nullptr};

	usize hit {SIZE_MAX};
	usize NTH {SIZE_MAX};

	if (logsᴸ[MRU].key != 0)
	{
		for (const auto i : fmt)
		{
			const auto& key {logsᴸ[i].key};
			const auto& off {logsᴸ[i].off};

			if ((key < rhs ? static_cast<usize>(rhs - key)
			               : static_cast<usize>(key - rhs))
			               <
			    (hit < rhs ? static_cast<usize>(rhs - hit)
			               : static_cast<usize>(hit - rhs)))
			{
				ptr = beg + off;
				hit =       key;
				NTH =       (i);

				if (hit == rhs)
				{
					// write := {ROW}
					mapᴸ |= ROWᴺ[NTH];
					// clear := {COL}
					mapᴸ &= COLᴺ[NTH];

					return {ptr};
				}
			}
		}

		assert(hit != SIZE_MAX);
		assert(NTH != SIZE_MAX);

		/**/ if (rhs < hit)
		{
			// ┌───────┬───────┬───────┐
			// │ <...> │ <...> │ <...> │
			// ↑───────↑───────↑───────↑
			// beg  →  rhs  ←  hit     end

			const auto b2r {      rhs};
			const auto r2h {hit - rhs};

			/**/ if (b2r == r2h)
			{
				ptr = beg; // reset

				for (usize i {0}; i < b2r; ++i)
				{
					ptr += F::next(ptr); // LTR
				}
			}
			else if (b2r < r2h)
			{
				ptr = beg; // reset

				for (usize i {0}; i < b2r; ++i)
				{
					ptr += F::next(ptr); // LTR
				}
			}
			else if (b2r > r2h)
			{
				// ptr = beg; // reset

				for (usize i {0}; i < r2h; ++i)
				{
					ptr += F::back(ptr); // RTL
				}
			}
		}
		else if (hit < rhs)
		{
			// ┌───────┬───────┬───────┐
			// │ <...> │ <...> │ <...> │
			// ↑───────↑───────↑───────↑
			// beg     hit  →  rhs     end

			// const auto b2h {      top};
			   const auto h2r {rhs - hit};

			for (usize i {0}; i < h2r; ++i)
			{
				ptr += // LTR
				F::next(ptr);

				if (ptr == end)
				{
					logsᴸ[LRU] = logᴸ
					{
						.key = i,
						.off = 0,
					};
					// write := {ROW}
					mapᴸ |= ROWᴺ[LRU];
					// clear := {COL}
					mapᴸ &= COLᴺ[LRU];

					return {nullptr};
				}
			}
		}
	}
	else [[unlikely]]
	{
		// ┌───────┬───────┐
		// │ <...> │ <...> │
		// ↑───────↑───────↑
		// beg  →  rhs     end

		ptr = beg; // reset

		for (usize i {0}; i < rhs; ++i)
		{
			ptr += // LTR
			F::next(ptr);

			if (ptr == end)
			{
				logsᴸ[LRU] = logᴸ
				{
					.key = i,
					.off = 0,
				};
				// write := {ROW}
				mapᴸ |= ROWᴺ[LRU];
				// clear := {COL}
				mapᴸ &= COLᴺ[LRU];

				return {nullptr};
			}
		}
	}

	logsᴸ[LRU] = logᴸ
	{
		.key = static_cast<usize>(      rhs),
		.off = static_cast<usize>(ptr - beg),
	};
	// write := {ROW}
	mapᴸ |= ROWᴺ[LRU];
	// clear := {COL}
	mapᴸ &= COLᴺ[LRU];

	assert(beg <= ptr);
	assert(ptr <= end);
	// sanity check; if this triggers then... GL 💀
	assert(ptr == detail::substr<F>(beg, end, rhs));

	return {ptr};
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::window<N>::operator[]([[maybe_unused]] magic rhs) noexcept -> handle<'R'>
{
	return {end};
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::window<N>::operator[]([[maybe_unused]] clamp rhs) noexcept -> handle<'R'>
{
	if (rhs == clamp {0}) [[unlikely]] { return {  end  }; }
	if (beg == /*&*/ end) [[unlikely]] { return {nullptr}; }

	const auto fmt {_ranksᴸ()};

	const auto MRU {fmt[N - N]};
	const auto LRU {fmt[N - 1]};

	const unit* ptr {nullptr};

	usize hit {SIZE_MAX};
	usize NTH {SIZE_MAX};

	if (logsᴿ[MRU].key != 0)
	{
		for (const auto i : fmt)
		{
			const auto& key {logsᴿ[i].key};
			const auto& off {logsᴿ[i].off};

			if ((key < rhs ? clamp {rhs - key}
			               : clamp {key - rhs})
			               <
			    (hit < rhs ? clamp {rhs - hit}
			               : clamp {hit - rhs}))
			{
				ptr = end - off;
				hit =       key;
				NTH =       (i);

				if (hit == rhs)
				{
					// write := {ROW}
					mapᴿ |= ROWᴺ[NTH];
					// clear := {COL}
					mapᴿ &= COLᴺ[NTH];

					return {ptr};
				}
			}
		}

		assert(hit != SIZE_MAX);
		assert(NTH != SIZE_MAX);

		/**/ if (rhs < hit)
		{
			// ┌───────┬───────┬───────┐
			// │ <...> │ <...> │ <...> │
			// ↑───────↑───────↑───────↑
			// beg     hit  →  rhs  ←  end

			const auto h2r {hit - rhs};
			const auto r2e {      rhs};

			/**/ if (h2r == r2e)
			{
				// ptr = end; // reset

				for (usize i {0}; i < h2r; ++i)
				{
					ptr += F::next(ptr); // LTR
				}
			}
			else if (h2r < r2e)
			{
				// ptr = end; // reset

				for (usize i {0}; i < h2r; ++i)
				{
					ptr += F::next(ptr); // LTR
				}
			}
			else if (h2r > r2e)
			{
				ptr = end; // reset

				for (usize i {0}; i < r2e; ++i)
				{
					ptr += F::back(ptr); // RTL
				}
			}
		}
		else if (hit < rhs)
		{
			// ┌───────┬───────┬───────┐
			// │ <...> │ <...> │ <...> │
			// ↑───────↑───────↑───────↑
			// beg     rhs  ←  hit     end

			   const auto r2h {rhs - hit};
			// const auto h2e {      hit};

			for (usize i {0}; i < r2h; ++i)
			{
				ptr += // LTR
				F::back(ptr);

				if (ptr == beg)
				{
					logsᴿ[LRU] = logᴿ
					{
						.key = i,
						.off = 0,
					};
					// write := {ROW}
					mapᴿ |= ROWᴺ[LRU];
					// clear := {COL}
					mapᴿ &= COLᴺ[LRU];

					return {nullptr};
				}
			}
		}
	}
	else [[unlikely]]
	{
		// ┌───────┬───────┐
		// │ <...> │ <...> │
		// ↑───────↑───────↑
		// beg     rhs  ←  end

		ptr = end; // reset

		for (usize i {0}; i < rhs; ++i)
		{
			ptr += // LTR
			F::back(ptr);

			if (ptr == beg)
			{
				logsᴿ[LRU] = logᴿ
				{
					.key = i,
					.off = 0,
				};
				// write := {ROW}
				mapᴿ |= ROWᴺ[LRU];
				// clear := {COL}
				mapᴿ &= COLᴺ[LRU];

				return {nullptr};
			}
		}
	}

	logsᴿ[LRU] = logᴿ
	{
		.key = static_cast<usize>(      rhs),
		.off = static_cast<usize>(end - ptr),
	};
	// write := {ROW}
	mapᴿ |= ROWᴺ[LRU];
	// clear := {COL}
	mapᴿ &= COLᴺ[LRU];

	assert(beg <= ptr);
	assert(ptr <= end);
	// sanity check; if this triggers then... GL 💀
	assert(ptr == detail::substr<F>(beg, end, rhs));

	return {ptr};
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::window<N>::_ranksᴸ() const noexcept -> std::array<u8, N>
{
	constexpr usize MSK {(WORD {1} << N) - 1};

	[[maybe_unused]] std::array<u8, N> out {};

	for (usize i {0}; i < N; ++i)
	{
		const auto row {mapᴸ >> (N*i) & MSK};
		// mapping := hamming weight → rank
		out[N - std::popcount(row) - 1] = i;
	}

	return out;
}

template <typename _, typename F> template <long N> constexpr auto x69::API::cstr<_, F>::window<N>::_ranksᴿ() const noexcept -> std::array<u8, N>
{
	constexpr usize MSK {(WORD {1} << N) - 1};

	[[maybe_unused]] std::array<u8, N> out {};

	for (usize i {0}; i < N; ++i)
	{
		const auto row {mapᴿ >> (N*i) & MSK};
		// mapping := hamming weight → rank
		out[N - std::popcount(row) - 1] = i;
	}

	return out;
}

#pragma endregion cstr::window
#pragma    region cat

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <typename F,
                                                                                           typeᵃʳᵍˢ Aˀ> constexpr x69::API::concat<Tᴺ...>::operator x69::str<F, Aˀ>() const noexcept
{
	str<F, Aˀ> out;

	usize size {0};

	[&]<usize... I>(std::index_sequence<I...>)
	{
		([&]<typename Fˀ>(txt<Fˀ> e)
		{
			size += detail::ΔCU<F, Fˀ>(e._head(),
			                           e._tail());
		}
		(txt {std::get<I>(args)}), ...);
	}
	(std::make_index_sequence<sizeof...(Tᴺ)>{});

	// just enough..?
	 out.spare(size);
	out._SSO23(size);

	auto* dest {out._head()};

	[&]<usize... I>(std::index_sequence<I...>)
	{
		([&]<typename Fˀ>(txt<Fˀ> e)
		{
			dest += detail::copy<F, Fˀ>(dest, e._head(),
			                                  e._tail());
		}
		(txt {std::get<I>(args)}), ...);
	}
	(std::make_index_sequence<sizeof...(Tᴺ)>{});

	return out;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::begin() const noexcept -> cursor<'L'>
{
	needle<'L'> out {this, MINᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴸᵀᴿ(MINᴵ, [&]<typename F>(txt<F> e)
	{
		out._CIᴼ(e);
		// terminate
		return true;
	});

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::end() const noexcept -> cursor<'L'>
{
	needle<'L'> out {this, MAXᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴿᵀᴸ(MAXᴵ, [&]<typename F>(txt<F> e)
	{
		out._HOᴺ(e);
		// terminate
		return true;
	});

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::rbegin() const noexcept -> cursor<'R'>
{
	needle<'R'> out {this, MAXᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴿᵀᴸ(MAXᴵ, [&]<typename F>(txt<F> e)
	{
		out._CIᴺ(e);
		// terminate
		return true;
	});

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::rend() const noexcept -> cursor<'R'>
{
	needle<'R'> out {this, MINᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴸᵀᴿ(MINᴵ, [&]<typename F>(txt<F> e)
	{
		out._HOᴼ(e);
		// terminate
		return true;
	});

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator[](usize rhs) const noexcept -> handle<'L'>
{
	needle<'L'> out {this, MINᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴸᵀᴿ(MINᴵ, [&]<typename F>(txt<F> e)
	{
		out._CIᴼ(e);
		// terminate
		return true;
	});

	for (usize i {0}; i < rhs; ++i)
	{
		++out; // pin-point haysack
	}

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator[](magic rhs) const noexcept -> handle<'R'>
{
	needle<'R'> out {this, MAXᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴿᵀᴸ(MAXᴵ, [&]<typename F>(txt<F> e)
	{
		out._CIᴺ(e);
		// terminate
		return true;
	});

	// for (usize i {0}; i < rhs; ++i)
	// {
	//     ++out; // pin-point haysack
	// }

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator[](clamp rhs) const noexcept -> handle<'R'>
{
	needle<'R'> out {this, MAXᴵ, nullptr,
	                             nullptr,
	                             nullptr};

	_atᴿᵀᴸ(MAXᴵ, [&]<typename F>(txt<F> e)
	{
		out._CIᴺ(e);
		// terminate
		return true;
	});

	for (usize i {0}; i < rhs; ++i)
	{
		++out; // pin-point haysack
	}

	return {out};
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator==(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; }
{
	return std::ranges::equal(*this, txt {rhs});
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <typename... Tᴹ> constexpr auto x69::API::concat<Tᴺ...>::operator==(const concat<Tᴹ...>& rhs) const noexcept -> bool
{
	return std::ranges::equal(*this, rhs);
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator!=(auto&& rhs) const noexcept -> bool requires requires { txt {rhs}; }
{
	return !std::ranges::equal(*this, txt {rhs});
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <typename... Tᴹ> constexpr auto x69::API::concat<Tᴺ...>::operator!=(const concat<Tᴹ...>& rhs) const noexcept -> bool
{
	return !std::ranges::equal(*this, rhs);
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator+(auto&& rhs) const& noexcept -> concat<Tᴺ..., decltype(rhs)> requires requires { txt {rhs}; }
{
	return std::make_from_tuple<concat<Tᴺ..., decltype(rhs)>>(std::tuple_cat(args, std::forward_as_tuple(rhs)));
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <typename... Tᴹ> constexpr auto x69::API::concat<Tᴺ...>::operator+(const concat<Tᴹ...>& rhs) const& noexcept -> concat<Tᴺ..., Tᴹ...>
{
	return std::make_from_tuple<concat<Tᴺ..., Tᴹ...>>(std::tuple_cat(args, rhs.args));
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::operator+(auto&& rhs) const&& noexcept -> concat<Tᴺ..., decltype(rhs)> requires requires { txt {rhs}; }
{
	return std::make_from_tuple<concat<Tᴺ..., decltype(rhs)>>(std::tuple_cat(args, std::forward_as_tuple(rhs)));
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <typename... Tᴹ> constexpr auto x69::API::concat<Tᴺ...>::operator+(const concat<Tᴹ...>& rhs) const&& noexcept -> concat<Tᴺ..., Tᴹ...>
{
	return std::make_from_tuple<concat<Tᴺ..., Tᴹ...>>(std::tuple_cat(args, rhs.args));
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::_atᴸᵀᴿ(const slot& i, auto&& fn) const // typeof(i) := ref enables LTR fall-through sort of mechanism
// (optional) error-free (contract) interface
noexcept ((std::is_nothrow_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
-> void requires ((std::is_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
{
	constexpr const auto N {sizeof...(Tᴺ) * 0};

	[&]<usize... I>(std::index_sequence<I...>)
	{
		((i == N + I && // short-circuit; INDEX
		fn(txt {std::get<N + I>(args)})) || ...);
	}
	(std::make_index_sequence<sizeof...(Tᴺ)>{});
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) constexpr auto x69::API::concat<Tᴺ...>::_atᴿᵀᴸ(const slot& i, auto&& fn) const // typeof(i) := ref enables RTL fall-through sort of mechanism
// (optional) error-free (contract) interface
noexcept ((std::is_nothrow_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
-> void requires ((std::is_invocable_r_v<bool, decltype(fn), decltype(txt {std::declval<Tᴺ&>()})> && ...))
{
	constexpr const auto N {sizeof...(Tᴺ) - 1};

	[&]<usize... I>(std::index_sequence<I...>)
	{
		((i == N - I && // short-circuit; INDEX
		fn(txt {std::get<N - I>(args)})) || ...);
	}
	(std::make_index_sequence<sizeof...(Tᴺ)>{});
}

#pragma endregion cat
#pragma    region cat::needle

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator*() const noexcept -> codeᵖᵗ
{
	assert(ctx >= src->MINᴵ);
	assert(ctx <= src->MAXᴵ);

	if constexpr (S == 'L')
	{
		codeᵖᵗ out;

		src->_atᴸᵀᴿ(ctx, [&]<typename F>(txt<F> e)
		{
			typedef typename F::codeᵘᵗ unit;

			auto dir {F::next(static_cast<const unit*>(ptr))};
			F::decode(static_cast<const unit*>(ptr), out, dir);

			// terminate
			return true;
		});

		return out;
	}
	if constexpr (S == 'R')
	{
		codeᵖᵗ out;

		src->_atᴿᵀᴸ(ctx, [&]<typename F>(txt<F> e)
		{
			typedef typename F::codeᵘᵗ unit;

			auto dir {F::back(static_cast<const unit*>(ptr))};
			F::decode(static_cast<const unit*>(ptr), out, dir);

			// terminate
			return true;
		});

		return out;
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator++(   ) noexcept -> needle&
{
	if constexpr (S == 'L')
	{
		if (ptr != end) [[likely]]
		{
			src->_atᴸᵀᴿ(ctx, [&]<typename F>(txt<F> e)
			{
				typedef typename F::codeᵘᵗ unit;

				auto dir {F::next(static_cast<const unit*>(ptr))};
				ptr = static_cast<const unit*>(ptr) + dir; // > 0

				// terminate
				return true;
			});
		}
		else if (ctx != src->MAXᴵ)
		{
			++ctx;

			src->_atᴸᵀᴿ(ctx, [&]<typename F>(txt<F> e)
			{
				if (e.size() == 0) return ++ctx, false;

				/**/ if (ctx == src->MAXᴵ) { _HOᴼ(e); }
				else if (ctx != src->MAXᴵ) { _CIᴼ(e); }

				// terminate
				return true;
			});
		}

		return *this;
	}
	if constexpr (S == 'R')
	{
		if (ptr != beg) [[likely]]
		{
			src->_atᴿᵀᴸ(ctx, [&]<typename F>(txt<F> e)
			{
				typedef typename F::codeᵘᵗ unit;

				auto dir {F::back(static_cast<const unit*>(ptr))};
				ptr = static_cast<const unit*>(ptr) + dir; // < 0

				// terminate
				return true;
			});
		}
		else if (ctx == src->MINᴵ)
		{
			--ctx;

			src->_atᴿᵀᴸ(ctx, [&]<typename F>(txt<F> e)
			{
				if (e.size() == 0) return --ctx, false;

				/**/ if (ctx == src->MINᴵ) { _HOᴺ(e); }
				else if (ctx != src->MINᴵ) { _CIᴺ(e); }

				// terminate
				return true;
			});
		}

		return *this;
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator--(   ) noexcept -> needle&
{
	if constexpr (S == 'L')
	{
		if (ptr != beg) [[likely]]
		{
			src->_atᴸᵀᴿ(ctx, [&]<typename F>(txt<F> e)
			{
				typedef typename F::codeᵘᵗ unit;

				auto dir {F::back(static_cast<const unit*>(ptr))};
				ptr = static_cast<const unit*>(ptr) + dir; // < 0

				// terminate
				return true;
			});
		}
		else if (ctx != src->MINᴵ)
		{
			--ctx;

			src->_atᴸᵀᴿ(ctx, [&]<typename F>(txt<F> e)
			{
				if (e.size() == 0) return --ctx, false;

				_CIᴺ(e); // always closed interval ptr

				// terminate
				return true;
			});
		}

		return *this;
	}
	if constexpr (S == 'R')
	{
		if (ptr != end) [[likely]]
		{
			src->_atᴿᵀᴸ(ctx, [&]<typename F>(txt<F> e)
			{
				typedef typename F::codeᵘᵗ unit;

				auto dir {F::next(static_cast<const unit*>(ptr))};
				ptr = static_cast<const unit*>(ptr) + dir; // > 0

				// terminate
				return true;
			});
		}
		else if (ctx != src->MAXᴵ)
		{
			++ctx;

			src->_atᴿᵀᴸ(ctx, [&]<typename F>(txt<F> e)
			{
				if (e.size() == 0) return ++ctx, false;

				_CIᴼ(e); // always closed interval ptr

				// terminate
				return true;
			});
		}

		return *this;
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator++(int) noexcept -> needle
{
	const auto copy {*this};
	              ++(*this);

	return copy;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator--(int) noexcept -> needle
{
	const auto copy {*this};
	              --(*this);

	return copy;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator==(const needle& rhs) const noexcept -> bool
{
	return src == rhs.src
	       &&
	       ctx == rhs.ctx
	       &&
	       ptr == rhs.ptr;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::operator!=(const needle& rhs) const noexcept -> bool
{
	return src != rhs.src
	       ||
	       ctx != rhs.ctx
	       ||
	       ptr != rhs.ptr;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> template <typename F> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::_HOᴼ(txt<F> inˀ) noexcept -> void
{
	if constexpr (S == 'L')
	{
		ptr = beg = inˀ._head();
		      end = inˀ._tail();
	}
	if constexpr (S == 'R')
	{
		ptr = beg = inˀ._head();
		      end = inˀ._tail();
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> template <typename F> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::_HOᴺ(txt<F> inˀ) noexcept -> void
{
	if constexpr (S == 'L')
	{
		      beg = inˀ._head();
		ptr = end = inˀ._tail();
	}
	if constexpr (S == 'R')
	{
		      beg = inˀ._head();
		ptr = end = inˀ._tail();
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> template <typename F> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::_CIᴼ(txt<F> inˀ) noexcept -> void
{
	if constexpr (S == 'L')
	{
		// [!] transform half-open into closed-interval
		ptr = beg = inˀ._head()                       ;
		      end = inˀ._tail() + F::back(inˀ._tail());
	}
	if constexpr (S == 'R')
	{
		// [!] transform half-open into closed-interval
		ptr = beg = inˀ._head() + F::next(inˀ._head());
		      end = inˀ._tail()                       ;
	}
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> template <typename F> constexpr auto x69::API::concat<Tᴺ...>::needle<S>::_CIᴺ(txt<F> inˀ) noexcept -> void
{
	if constexpr (S == 'L')
	{
		// [!] transform half-open into closed-interval
		      beg = inˀ._head()                       ;
		ptr = end = inˀ._tail() + F::back(inˀ._tail());
	}
	if constexpr (S == 'R')
	{
		// [!] transform half-open into closed-interval
		      beg = inˀ._head() + F::next(inˀ._head());
		ptr = end = inˀ._tail()                       ;
	}
}

#pragma endregion cat::needle
#pragma    region cat::handle

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr x69::API::concat<Tᴺ...>::handle<S>::operator x69::codeᵖᵗ() const&& noexcept // getter..?
{
	return *ptr;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::handle<S>::operator==(codeᵖᵗ rhs) const&& noexcept -> bool
{
	return *ptr == rhs;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::handle<S>::operator!=(codeᵖᵗ rhs) const&& noexcept -> bool
{
	return *ptr != rhs;
}

#pragma endregion cat::handle
#pragma    region cat::cursor

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator*() const noexcept -> value_type
{
	return *ptr;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator++(   ) noexcept -> cursor&
{
	       ++ptr;
	return *this;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator--(   ) noexcept -> cursor&
{
	       --ptr;
	return *this;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator++(int) noexcept -> cursor
{
	const auto copy {*this};
	              ++(*this);

	return copy;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator--(int) noexcept -> cursor
{
	const auto copy {*this};
	              --(*this);

	return copy;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator==(const cursor& rhs) const noexcept -> bool
{
	return ptr == rhs.ptr;
}

template <typename... Tᴺ> requires (requires (Tᴺ& t) { ::x69::txt {t}; } && ...) template <char S> constexpr auto x69::API::concat<Tᴺ...>::cursor<S>::operator!=(const cursor& rhs) const noexcept -> bool
{
	return ptr != rhs.ptr;
}

#pragma endregion cat::cursor
#pragma    region detail

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::ΔCU(const typename Fᵒᵘᵗ::codeᵘᵗ* head,
                                                         const typename Fᵒᵘᵗ::codeᵘᵗ* tail) noexcept -> usize
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	return tail - head;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::ΔCP(const typename Fᵒᵘᵗ::codeᵘᵗ* head,
                                                         const typename Fᵒᵘᵗ::codeᵘᵗ* tail) noexcept -> usize
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	if constexpr (!Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		return tail - head;
	}

	// typename Fˢʳᶜ::stride dir;
	   typename Fᵒᵘᵗ::stride dir;

	usize out {0};

	for (const unit* ptr {head}; ptr < tail; ptr += dir,
	                                         out += (1))
	{
		dir = Fᵒᵘᵗ::next(ptr);
	}
	return out;
}

template <typename Fᵒᵘᵗ,
          typename Fˢʳᶜ> constexpr auto x69::detail::ΔCU(const typename Fˢʳᶜ::codeᵘᵗ* head,
                                                         const typename Fˢʳᶜ::codeᵘᵗ* tail) noexcept -> usize
{
	typedef typename Fᵒᵘᵗ::codeᵘᵗ unitᵒ;
	typedef typename Fˢʳᶜ::codeᵘᵗ unitˢ;

	if constexpr (!Fˢʳᶜ::is_variable
	              &&
	              !Fˢʳᶜ::is_stateful
	              &&
	              !Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		return tail - head;
	}

	typename Fˢʳᶜ::stride dirˢ;
	typename Fᵒᵘᵗ::stride dirᵒ;

	usize out {0};

	for (const unitˢ* ptr {head}; ptr < tail; ptr += dirˢ,
	                                          out += dirᵒ)
	{
		codeᵖᵗ tmp;

		/*&*/ dirˢ = Fˢʳᶜ::next(ptr);
		Fˢʳᶜ::decode(ptr, tmp, dirˢ);
		/*&*/ dirᵒ = Fᵒᵘᵗ::size(tmp);
	}
	return out;
}

template <typename Fᵒᵘᵗ,
          typename Fˢʳᶜ> constexpr auto x69::detail::copy(typename Fᵒᵘᵗ::codeᵘᵗ* dest, const typename Fˢʳᶜ::codeᵘᵗ* head,
                                                                                       const typename Fˢʳᶜ::codeᵘᵗ* tail) noexcept -> usize
{
	if constexpr (std::is_same_v<Fᵒᵘᵗ, Fˢʳᶜ>)
	{
		   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
		// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

		const auto N {detail::ΔCU<Fᵒᵘᵗ>(head, tail)};

		// assert(head <= tail);

		if (head >= tail) [[unlikely]] { return 0; }
		if (dest == head) [[unlikely]] { return N; }

		/**/ if (dest < head)
		{
			//           head         tail
			//           ↓            ↓
			// ┌───┬─────┬────────────┬───┐
			// │ ? │ gap │ [[buffer]] │ ? │
			// ├───┼─────┴──────┬─────┼───┤
			// │ ? │ [[buffer]] │ gap │ ? │
			// └───┴────────────┴─────┴───┘
			//     ↑            ↑
			//     dest         last

			for (usize i {0}; i < N; ++i)
			{
				*(dest+i+0) = *(head+i+0);
			}
		}
		else if (dest > head)
		{
			//     head         tail
			//     ↓            ↓
			// ┌───┬────────────┬─────┬───┐
			// │ ? │ [[buffer]] │ gap │ ? │
			// ├───┼─────┬──────┴─────┼───┤
			// │ ? │ gap │ [[buffer]] │ ? │
			// └───┴─────┴────────────┴───┘
			//           ↑            ↑
			//           dest         last

			unit* last {dest + N};

			for (usize i {0}; i < N; ++i)
			{
				*(last-i-1) = *(tail-i-1);
			}
		}
		return N; // ΔCU<Fᵒᵘᵗ>(head, tail)
	}
	if constexpr (!std::is_same_v<Fᵒᵘᵗ, Fˢʳᶜ>)
	{
		typedef typename Fᵒᵘᵗ::codeᵘᵗ unitᵒ;
		typedef typename Fˢʳᶜ::codeᵘᵗ unitˢ;

		const unitˢ* src {head};
		/*&*/ unitᵒ* out {dest};

		typename Fˢʳᶜ::stride dirˢ;
		typename Fᵒᵘᵗ::stride dirᵒ;

		for (codeᵖᵗ tmp; src < tail; src += dirˢ,
		                             out += dirᵒ)
		{
			/*&*/ dirˢ = Fˢʳᶜ::next(src);
			Fˢʳᶜ::decode(src, tmp, dirˢ);

			/*&*/ dirᵒ = Fᵒᵘᵗ::size(tmp);
			Fᵒᵘᵗ::encode(tmp, out, dirᵒ);
		}
		return detail::ΔCU<Fᵒᵘᵗ>(dest, out);
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::equal(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (lhs0 == rhs0 && lhsN == rhsN)
		{
			return true;
		}

		if (detail::ΔCU<Fˡʰˢ>(lhs0, lhsN)
		    !=
		    detail::ΔCU<Fʳʰˢ>(rhs0, rhsN))
		{
			return false;
		}

		const unit* lhs {lhs0};
		const unit* rhs {rhs0};

		while (rhs < rhsN)
		{
			if (*lhs != *rhs)
			{
				return false;
			}
			++lhs;
			++rhs;
		}
		return true;
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		const unitˡ* lhs {lhs0};
		const unitʳ* rhs {rhs0};

		codeᵖᵗ lhsV;
		codeᵖᵗ rhsV;

		typename Fˡʰˢ::stride dirˡ;
		typename Fʳʰˢ::stride dirʳ;

		for (; lhs < lhsN && rhs < rhsN; lhs += dirˡ,
		                                 rhs += dirʳ)
		{
			/*&*/ dirˡ = Fˡʰˢ::next(lhs);
			Fˡʰˢ::decode(lhs, lhsV, dirˡ);

			/*&*/ dirʳ = Fʳʰˢ::next(rhs);
			Fʳʰˢ::decode(rhs, rhsV, dirʳ);

			if (lhsV != rhsV)
			{
				return false;
			}
		}
		return lhs == lhsN && rhs == rhsN;
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::swith(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool
{

	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		if (lhs0 == rhs0 && lhsN >= rhsN)
		{
			return true;
		}

		if (detail::ΔCU<Fˡʰˢ>(lhs0, lhsN)
		    <
		    detail::ΔCU<Fʳʰˢ>(rhs0, rhsN))
		{
			return false;
		}

		const unit* lhs {lhs0};
		const unit* rhs {rhs0};

		while (rhs < rhsN)
		{
			if (*lhs != *rhs)
			{
				return false;
			}
			++lhs;
			++rhs;
		}
		return true; // lhsL >= rhsL
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		const unitˡ* lhs {lhs0};
		const unitʳ* rhs {rhs0};

		codeᵖᵗ lhsV;
		codeᵖᵗ rhsV;

		typename Fˡʰˢ::stride dirˡ;
		typename Fʳʰˢ::stride dirʳ;

		for (; lhs < lhsN && rhs < rhsN; lhs += dirˡ,
		                                 rhs += dirʳ)
		{
			/*&*/ dirˡ = Fˡʰˢ::next(lhs);
			Fˡʰˢ::decode(lhs, lhsV, dirˡ);

			/*&*/ dirʳ = Fʳʰˢ::next(rhs);
			Fʳʰˢ::decode(rhs, rhsV, dirʳ);

			if (lhsV != rhsV)
			{
				return false;
			}
		}
		return rhs == rhsN;
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::ewith(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		if (lhs0 == rhs0 && lhsN >= rhsN)
		{
			return true;
		}

		if (detail::ΔCU<Fˡʰˢ>(lhs0, lhsN)
		    <
		    detail::ΔCU<Fʳʰˢ>(rhs0, rhsN))
		{
			return false;
		}

		const unit* lhs {lhsN};
		const unit* rhs {rhsN};

		while (rhs0 < rhs)
		{
			--lhs;
			--rhs;

			if (*lhs != *rhs)
			{
				return false;
			}
		}
		return true; // lhsL >= rhsL
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		const unitˡ* lhs {lhsN};
		const unitʳ* rhs {rhsN};

		codeᵖᵗ lhsV;
		codeᵖᵗ rhsV;

		typename Fˡʰˢ::stride dirˡ;
		typename Fʳʰˢ::stride dirʳ;

		for (; lhs0 < lhs && rhs0 < rhs; lhs += dirˡ,
		                                 rhs += dirʳ)
		{
			/*&*/ dirˡ = Fˡʰˢ::back(lhs);
			Fˡʰˢ::decode(lhs, lhsV, dirˡ);

			/*&*/ dirʳ = Fʳʰˢ::back(rhs);
			Fʳʰˢ::decode(rhs, rhsV, dirʳ);

			if (lhsV != rhsV)
			{
				return false;
			}
		}
		return rhs == rhs0;
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::holds(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> bool
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		bool out {false};

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			return !(out = true);
		});
		return out; // @see (↑↑↑)
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (rhs0 == rhsN) // RHS is empty
		{
			return true;
		}

		bool out {false};

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			return !(out = true);
		});
		return out; // @see (↑↑↑)
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::split(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> std::vector<txt<Fˡʰˢ>>
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (rhs0 == rhsN) // RHS is empty
		{
			return {};
		}

		std::vector<txt<Fˡʰˢ>> out;

		const unit* last {lhs0};

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			out.emplace_back(last, head);

			last = tail;

			return true; // exhaust..!
		});

		if (last != lhs0 && last < lhsN)
		{
			out.emplace_back(last, lhsN);
		}

		if (out.size() == 0) [[unlikely]]
		{
			out.emplace_back(lhs0, lhsN);
		}

		return out;
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (rhs0 == rhsN) // RHS is empty
		{
			return {};
		}

		std::vector<txt<Fˡʰˢ>> out;

		const unitˡ* last {lhs0};

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			out.emplace_back(last, head);

			last = tail;

			return true; // exhaust..!
		});

		if (last != lhs0 && last < lhsN)
		{
			out.emplace_back(last, lhsN);
		}

		if (out.size() == 0) [[unlikely]]
		{
			out.emplace_back(lhs0, lhsN);
		}

		return out;
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::match(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                           const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN) noexcept -> std::vector<txt<Fˡʰˢ>>
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		if (rhs0 == rhsN) // RHS is empty
		{
			return {};
		}

		std::vector<txt<Fˡʰˢ>> out;

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			out.emplace_back(head, tail);

			return true; // exhaust..!
		});

		return out;
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (rhs0 == rhsN) // RHS is empty
		{
			return {};
		}

		std::vector<txt<Fˡʰˢ>> out;

		detail::search<Fˡʰˢ, Fʳʰˢ>(lhs0, lhsN,
		                           rhs0, rhsN,
		[&](const auto* head,
		    const auto* tail) -> bool
		{
			out.emplace_back(head, tail);

			return true; // exhaust..!
		});

		return out;
	}
}

template <typename Fˡʰˢ,
          typename Fʳʰˢ> constexpr auto x69::detail::search(const typename Fˡʰˢ::codeᵘᵗ* lhs0, const typename Fˡʰˢ::codeᵘᵗ* lhsN,
                                                            const typename Fʳʰˢ::codeᵘᵗ* rhs0, const typename Fʳʰˢ::codeᵘᵗ* rhsN, auto&& fn)
// info {error-free} & {interface}
noexcept (std::is_nothrow_invocable_v<decltype(fn), const typename Fʳʰˢ::codeᵘᵗ*,
                                                    const typename Fʳʰˢ::codeᵘᵗ*>) -> void requires (std::is_invocable_r_v<bool, decltype(fn), const typename Fʳʰˢ::codeᵘᵗ*,
                                                                                                                                               const typename Fʳʰˢ::codeᵘᵗ*>)
{
	if constexpr (std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		   typedef typename Fˡʰˢ::codeᵘᵗ unit;
		// typedef typename Fʳʰˢ::codeᵘᵗ unit;

		const auto lhsL {lhsN - lhs0};
		const auto rhsL {rhsN - rhs0};

		if (lhs0 == lhsN) // LHS is empty
		{
			return; // skip
		}

		if (rhs0 == rhsN) // RHS is empty
		{
			return; // skip
		}

		if (lhsL < rhsL) // RHS is longer
		{
			return; // skip
		}

		const unit* ptr {lhs0};
		const unit* lhs       ;
		const unit* rhs       ;

		for (const auto off {detail::ΔCU<Fˡʰˢ, Fʳʰˢ>(rhs0, rhsN)}; ptr < lhsN; )
		{
			for (lhs = ptr, rhs = rhs0; lhs < lhsN && rhs < rhsN; lhs += 1,
			                                                      rhs += 1)
			{
				if (*lhs != *rhs)
				{
					break; // exit
				}
			}

			if (rhs != rhsN)
			{
				ptr += Fˡʰˢ::next(ptr);
			}
			else [[likely]]
			{
				if (!fn(ptr, ptr + off))
				{
					return;
				}
				ptr += off; // skip RHS
			}
		}
	}
	if constexpr (!std::is_same_v<Fˡʰˢ, Fʳʰˢ>)
	{
		typedef typename Fˡʰˢ::codeᵘᵗ unitˡ;
		typedef typename Fʳʰˢ::codeᵘᵗ unitʳ;

		if (lhs0 == lhsN) // LHS is empty
		{
			return; // skip
		}

		if (rhs0 == rhsN) // RHS is empty
		{
			return; // skip
		}

		const unitˡ* ptr {lhs0};
		const unitˡ* lhs       ;
		const unitʳ* rhs       ;

		for (const auto off {detail::ΔCU<Fˡʰˢ, Fʳʰˢ>(rhs0, rhsN)}; ptr < lhsN; )
		{
			typename Fˡʰˢ::stride dirˡ;
			typename Fʳʰˢ::stride dirʳ;

			codeᵖᵗ lhsO;
			codeᵖᵗ rhsV;

			for (lhs = ptr, rhs = rhs0; lhs < lhsN && rhs < rhsN; lhs += dirˡ,
			                                                      rhs += dirʳ)
			{
				/*&*/ dirˡ = Fˡʰˢ::next(lhs);
				Fˡʰˢ::decode(lhs, lhsO, dirˡ);

				/*&*/ dirʳ = Fʳʰˢ::next(rhs);
				Fʳʰˢ::decode(rhs, rhsV, dirʳ);

				if (lhsO != rhsV)
				{
					break; // exit
				}
			}

			if (rhs != rhsN)
			{
				ptr += Fˡʰˢ::next(ptr);
			}
			else [[likely]]
			{
				if (!fn(ptr, ptr + off))
				{
					return;
				}
				ptr += off; // skip RHS
			}
		}
	}
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	if constexpr (!Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		// O(1); for ASCII/UTF-32, and anything thereof
		return head + off < tail ? head + off : nullptr;
	}

	const unit* dest {head};

	                                  if (head == tail) { return nullptr; } // LTR; half-open ◝(ᵔᗜᵔ)◜
	for (usize i {0}; i < off; ++i) { if (dest == tail) { return nullptr; } dest += Fᵒᵘᵗ::next(dest); }
	                                  if (dest == tail) { return nullptr; } // LTR; half-open ◝(ᵔᗜᵔ)◜

	assert(dest < tail);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	if constexpr (!Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		// O(1); for ASCII/UTF-32, and anything thereof
		return head + off < tail ? head + off : nullptr;
	}

	const unit* dest {head};

	                                  if (dest == tail) { return nullptr; } // LTR; half-open ◝(ᵔᗜᵔ)◜
	for (usize i {0}; i < off; ++i) { if (dest == tail) { return nullptr; } dest += Fᵒᵘᵗ::next(dest); }
	                                  if (dest == tail) { return nullptr; } // LTR; half-open ◝(ᵔᗜᵔ)◜

	assert(dest < tail);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, magic off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* dest {tail};

	                                     if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹
	// for (usize i {0}; i < off; ++i) { if (dest == head) { return nullptr; } dest += Fᵒᵘᵗ::back(dest); }
	//                                   if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹

	assert(head < dest);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, magic off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	/*&*/ unit* dest {tail};

	                                     if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹
	// for (usize i {0}; i < off; ++i) { if (dest == head) { return nullptr; } dest += Fᵒᵘᵗ::back(dest); }
	//                                   if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹

	assert(head < dest);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	if constexpr (!Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		// O(1); for ASCII/UTF-32, and anything thereof
		return head < head - off ? head - off : nullptr;
	}

	const unit* dest {tail};

	                                  if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹
	for (usize i {0}; i < off; ++i) { if (dest == head) { return nullptr; } dest += Fᵒᵘᵗ::back(dest); }
	                                  if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹

	assert(head < dest);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(/*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* head, /*&*/ typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp off) noexcept -> decltype(head)
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	if constexpr (!Fᵒᵘᵗ::is_variable
	              &&
	              !Fᵒᵘᵗ::is_stateful)
	{
		// O(1); for ASCII/UTF-32, and anything thereof
		return head < head - off ? head - off : nullptr;
	}

	/*&*/ unit* dest {tail};

	                                  if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹
	for (usize i {0}; i < off; ++i) { if (dest == head) { return nullptr; } dest += Fᵒᵘᵗ::back(dest); }
	                                  if (dest == head) { return nullptr; } // RTL; closed-interval ‹𝟹

	assert(head < dest);

	return dest;
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, usize end) noexcept -> txt<Fᵒᵘᵗ>
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* ptr0 {head};

	for (usize i { 0 }; i < beg && ptr0 < tail; ++i) { ptr0 += Fᵒᵘᵗ::next(ptr0); }

	const unit* ptrN {ptr0};

	for (usize i {beg}; i < end && ptrN < tail; ++i) { ptrN += Fᵒᵘᵗ::next(ptrN); }

	assert(ptr0 <= ptrN);
	assert(head <= ptr0);
	assert(ptr0 <= tail);
	assert(head <= ptrN);
	assert(ptrN <= tail);

	return {ptr0, ptrN};
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, magic end) noexcept -> txt<Fᵒᵘᵗ>
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* ptr0 {head};

	for (usize i { 0 }; i < beg && ptr0 < tail; ++i) { ptr0 += Fᵒᵘᵗ::next(ptr0); }

	const unit* ptrN {tail};

	assert(ptr0 <= ptrN);
	assert(head <= ptr0);
	assert(ptr0 <= tail);
	assert(head <= ptrN);
	assert(ptrN <= tail);

	return {ptr0, ptrN};
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, usize beg, clamp end) noexcept -> txt<Fᵒᵘᵗ>
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* ptr0 {head};

	for (usize i { 0 }; i < beg && ptr0 < tail; ++i) { ptr0 += Fᵒᵘᵗ::next(ptr0); }

	const unit* ptrN {tail};

	for (usize i { 0 }; i < end && ptr0 < ptrN; ++i) { ptrN += Fᵒᵘᵗ::back(ptrN); }

	assert(ptr0 <= ptrN);
	assert(head <= ptr0);
	assert(ptr0 <= tail);
	assert(head <= ptrN);
	assert(ptrN <= tail);

	return {ptr0, ptrN};
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp beg, magic end) noexcept -> txt<Fᵒᵘᵗ>
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* ptr0 {tail};

	for (usize i { 0 }; i < beg && head < ptr0; ++i) { ptr0 += Fᵒᵘᵗ::back(ptr0); }

	const unit* ptrN {tail};

	assert(ptr0 <= ptrN);
	assert(head <= ptr0);
	assert(ptr0 <= tail);
	assert(head <= ptrN);
	assert(ptrN <= tail);

	return {ptr0, ptrN};
}

template <typename Fᵒᵘᵗ> constexpr auto x69::detail::substr(const typename Fᵒᵘᵗ::codeᵘᵗ* head, const typename Fᵒᵘᵗ::codeᵘᵗ* tail, clamp beg, clamp end) noexcept -> txt<Fᵒᵘᵗ>
{
	   typedef typename Fᵒᵘᵗ::codeᵘᵗ unit;
	// typedef typename Fˢʳᶜ::codeᵘᵗ unit;

	const unit* ptrN {tail};

	for (usize i { 0 }; i < end && head < ptrN; ++i) { ptrN += Fᵒᵘᵗ::back(ptrN); }

	const unit* ptr0 {ptrN};

	for (usize i {end}; i < beg && head < ptr0; ++i) { ptr0 += Fᵒᵘᵗ::back(ptr0); }

	assert(ptr0 <= ptrN);
	assert(head <= ptr0);
	assert(ptr0 <= tail);
	assert(head <= ptrN);
	assert(ptrN <= tail);
	return {ptr0, ptrN};
}

#pragma endregion detail
