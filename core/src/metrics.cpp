#include "carbonmesh/metrics.hpp"
namespace carbonmesh {
MetricsEngine::MetricsEngine():global_(kWindows[0],kWindows[1],kWindows[2]){}
void MetricsEngine::add(const Event&e){lastEventMs_=e.timestampMs;for(size_t i=0;i<3;i++){global_.windows[i].add(e);global_.byProtocol[i][protocolName(e.protocol)].add(e);}if(e.kind==EventKind::New){activeConnections_++;totalNew_++;}if(e.kind==EventKind::Closed){if(activeConnections_)activeConnections_--;totalClosed_++;}}
void MetricsEngine::refresh(int64_t n){refreshCounter_++;for(size_t i=0;i<3;i++){global_.windows[i].refresh(n);for(auto&p:global_.byProtocol[i])p.second.refresh(n);}}
const LatencyStats& MetricsEngine::latency(size_t i)const{return global_.windows[i].latency();}
const TrafficStats& MetricsEngine::traffic(size_t i)const{return global_.windows[i].traffic();}
const LifetimeStats& MetricsEngine::lifetime(size_t i)const{return global_.windows[i].lifetime();}
const std::map<std::string,TrafficStats>& MetricsEngine::protocolTraffic(size_t i)const{static thread_local std::map<std::string,TrafficStats> c[3];c[i].clear();for(const auto&p:global_.byProtocol[i])c[i][p.first]=p.second.traffic();return c[i];}
std::vector<MetricsEngine::TimePoint> MetricsEngine::timeSeries(size_t,size_t b)const{return std::vector<TimePoint>(b);}
}
