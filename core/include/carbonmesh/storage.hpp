// CarbonMesh - local history storage (SQLite).
// Stores only event metadata: no payloads, no credentials, no content.
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "carbonmesh/events.hpp"

namespace carbonmesh {

class Storage {
 public:
  // Open (creating if needed) the database at path.
  // Returns nullptr-compatible error string on failure.
  static std::unique_ptr<Storage> open(const std::string& path,
                                       std::string& error);

  ~Storage();

  void append(const Event& event);
  // Recent events, newest last, capped at limit.
  std::vector<Event> recent(size_t limit) const;

  // Persist aggregated anomalies for the dashboard history.
  void appendAnomaly(const std::string& metric, double baseline,
                     double observed, double threshold, const char* severity,
                     int64_t timestampMs);

 private:
  Storage() = default;
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace carbonmesh
