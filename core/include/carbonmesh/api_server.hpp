// CarbonMesh - HTTP API server exposing metrics as typed JSON + SSE.
//
// Security model: binds to 127.0.0.1 by default, validates every request
// path, bounds request sizes, never executes input.
#pragma once

#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "carbonmesh/anomaly.hpp"
#include "carbonmesh/metrics.hpp"

namespace carbonmesh {

struct HttpRequest {
  std::string method;
  std::string path;      // validated, no query string
  std::string body;
};

struct HttpResponse {
  int status = 200;
  std::string content_type = "application/json";
  std::string body;
};

using Handler = std::function<HttpResponse(const HttpRequest&)>;

class ApiServer {
 public:
  ApiServer(const std::string& bindAddress, uint16_t port);
  ~ApiServer();

  void route(const std::string& method, const std::string& path, Handler h);
  // SSE: handler returns a snapshot producer called once per interval (ms).
  void routeStream(const std::string& path,
                   std::function<std::string()> snapshot,
                   int intervalMs);

  std::optional<std::string> start();
  void stop();
  bool running() const;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

// Endpoint builders shared between the server and the CLI.
HttpResponse makeHealthResponse();
HttpResponse makeStatusResponse(const MetricsEngine& engine,
                                const std::string& mode,
                                const std::vector<Anomaly>& anomalies);
HttpResponse makeConnectionsResponse(const MetricsEngine& engine);
HttpResponse makeMetricsResponse(const MetricsEngine& engine);
HttpResponse makeLatencyResponse(const MetricsEngine& engine);
HttpResponse makeProtocolsResponse(const MetricsEngine& engine);
HttpResponse makeAnomaliesResponse(const std::vector<Anomaly>& anomalies);

}  // namespace carbonmesh
