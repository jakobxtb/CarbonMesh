#include "carbonmesh/rolling_window.hpp"
#include <cmath>
namespace carbonmesh {
RollingWindow::RollingWindow(int64_t w):windowMs_(w){}
void RollingWindow::add(const Event&e){events_.push_back(e);}
void RollingWindow::refresh(int64_t now){while(!events_.empty()&&events_.front().timestampMs<now-windowMs_)events_.pop_front();recompute();}
void RollingWindow::recompute(){latency_={};traffic_={};lifetime_={};traffic_.events=events_.size();std::vector<double>v;double ls=0,lifeSum=0;for(const auto&e:events_){traffic_.bytesIn+=e.bytesIn;traffic_.bytesOut+=e.bytesOut;if(e.kind==EventKind::New)traffic_.connectionsNew++;if(e.kind==EventKind::Closed)traffic_.connectionsClosed++;if(e.isError)traffic_.errors++;if(e.latencyMs){v.push_back(*e.latencyMs);ls+=*e.latencyMs;}if(e.lifetimeMs){lifetime_.samples++;lifeSum+=*e.lifetimeMs;lifetime_.maxMs=std::max(lifetime_.maxMs,*e.lifetimeMs);}}if(!events_.empty()){traffic_.bytesPerSec=traffic_.bytesIn+traffic_.bytesOut;traffic_.connectionsPerSec=traffic_.connectionsNew;traffic_.errorRate=(double)traffic_.errors/events_.size();}if(!v.empty()){std::sort(v.begin(),v.end());latency_.samples=v.size();latency_.avgMs=ls/v.size();latency_.p50Ms=v[v.size()/2];latency_.p95Ms=v[(v.size()*95)/100];latency_.p99Ms=v[(v.size()*99)/100];latency_.maxMs=v.back();}if(lifetime_.samples)lifetime_.avgMs=lifeSum/lifetime_.samples;}
}
