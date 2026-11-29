#pragma once

#include <Packet.h>

// ---------------------------------------------------------------------------
// Fork-private: helpers for the forward filter (Stage 1, `fwd.hashfilter`).
//
// Header-only and free of node state so the decision can be unit-tested natively,
// same shape as RoutingPolicy.h / ChannelFilter.h.
// ---------------------------------------------------------------------------

namespace mesh {

// Path-hash size (bytes per hop) that a packet actually routes on.
//
// For every type but TRACE this is Packet::getPathHashSize(), i.e. the upper two bits of
// path_len. TRACE is the exception (Mesh::sendDirect / Mesh::onRecvPacket): its route lives at
// the end of the PAYLOAD, its hash size is `1 << (payload[8] & 0x03)`, and path[] holds one SNR
// byte per hop with path_len a plain count -- so getPathHashSize() reports 1 for EVERY trace.
// Reading it there made `fwd.hashfilter all` drop 2-, 4- and 8-byte traces too (issue #10).
inline uint8_t fwdEffectivePathHashSize(const Packet* pkt) {
  if (pkt->getPayloadType() == PAYLOAD_TYPE_TRACE) {
    if (pkt->payload_len < 9) return 1;   // no flags byte: unattributable, treat as 1-byte
    return (uint8_t)(1 << (pkt->payload[8] & 0x03));
  }
  return pkt->getPathHashSize();
}

}
