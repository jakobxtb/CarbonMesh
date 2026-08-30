#include "carbonmesh/anomaly.hpp"
namespace carbonmesh {
const char* severityName(AnomalySeverity s){return s==AnomalySeverity::Critical?"critical":s==AnomalySeverity::Warning?"warning":"info";}
AnomalyDetector::AnomalyDetector(int64_t l,int64_t s,double k):long_(l),short_(s),k_(k){}
void AnomalyDetector::add(const Event&e){long_.add(e);short_.add(e);}
std::vector<Anomaly> AnomalyDetector::detect(int64_t now)const{long_.refresh(now);short_.refresh(now);std::vector<Anomaly>o;auto&l=long_.traffic();auto&s=short_.traffic();if(l.bytesPerSec&&s.bytesPerSec>l.bytesPerSec*3){Anomaly a;a.metric="traffic.bytes_per_sec";a.baseline=l.bytesPerSec;a.observed=s.bytesPerSec;a.threshold=l.bytesPerSec*3;a.severity=AnomalySeverity::Warning;a.timestampMs=now;o.push_back(a);}return o;}
}
