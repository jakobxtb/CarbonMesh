#include "carbonmesh/events.hpp"
namespace carbonmesh {
const char* protocolName(Protocol p){switch(p){case Protocol::TCP:return "tcp";case Protocol::UDP:return "udp";case Protocol::HTTP:return "http";case Protocol::HTTPS:return "https";case Protocol::DNS:return "dns";default:return "other";}}
Protocol protocolFromName(const std::string&s){if(s=="tcp")return Protocol::TCP;if(s=="udp")return Protocol::UDP;if(s=="http")return Protocol::HTTP;if(s=="https")return Protocol::HTTPS;if(s=="dns")return Protocol::DNS;return Protocol::Other;}
const char* eventKindName(EventKind k){switch(k){case EventKind::New:return "new";case EventKind::Closed:return "closed";case EventKind::Traffic:return "traffic";default:return "error";}}
}
