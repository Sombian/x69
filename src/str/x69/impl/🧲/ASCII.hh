#pragma once

//──────────────────"
#include "x69/str.hh"
//──────────────────"

constexpr auto x69::ASCII::size([[maybe_unused]] const code& code) noexcept -> stride
{
	return +1;
}

constexpr auto x69::ASCII::next([[maybe_unused]] const unit* data) noexcept -> stride
{
	return +1;
}

constexpr auto x69::ASCII::back([[maybe_unused]] const unit* data) noexcept -> stride
{
	return -1;
}

constexpr auto x69::ASCII::encode(const code& in, unit* out, stride dir) noexcept -> void
{
	switch (dir)
	{
		case +1:
		{
			out[+0] = static_cast<unit>(in);
			break;
		}
		case -1:
		{
			out[-1] = static_cast<unit>(in);
			break;
		}
		// malform'D; cannot recover from ts... T^T
		[[unlikely]] default: { assert(!"corrupt");
		                        std::unreachable(); }
	}
}

constexpr auto x69::ASCII::decode(const unit* in, code& out, stride dir) noexcept -> void
{
	switch (dir)
	{
		case +1:
		{
			out = static_cast<code>(in[+0]);
			break;
		}
		case -1:
		{
			out = static_cast<code>(in[-1]);
			break;
		}
		// malform'D; cannot recover from ts... T^T
		[[unlikely]] default: { assert(!"corrupt");
		                        std::unreachable(); }
	}
}
