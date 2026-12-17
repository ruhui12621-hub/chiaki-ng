// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include "xboxhaptics.h"
#include <array>
#include <cstdio>

using Frame = std::array<int16_t, 120>;

static Frame Input(unsigned frame, unsigned offset = 0, unsigned sides = 3)
{
	Frame input{};
	for(unsigned i = 0; i < 60; ++i)
	{
		const unsigned pos = (frame * 60 + i + 32 - offset) % 32;
		if((pos < 16 && (sides & 1)) || (pos == 16 && (sides & 2)))
			input[4 * (i / 2) + 2 + i % 2] = pos == 16 ? -500 : int16_t(pos + 1);
	}
	return input;
}

#define CHECK(expr) do { if(!(expr)) { std::fprintf(stderr, "Check failed at line %d\n", __LINE__); return 1; } } while(0)

int main()
{
	XboxHaptics filter;
	auto apply = [&](Frame input, unsigned n, bool enabled) {
		filter.Process(reinterpret_cast<uint8_t *>(input.data()), sizeof(input), 1 + n * 10, enabled);
		return input;
	};

	for(unsigned n = 0; n < 8; ++n)
		CHECK(apply(Input(n), n, false) == Input(n));
	for(unsigned n = 8; n < 11; ++n)
		CHECK(apply(Input(n), n, true) == Input(n));
	for(unsigned n = 11; n < 24; ++n)
	{
		Frame output = apply(Input(n), n, true);
		for(unsigned i = 0; i < 30; ++i)
		{
			CHECK(output[4*i] == 0 && output[4*i+1] == 0);
			if(n == 11 && i < 14)
			{
				CHECK(output[4*i+2] == Input(n)[4*i+2] && output[4*i+3] == Input(n)[4*i+3]);
				continue;
			}
			CHECK(output[4*i+2] == int16_t((n * 30 + i + 8) % 16 + 1));
			CHECK(output[4*i+3] == -500);
		}
	}

	CHECK(apply(Input(24), 24, false) == Input(24));
	for(unsigned n = 25; n < 28; ++n)
		CHECK(apply(Input(n), n, true) == Input(n));
	CHECK(apply(Input(28), 28, true) != Input(28));
	CHECK(apply(Input(29), 50, true) == Input(29));
	Frame other{};
	for(unsigned i = 0; i < 30; ++i)
		other[4*i+2] = other[4*i+3] = 123;
	for(unsigned n = 51; n < 60; ++n)
		CHECK(apply(other, n, true) == other);
	other[0] = 1;
	CHECK(apply(other, 60, true) == other);
	CHECK(apply(Frame{}, 61, true) == Frame{});
	// Cold starts, aligned silence, and reacquisition after a time gap.
	for(unsigned off = 0; off < 32; off += 2)
	{
		for(unsigned side : {1u, 2u})
		{
			filter = XboxHaptics{};
			for(unsigned n = 0; n < 10; ++n)
			{
				Frame in = Input(n, off, side);
				Frame out = apply(in, n, true);
				if(n < 3)
					CHECK(out == in);
				if(n >= 5)
					for(unsigned i = 0; i < 30; ++i)
					{
						CHECK(out[4*i+2] == (side == 1 ? int((n*30+i+24-off/2)%16+1) : 0));
						CHECK(out[4*i+3] == (side == 2 ? -500 : 0));
					}
			}
			for(unsigned n = 10; n < 18; ++n)
				apply(Input(n, off), n, true);
			for(unsigned n = 18; n < 150; ++n)
			{
				Frame out = apply(Frame{}, n, true);
				if(n > 18)
					CHECK(out == Frame{});
			}
			Frame resumed = apply(Input(150, off, side), 150, true);
			CHECK(resumed[118] == (side == 1 ? int((150*30+29+24-off/2)%16+1) : 0));
			CHECK(resumed[119] == (side == 2 ? -500 : 0));
			CHECK(apply(Input(151, off, side), 170, true) == Input(151, off, side));
			for(unsigned n = 152; n < 158; ++n)
				apply(Input(n, off, side), n+19, true);
			CHECK(apply(Input(158, off, side), 177, true) != Input(158, off, side));
			CHECK(apply(other, 178, true) == other);
		}
	}
	return 0;
}
