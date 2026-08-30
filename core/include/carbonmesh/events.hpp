// CarbonMesh - event types shared across the pipeline.
// Metadata only: no packet payloads are ever stored.
#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace carbonmesh {

enum class Protocol { TCP, UDP, HTTP, HTTPS, DNS, Other };

enum class EventKind { New, Closed, Traffic, Error };

// One normalized connection/traffic event. This is the unit that flows
// through the whole pipeline: Collector -> Metrics -> Analyzer -> Storage.
struct Event {
  EventKind kind = EventKind::Traffic;
  Protocol protocol = Protocol::Other;

  std::string interface;     // e.g. "lo0", "en0" (collector-assigned)
  std::string service;       // e.g. "https-443", "dns-53"
  std::string destination;   // host:port or category label (safe metadata)

  uint64_t bytesIn = 0;
  uint64_t bytesOut = 0;

  // Latency observation in milliseconds (connection RTT or request latency).
  std::optional<double> latencyMs;

  // Wall-clock timestamp, milliseconds since epoch.
  int64_t timestampMs = 0;

  // Connection lifetime in milliseconds (Closed events only).
  std::optional<double> lifetimeMs;

  // True when the event represents a transport/application error.
  bool isError = false;
};

const char* protocolName(Protocol p);
Protocol protocolFromName(const std::string& name);
const char* eventKindName(EventKind k);

}  // namespace carbonmesh
