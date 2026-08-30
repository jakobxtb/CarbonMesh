#include "carbonmesh/config.hpp"
#include <charconv>
namespace carbonmesh {
std::optional<std::string> Config::validate()const{if(mode==SourceMode::InterfaceCapture&&allowedInterfaces.empty())return "interface capture requires explicit allowlist";if(!port)return "invalid port";if(samplingRate==0)return "invalid sampling";return {};}
std::optional<std::string> parseArgs(const std::vector<std::string>&a,Config&c,std::string&command){if(a.empty())return "missing command";command=a[0];for(size_t i=1;i<a.size();i++){if(a[i]=="--no-serve")c.serveOnStart=false;else if(a[i]=="--demo")c.mode=SourceMode::Demo;else if(a[i]=="--interfaces")c.mode=SourceMode::InterfaceCapture;else if(a[i]=="--allow-interface"&&i+1<a.size())c.allowedInterfaces.push_back(a[++i]);else return "unknown option: "+a[i];}return {};}
}
