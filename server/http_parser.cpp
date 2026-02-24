#include "http_parser.hpp"
#include <sstream>

HttpRequest HttpParser::parse(const std::string& request){
    std::istringstream stream(request);
    HttpRequest req;

    stream >> req.method;
    stream >> req.path;
    
    return req;
};