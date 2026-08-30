// CarbonMesh - protocol-scoped metric aggregates.
#pragma once

#include <map>
#include <memory>
#include <string>

#include "carbonmesh/events.hpp"
#include "carbonmesh/rolling_window.hpp"

namespace carbonmesh {

// Metric engine: holds rolling windows per protocol (and a global window),
// updated by every normalized event. Windows: 60s / 300s / 900s.
class MetricsEngine {
 public:
  static constexpr int64_t kWindows[] = {60'000, 300'000, 900'000};
  static constexpr size_t kWindowCount = 3;

  MetricsEngine();

  void add(const Event& event);
  void refresh(int64_t nowMs);

  // Global stats for window index (0 = 1min, 1 = 5min, 2 = 15min).
  const LatencyStats& latency(size_t windowIdx) const;
  const TrafficStats& traffic(size_t windowIdx) const;
  const LifetimeStats& lifetime(size_t windowIdx) const;

  // Per-protocol breakdown for window index.
  const std::map<std::string, TrafficStats>& protocolTraffic(size_t windowIdx) const;

  // Active connection tracking (New/Closed lifecycle).
  uint64_t activeConnections() const { return activeConnections_; }
  uint64_t totalNew() const { return totalNew_; }
  uint64_t totalClosed() const { return totalClosed_; }

  // Time-series snapshot (one point per bucket) for charts.
  struct TimePoint {
    int64_t timestampMs;
    uint64_t bytesPerSec;
    uint64_t connectionsPerSec;
    double errorRate;
    double avgLatencyMs;
  };
  std::vector<TimePoint> timeSeries(size_t windowIdx, size_t buckets) const;

 private:
  struct WindowSet {
    RollingWindow windows[kWindowCount];
    std::map<std::string, RollingWindow> byProtocol[kWindowCount];
    explicit WindowSet(int64_t w0, int64_t w1, int64_t w2)
        : windows{RollingWindow(w0), RollingWindow(w1), RollingWindow(w2)} {}
  };

  WindowSet global_;
  mutable uint64_t refreshCounter_ = 0;
  int64_t lastEventMs_ = 0;
  uint64_t activeConnections_ = 0;
  uint64_t totalNew_ = 0;
  uint64_t totalClosed_ = 0;
};

}  // namespace carbonmesh

