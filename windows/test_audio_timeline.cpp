// SPDX-License-Identifier: GPL-3.0-only
#include "audio_timeline.h"
#include <cassert>
#include <limits>
int main() {
 using namespace achmage;
 auto forever=std::numeric_limits<std::int64_t>::max();
 auto preroll=audioSlice(0,-240,480,forever);
 assert(preroll.gap==0&&preroll.skip==240&&preroll.count==240);
 auto drop=audioSlice(1000,100,100,forever);
 assert(drop.count==0);
 auto gap=audioSlice(1000,1400,128,forever);
 assert(gap.gap==400&&gap.skip==0&&gap.count==128);
 auto overlap=audioSlice(1500,1400,256,forever);
 assert(overlap.gap==0&&overlap.skip==100&&overlap.count==156);
 auto final=audioSlice(3000,3200,480,3300);
 assert(final.gap==200&&final.skip==0&&final.count==100);
 auto trimmed=audioSlice(3000,3300,480,3300);
 assert(trimmed.count==0);
 for(std::int64_t t:{-48000ll,-1ll,0ll,1ll,1024ll,48000ll,691200000ll})
  assert(audioFrame(audioTime(t))==t);
}
