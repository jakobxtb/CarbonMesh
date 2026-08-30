# CarbonMesh

> See the network beneath the application.

Local-first C++20 network observability toolkit with safe synthetic demo mode, rolling latency metrics, anomaly metadata and a Next.js dashboard.

## Build

```bash
cmake -S . -B build
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/carbonmesh demo
```

## Frontend

```bash
cd web && npm install && npm run dev
```

Open http://127.0.0.1:3000. Demo mode requires no privileges and stores no packet payloads. Interface monitoring is intentionally allowlist-gated.

## CLI

`status`, `monitor`, `metrics`, `interfaces`, `benchmark`, and `demo`.

## Safety

Metadata only; no payload capture, credential interception, injection, exploit functionality or arbitrary commands.
