// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_XBOXHAPTICS_H
#define CHIAKI_XBOXHAPTICS_H

#include <cstddef>
#include <cstdint>
#include <cstring>

// Optional Remote Play haptics correction for physical and virtual DualSense
// devices. Only the rear pair of the four-channel S16 buffer is touched.
class XboxHaptics
{
	uint32_t masks[4] = {};
	int16_t history[32] = {};
	int16_t block[17] = {};
	uint64_t last_ms = 0;
	unsigned cursor = 0;
	unsigned next_mask = 0;
	int phase = -1;
	bool ready = false;

	static uint32_t Pattern(unsigned shift)
	{
		const uint32_t mask = 0x1ffffu;
		return shift ? (mask << shift) | (mask >> (32 - shift)) : mask;
	}

	void Detect(uint32_t active)
	{
		masks[next_mask] = active;
		next_mask = (next_mask + 1) % 4;
		const uint32_t combined = masks[0] | masks[1] | masks[2] | masks[3];
		// Silence still advances the cursor. Keep the validated alignment,
		// but never carry a partial output block across a silent interval.
		if(!combined)
		{
			ready = false;
			return;
		}

		const bool complete = masks[0] && masks[1] && masks[2] && masks[3];
		int candidate = -1;
		if(complete)
		{
			for(int offset = 0; offset < 32; offset += 2)
			{
				const uint32_t full = Pattern(offset);
				const uint32_t right = uint32_t{1} << ((offset + 16) % 32);
				const uint32_t left = full ^ right;
				// A single side can repeat indefinitely. Require the same
				// isolated slot or the entire left span in all four packets.
				if(combined == full ||
					((combined == right || combined == left) &&
					masks[0] == combined && masks[1] == combined &&
					masks[2] == combined && masks[3] == combined))
				{
					candidate = offset;
					break;
				}
			}
		}
		if(candidate < 0 && phase >= 0 && !(combined & ~Pattern(phase)))
			return;
		if(phase != candidate)
		{
			phase = candidate;
			ready = false;
		}
	}

public:
	void Process(uint8_t *data, size_t bytes, uint64_t now_ms, bool enabled)
	{
		if(!enabled || bytes != 30 * 8)
		{
			if(last_ms)
				*this = XboxHaptics{};
			return;
		}
		if(!last_ms || now_ms - last_ms > 100)
			*this = XboxHaptics{};
		last_ms = now_ms;

		int16_t samples[60];
		uint32_t active = 0;
		for(unsigned i = 0; i < 30; ++i)
		{
			const uint8_t *frame = data + i * 8;
			if(frame[0] || frame[1] || frame[2] || frame[3])
			{
				*this = XboxHaptics{};
				return;
			}
			std::memcpy(samples + i * 2, frame + 4, 4);
		}
		for(unsigned i = 0; i < 60; ++i)
			if(samples[i])
				active |= uint32_t{1} << ((cursor + i) % 32);
		Detect(active);

		for(unsigned i = 0; i < 60; i += 2)
		{
			const unsigned pos = cursor;
			history[pos] = samples[i];
			history[pos + 1] = samples[i + 1];
			cursor = (cursor + 2) % 32;
			if(phase < 0)
				continue;

			// Start output when the final active value arrives. Hold it on
			// the right while playing the first sixteen values on the left.
			const unsigned index = ((pos + 48 - phase) % 32) / 2;
			if(index == 0)
			{
				for(unsigned j = 0; j < 17; ++j)
					block[j] = history[(phase + j) % 32];
				ready = true;
			}
			if(ready)
			{
				std::memcpy(data + i * 4 + 4, &block[index], 2);
				std::memcpy(data + i * 4 + 6, &block[16], 2);
			}
		}
	}
};

#endif
