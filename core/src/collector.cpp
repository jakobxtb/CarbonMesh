#include "carbonmesh/collector.hpp"
#include <chrono>
#include <thread>
namespace carbonmesh {
DemoCollector::DemoCollector(const Config&c):config_(c){}
std::optional<std::string> DemoCollector::start(EventSink s){if(running_)return "already running";sink_=std::move(s);running_=true;worker_=std::thread(&DemoCollector::runLoop,this);return std::nullopt;}
void DemoCollector::stop(){running_=false;if(worker_.joinable())worker_.join();}
bool DemoCollector::running()const{return running_;}
Event DemoCollector::nextEvent(std::mt19937_64&r){Event e;e.timestampMs=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();e.interface="demo0";e.service="https-8443";e.destination="localhost:8443";e.protocol=Protocol::HTTPS;e.kind=(r()%10==0)?EventKind::New:EventKind::Traffic;e.bytesIn=1000+(r()%10000);e.bytesOut=e.bytesIn/3;e.latencyMs=20.0+(r()%20);return e;}
void DemoCollector::runLoop(){std::mt19937_64 r(config_.demoSeed);while(running_){sink_(nextEvent(r));std::this_thread::sleep_for(std::chrono::milliseconds(200));}}
void DemoCollector::generate(size_t n,EventSink s){std::mt19937_64 r(config_.demoSeed);for(size_t i=0;i<n;i++)s(nextEvent(r));}
}
