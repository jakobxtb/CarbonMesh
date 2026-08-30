// CarbonMesh - configuration with strict validation and allowlisting.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "carbonmesh/events.hpp"

namespace carbonmesh {

enum class SourceMode { Demo, InterfaceCapture };

struct Config {
  SourceMode mode = SourceMode::Demo;

  // Interface allowlist: capture is refused unless every interface is
  // explicitly listed here. Empty allowlist => only demo mode permitted.
  std::vector<std::string> allowedInterfaces;

  // API server
  std::string bindAddress = "127.0.0.1";  // localhost by default
  uint16_t port = 8080;
  bool serveOnStart = true;

  // Storage
  std::string databasePath;  // empty => in-memory only

  // Metrics
  int64_t window1MinMs = 60'000;
  int64_t window5MinMs = 300'000;
  int64_t window15MinMs = 900'000;

  // Anomaly detector
  double anomalyK = 3.0;

  // Demo generator
  uint64_t demoSeed = 42;
  double demoAnomalyRate = 0.02;  // fraction of injected anomaly events

  // Sampling: process 1 of every N events (1 = all).
  uint32_t samplingRate = 1;

  // Validate configuration. Returns error message, or nullopt if valid.
  std::optional<std::string> validate() const;
};

// Parse command-line arguments into a Config.
// Returns error message on unknown flags or malformed values.
std::optional<std::string> parseArgs(const std::vector<std::string>& args,
                                     Config& config,
                                     std::string& command);

}  // namespace carbonmesh
