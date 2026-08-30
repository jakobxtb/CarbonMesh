#include "carbonmesh/rolling_window.hpp"
#include "carbonmesh/config.hpp"
#include <cassert>
#include <iostream>
using namespace carbonmesh;
int main(){Event e;e.timestampMs=1000;e.bytesIn=100;e.bytesOut=50;e.latencyMs=10;RollingWindow w(10000);w.add(e);w.refresh(1000);assert(w.traffic().bytesIn==100);assert(w.latency().p50Ms==10);Config c;assert(!c.validate());std::cout<<"4 tests passed\n";}
