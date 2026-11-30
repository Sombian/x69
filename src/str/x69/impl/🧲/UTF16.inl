#pragma once

//───────────────────"
#include "x69/str.hpp"
//───────────────────"

constexpr auto x69::UTF_16::size([[maybe_unused]] const codeᵖᵗ& code) noexcept -> stride
{
	stride out = (+1) + (code > 0xFFFF); // T = 1

	assert(+1 <= out && out <= +2); return out;
}

constexpr auto x69::UTF_16::next([[maybe_unused]] const codeᵘᵗ* data) noexcept -> stride
{
	stride out = (+1) + ((data[+0] >> 10) == 0x36);
	// input must be valid UTF-16 otherwise... {UB}

	assert(+1 <= out && out <= +2); return out;
}

constexpr auto x69::UTF_16::back([[maybe_unused]] const codeᵘᵗ* data) noexcept -> stride
{
	stride out = (-1) - ((data[-1] >> 10) == 0x37);
	// input must be valid UTF-16 otherwise... {UB}

	assert(-2 <= out && out <= -1); return out;
}

constexpr auto x69::UTF_16::encode(const codeᵖᵗ& in, codeᵘᵗ* out, stride dir) noexcept -> void
{
	switch (dir)
	{
		case +1:
		{
			out[+0] = static_cast<codeᵘᵗ>(in);
			break;
		}
		case -1:
		{
			out[-1] = static_cast<codeᵘᵗ>(in);
			break;
		}
		case +2:
		{
			const auto code {in - 0x10000};

			out[+0] = 0xD800 | (code / 0x400);
			out[+1] = 0xDC00 | (code & 0x3FF);
			break;
		}
		case -2:
		{
			const auto code {in - 0x10000};

			out[-2] = 0xD800 | (code / 0x400);
			out[-1] = 0xDC00 | (code & 0x3FF);
			break;
		}
		// malform'D; cannot recover from ts... T^T
		[[unlikely]] default: { assert(!"corrupt");
		                        std::unreachable(); }
	}
}

constexpr auto x69::UTF_16::decode(const codeᵘᵗ* in, codeᵖᵗ& out, stride dir) noexcept -> void
{
	switch (dir)
	{
		case +1:
		{
			out = static_cast<codeᵖᵗ>(in[+0]);
			break;
		}
		case -1:
		{
			out = static_cast<codeᵖᵗ>(in[-1]);
			break;
		}
		case +2:
		{
			out = 0x10000 // supplymentary
			      +
			      ((in[+0] - 0xD800) << 10)
			      +
			      ((in[+1] - 0xDC00) << 00);
			break;
		}
		case -2:
		{
			out = 0x10000 // supplymentary
			      +
			      ((in[-2] - 0xD800) << 10)
			      +
			      ((in[-1] - 0xDC00) << 00);
			break;
		}
		// malform'D; cannot recover from ts... T^T
		[[unlikely]] default: { assert(!"corrupt");
		                        std::unreachable(); }
	}
}
