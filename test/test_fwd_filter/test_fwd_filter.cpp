// fwd.hashfilter must judge a TRACE by the hash size in its payload flags, not by path_len
// (issue #10). Both polarities are asserted: a 1-byte trace must still read as 1-byte, so the
// filter keeps dropping it, while 2/4/8-byte traces must not.
#include <gtest/gtest.h>
#include <cstring>
#include "helpers/FwdFilter.h"

using namespace mesh;

// A TRACE as it sits on the air after `hops` relays: path_len = SNR count (no size bits),
// payload = tag(4) auth(4) flags(1) + route hashes.
static Packet makeTrace(uint8_t path_sz_bits, uint8_t hops) {
  Packet p;
  p.header = ROUTE_TYPE_DIRECT | (PAYLOAD_TYPE_TRACE << PH_TYPE_SHIFT);
  memset(p.payload, 0, sizeof(p.payload));
  p.payload[8] = path_sz_bits;
  p.payload_len = 9 + 3 * (1 << path_sz_bits);   // three-hop route
  p.path_len = hops;
  return p;
}

TEST(FwdEffectiveHashSize, TraceUsesPayloadFlagsNotPathLen) {
  const uint8_t expect[4] = {1, 2, 4, 8};
  for (uint8_t bits = 0; bits < 4; bits++) {
    for (uint8_t hops = 0; hops < 3; hops++) {
      auto t = makeTrace(bits, hops);
      ASSERT_EQ(t.getPathHashSize(), 1) << "precondition: path_len carries no size bits";
      EXPECT_EQ(fwdEffectivePathHashSize(&t), expect[bits]) << "bits=" << (int)bits << " hops=" << (int)hops;
    }
  }
}

TEST(FwdEffectiveHashSize, OneByteTraceStillReadsAsOneByte) {
  auto t = makeTrace(0, 1);
  EXPECT_EQ(fwdEffectivePathHashSize(&t), 1);
}

TEST(FwdEffectiveHashSize, TraceWithoutFlagsByteIsTreatedAsOneByte) {
  auto t = makeTrace(1, 0);
  t.payload_len = 8;
  EXPECT_EQ(fwdEffectivePathHashSize(&t), 1);
}

TEST(FwdEffectiveHashSize, NonTraceUsesPathLenSizeBits) {
  for (uint8_t sz = 1; sz <= 3; sz++) {
    Packet p;
    p.header = ROUTE_TYPE_DIRECT | (PAYLOAD_TYPE_TXT_MSG << PH_TYPE_SHIFT);
    p.setPathHashSizeAndCount(sz, 2);
    p.payload_len = 10;
    p.payload[8] = 0x03;   // a stray "flags"-looking byte must be ignored for non-TRACE
    EXPECT_EQ(fwdEffectivePathHashSize(&p), sz);
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
