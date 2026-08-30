// CarbonMesh - SQLite-backed local history storage.
// Stores only event metadata: no payloads, no credentials, no content.
#include "carbonmesh/storage.hpp"

#ifdef CM_HAVE_SQLITE
#include <sqlite3.h>
#include <algorithm>
#endif

namespace carbonmesh {

struct Storage::Impl {
#ifdef CM_HAVE_SQLITE
  sqlite3* db = nullptr;
#endif
  bool ok = false;
};

std::unique_ptr<Storage> Storage::open(const std::string& path, std::string& error) {
#ifdef CM_HAVE_SQLITE
  auto storage = std::unique_ptr<Storage>(new Storage());
  storage->impl_ = std::make_unique<Impl>();
  if (sqlite3_open(path.c_str(), &storage->impl_->db) != SQLITE_OK) {
    error = "cannot open database: " + path;
    return nullptr;
  }
  const char* schema =
      "PRAGMA journal_mode=WAL;"
      "CREATE TABLE IF NOT EXISTS events ("
      "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "  ts_ms INTEGER NOT NULL,"
      "  kind TEXT NOT NULL,"
      "  protocol TEXT NOT NULL,"
      "  interface TEXT,"
      "  service TEXT,"
      "  destination TEXT,"
      "  bytes_in INTEGER DEFAULT 0,"
      "  bytes_out INTEGER DEFAULT 0,"
      "  latency_ms REAL,"
      "  lifetime_ms REAL,"
      "  is_error INTEGER DEFAULT 0"
      ");"
      "CREATE INDEX IF NOT EXISTS idx_events_ts ON events(ts_ms);"
      "CREATE TABLE IF NOT EXISTS anomalies ("
      "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
      "  ts_ms INTEGER NOT NULL,"
      "  metric TEXT NOT NULL,"
      "  baseline REAL,"
      "  observed REAL,"
      "  threshold REAL,"
      "  severity TEXT"
      ");"
      "CREATE INDEX IF NOT EXISTS idx_anomalies_ts ON anomalies(ts_ms);";
  char* err = nullptr;
  if (sqlite3_exec(storage->impl_->db, schema, nullptr, nullptr, &err) != SQLITE_OK) {
    error = err ? err : "schema creation failed";
    if (err) sqlite3_free(err);
    return nullptr;
  }
  storage->impl_->ok = true;
  return storage;
#else
  (void)path;
  error = "SQLite support not compiled in (CM_HAVE_SQLITE undefined)";
  return nullptr;
#endif
}

Storage::~Storage() {
#ifdef CM_HAVE_SQLITE
  if (impl_ && impl_->db) sqlite3_close(impl_->db);
#endif
}

void Storage::append(const Event& event) {
#ifdef CM_HAVE_SQLITE
  if (!impl_ || !impl_->ok) return;
  const char* sql =
      "INSERT INTO events (ts_ms, kind, protocol, interface, service, destination,"
      " bytes_in, bytes_out, latency_ms, lifetime_ms, is_error)"
      " VALUES (?1,?2,?3,?4,?5,?6,?7,?8,?9,?10,?11);";
  sqlite3_stmt* stmt = nullptr;
  if (sqlite3_prepare_v2(impl_->db, sql, -1, &stmt, nullptr) != SQLITE_OK) return;
  sqlite3_bind_int64(stmt, 1, event.timestampMs);
  sqlite3_bind_text(stmt, 2, eventKindName(event.kind), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 3, protocolName(event.protocol), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 4, event.interface.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_text(stmt, 5, event.service.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_text(stmt, 6, event.destination.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_int64(stmt, 7, static_cast<sqlite3_int64>(event.bytesIn));
  sqlite3_bind_int64(stmt, 8, static_cast<sqlite3_int64>(event.bytesOut));
  if (event.latencyMs) sqlite3_bind_double(stmt, 9, *event.latencyMs);
  else sqlite3_bind_null(stmt, 9);
  if (event.lifetimeMs) sqlite3_bind_double(stmt, 10, *event.lifetimeMs);
  else sqlite3_bind_null(stmt, 10);
  sqlite3_bind_int(stmt, 11, event.isError ? 1 : 0);
  sqlite3_step(stmt);
  sqlite3_finalize(stmt);
#else
  (void)event;
#endif
}

std::vector<Event> Storage::recent(size_t limit) const {
  std::vector<Event> out;
#ifdef CM_HAVE_SQLITE
  if (!impl_ || !impl_->ok) return out;
  const char* sql =
      "SELECT ts_ms, kind, protocol, interface, service, destination,"
      " bytes_in, bytes_out, latency_ms, lifetime_ms, is_error"
      " FROM events ORDER BY ts_ms DESC LIMIT ?1;";
  sqlite3_stmt* stmt = nullptr;
  if (sqlite3_prepare_v2(impl_->db, sql, -1, &stmt, nullptr) != SQLITE_OK) return out;
  sqlite3_bind_int64(stmt, 1, static_cast<sqlite3_int64>(limit));
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    Event e;
    e.timestampMs = sqlite3_column_int64(stmt, 0);
    const char* kind = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    const char* proto = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
    if (kind) {
      if (std::string(kind) == "new") e.kind = EventKind::New;
      else if (std::string(kind) == "closed") e.kind = EventKind::Closed;
      else if (std::string(kind) == "error") e.kind = EventKind::Error;
      else e.kind = EventKind::Traffic;
    }
    if (proto) e.protocol = protocolFromName(proto);
    if (sqlite3_column_type(stmt, 3) != SQLITE_NULL)
      e.interface = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
    if (sqlite3_column_type(stmt, 4) != SQLITE_NULL)
      e.service = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
    if (sqlite3_column_type(stmt, 5) != SQLITE_NULL)
      e.destination = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
    e.bytesIn = static_cast<uint64_t>(sqlite3_column_int64(stmt, 6));
    e.bytesOut = static_cast<uint64_t>(sqlite3_column_int64(stmt, 7));
    if (sqlite3_column_type(stmt, 8) != SQLITE_NULL)
      e.latencyMs = sqlite3_column_double(stmt, 8);
    if (sqlite3_column_type(stmt, 9) != SQLITE_NULL)
      e.lifetimeMs = sqlite3_column_double(stmt, 9);
    e.isError = sqlite3_column_int(stmt, 10) != 0;
    out.push_back(std::move(e));
  }
  sqlite3_finalize(stmt);
  std::reverse(out.begin(), out.end());  // newest last
#else
  (void)limit;
#endif
  return out;
}

void Storage::appendAnomaly(const std::string& metric, double baseline,
                            double observed, double threshold,
                            const char* severity, int64_t timestampMs) {
#ifdef CM_HAVE_SQLITE
  if (!impl_ || !impl_->ok) return;
  const char* sql =
      "INSERT INTO anomalies (ts_ms, metric, baseline, observed, threshold, severity)"
      " VALUES (?1,?2,?3,?4,?5,?6);";
  sqlite3_stmt* stmt = nullptr;
  if (sqlite3_prepare_v2(impl_->db, sql, -1, &stmt, nullptr) != SQLITE_OK) return;
  sqlite3_bind_int64(stmt, 1, timestampMs);
  sqlite3_bind_text(stmt, 2, metric.c_str(), -1, SQLITE_TRANSIENT);
  sqlite3_bind_double(stmt, 3, baseline);
  sqlite3_bind_double(stmt, 4, observed);
  sqlite3_bind_double(stmt, 5, threshold);
  sqlite3_bind_text(stmt, 6, severity, -1, SQLITE_STATIC);
  sqlite3_step(stmt);
  sqlite3_finalize(stmt);
#else
  (void)metric; (void)baseline; (void)observed; (void)threshold;
  (void)severity; (void)timestampMs;
#endif
}

}  // namespace carbonmesh
