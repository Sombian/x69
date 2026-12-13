#pragma once

//──────────────────"
#include "x69/str.hh"
//──────────────────"

constexpr auto x69::UTF_32::size([[maybe_unused]] const code& code) noexcept -> stride
{
	return +1;
}

constexpr auto x69::UTF_32::next([[maybe_unused]] const unit* data) noexcept -> stride
{
	return +1;
}

constexpr auto x69::UTF_32::back([[maybe_unused]] const unit* data) noexcept -> stride
{
	return -1;
}

constexpr auto x69::UTF_32::encode(const code& in, unit* out, stride dir) noexcept -> void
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

constexpr auto x69::UTF_32::decode(const unit* in, code& out, stride dir) noexcept -> void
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
