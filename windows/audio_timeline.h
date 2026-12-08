// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <cstdint>
#include <algorithm>

namespace achmage {
inline constexpr std::int64_t audioRate = 48000, audioTicks = 10000000;
inline constexpr std::int64_t audioTime(std::int64_t frames) {
 return frames * audioTicks / audioRate;
}
inline constexpr std::int64_t audioFrame(std::int64_t ticks) {
 // Nearest sample, including packet positions before the recording anchor.
 return (ticks * audioRate + (ticks >= 0 ? audioTicks / 2 : -audioTicks / 2)) / audioTicks;
}
struct AudioSlice { std::int64_t gap, skip, count; };
inline constexpr AudioSlice audioSlice(std::int64_t written, std::int64_t start,
                                       std::int64_t frames, std::int64_t limit) {
 auto first = std::max(written, start);
 auto end = std::min(start + frames, limit);
 if(end <= first) return {0, 0, 0};
 return {first - written, first - start, end - first};
}
}
