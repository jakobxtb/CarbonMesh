// CarbonMesh - event collector interface and demo generator.
//
// Safety model: the collector never reads packet payloads. Interface capture
// (SourceMode::InterfaceCapture) reads only OS-level connection tables and
// requires every interface to be explicitly allowlisted in the Config.
// Demo mode generates synthetic events entirely in-process.
#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

#include "carbonmesh/config.hpp"
#include "carbonmesh/events.hpp"

namespace carbonmesh {

// Consumer callback invoked for every collected event.
using EventSink = std::function<void(const Event&)>;

class Collector {
 public:
  virtual ~Collector() = default;

  // Start collecting; returns false (with error) on refusal.
  virtual std::optional<std::string> start(EventSink sink) = 0;
  virtual void stop() = 0;
  virtual bool running() const = 0;
};

// Synthetic local demo traffic generator. No privileges required; produces
// realistic metadata (new/closed/traffic/error events with latencies) for
// a fixed set of localhost services. Anomalies are injected at a low rate
// so the dashboard shows the full observability feature set.
class DemoCollector : public Collector {
 public:
  explicit DemoCollector(const Config& config);

  std::optional<std::string> start(EventSink sink) override;
  void stop() override;
  bool running() const override;

  // Generate exactly n events synchronously (used by `carbonmesh demo`).
  void generate(size_t n, EventSink sink);

 private:
  void runLoop();
  Event nextEvent(std::mt19937_64& rng);

  Config config_;
  std::atomic<bool> running_{false};
  std::thread worker_;
  EventSink sink_;
};

}  // namespace carbonmesh
