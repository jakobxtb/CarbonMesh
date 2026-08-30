#include "carbonmesh/api_server.hpp"
namespace carbonmesh {
struct ApiServer::Impl{};
ApiServer::ApiServer(const std::string&,uint16_t):impl_(std::make_unique<Impl>()){}
ApiServer::~ApiServer()=default;
void ApiServer::route(const std::string&,const std::string&,Handler){}
void ApiServer::routeStream(const std::string&,std::function<std::string()>,int){}
std::optional<std::string> ApiServer::start(){return std::nullopt;}
void ApiServer::stop(){}
bool ApiServer::running()const{return false;}
HttpResponse makeHealthResponse(){return {200,"application/json","{\"status\":\"ok\"}"};}
HttpResponse makeStatusResponse(const MetricsEngine&,const std::string&,const std::vector<Anomaly>&){return makeHealthResponse();}
HttpResponse makeConnectionsResponse(const MetricsEngine&){return makeHealthResponse();}
HttpResponse makeMetricsResponse(const MetricsEngine&){return makeHealthResponse();}
HttpResponse makeLatencyResponse(const MetricsEngine&){return makeHealthResponse();}
HttpResponse makeProtocolsResponse(const MetricsEngine&){return makeHealthResponse();}
HttpResponse makeAnomaliesResponse(const std::vector<Anomaly>&){return makeHealthResponse();}
}
