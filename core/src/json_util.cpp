#include "carbonmesh/json_util.hpp"
namespace carbonmesh {
void JsonValue::set(const std::string&k,JsonValue v){if(!isObject())value_=Object{};std::get<Object>(value_).push_back({k,std::move(v)});}
const JsonValue* JsonValue::get(const std::string&k)const{if(!isObject())return nullptr;for(const auto&p:std::get<Object>(value_))if(p.first==k)return &p.second;return nullptr;}
void JsonValue::push(JsonValue v){if(!isArray())value_=Array{};std::get<Array>(value_).push_back(std::move(v));}
std::string jsonEscape(const std::string&s){std::string o;for(char c:s){if(c=="\""[0])o+="\\\"";else if(c=="\\"[0])o+="\\\\";else o+=c;}return o;}
std::string JsonValue::serialize()const{if(isNull())return "null";if(isBool())return asBool()?"true":"false";if(isInt())return std::to_string(asInt());if(isDouble())return std::to_string(asDouble());if(isString())return "\""+jsonEscape(asString())+"\"";if(isArray()){std::string o="[";bool f=true;for(const auto&v:asArray()){if(!f)o+=",";f=false;o+=v.serialize();}return o+"]";}std::string o="{";bool f=true;for(const auto&p:asObject()){if(!f)o+=",";f=false;o+="\""+jsonEscape(p.first)+"\":"+p.second.serialize();}return o+"}";}
std::optional<JsonValue> jsonParse(const std::string&){return std::nullopt;}
}
