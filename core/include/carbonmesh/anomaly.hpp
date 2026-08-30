// CarbonMesh - transparent statistical anomaly detector.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "carbonmesh/events.hpp"
#include "carbonmesh/rolling_window.hpp"

namespace carbonmesh {

enum class AnomalySeverity { Info, Warning, Critical };

struct Anomaly {
  std::string metric;       // e.g. "traffic.bytes_per_sec"
  double baseline;          // expected value (statistical baseline)
  double observed;          // measured value
  double threshold;         // trigger threshold
  AnomalySeverity severity;
  int64_t timestampMs;
  std::string detail;       // human-readable explanation
};

const char* severityName(AnomalySeverity s);

// Statistical anomaly detector over rolling windows.
// Baseline = mean of the long window; threshold = mean + k * stddev.
// Transparent: every anomaly carries its baseline/observed/threshold values.
class AnomalyDetector {
 public:
  // longWindowMs: baseline window (default 15 min).
  // shortWindowMs: observation window (default 1 min).
  // k: number of stddevs above baseline to trigger (default 3.0).
  explicit AnomalyDetector(int64_t longWindowMs = 900'000,
                           int64_t shortWindowMs = 60'000,
                           double k = 3.0);

  // Feed one event into both windows.
  void add(const Event& event);

  // Detect anomalies now. Returns anomalies found at this instant.
  std::vector<Anomaly> detect(int64_t nowMs) const;

 private:
  struct Check {
    const char* metric;
    // Returns observed value, or nullopt to skip this check.
    std::optional<double> (AnomalyDetector::*observe)() const;
    AnomalySeverity severity;
  };

  std::optional<double> observeTraffic() const;
  std::optional<double> observeConnections() const;
  std::optional<double> observeLatency() const;
  std::optional<double> observeErrorRate() const;
  std::optional<double> observeLifetime() const;

  mutable RollingWindow long_;
  mutable RollingWindow short_;
  double k_;
};

}  // namespace carbonmesh
