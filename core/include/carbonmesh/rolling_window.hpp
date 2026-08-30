// CarbonMesh - rolling-window latency & traffic aggregation.
#pragma once

#include <algorithm>
#include <cstdint>
#include <deque>
#include <vector>

#include "carbonmesh/events.hpp"

namespace carbonmesh {

// Latency percentiles for one rolling window.
struct LatencyStats {
  double avgMs = 0.0;
  double p50Ms = 0.0;
  double p95Ms = 0.0;
  double p99Ms = 0.0;
  double maxMs = 0.0;
  size_t samples = 0;
};

// Traffic/throughput counters for one rolling window.
struct TrafficStats {
  uint64_t bytesIn = 0;
  uint64_t bytesOut = 0;
  uint64_t bytesPerSec = 0;
  uint64_t connectionsNew = 0;
  uint64_t connectionsClosed = 0;
  uint64_t connectionsPerSec = 0;
  uint64_t errors = 0;
  double errorRate = 0.0;  // errors / total events in window
  size_t events = 0;
};

// Connection-lifetime stats for one rolling window.
struct LifetimeStats {
  double avgMs = 0.0;
  double maxMs = 0.0;
  size_t samples = 0;
};

// A fixed-duration sliding window of events (e.g. 60s, 300s, 900s).
// Events are appended with timestamps; expired events are evicted lazily.
class RollingWindow {
 public:
  explicit RollingWindow(int64_t windowMs = 60'000);

  void add(const Event& event);
  // Evict events older than nowMs - windowMs, then recompute stats.
  void refresh(int64_t nowMs);

  const LatencyStats& latency() const { return latency_; }
  const TrafficStats& traffic() const { return traffic_; }
  const LifetimeStats& lifetime() const { return lifetime_; }
  int64_t windowMs() const { return windowMs_; }
  size_t size() const { return events_.size(); }

 private:
  void recompute();

  int64_t windowMs_;
  std::deque<Event> events_;
  LatencyStats latency_;
  TrafficStats traffic_;
  LifetimeStats lifetime_;
};

}  // namespace carbonmesh
