#include "webserv.hpp"

LocationConfig::LocationConfig()
    : path()
    , allowed_methods()
    , redirect_code(0)
    , redirect_target()
    , root()
    , autoindex(false)
    , index_files()
    , upload_enabled(false)
    , upload_store()
    , requires_auth(false)
    , cgi_handlers()
    , client_max_body_size(-1)
{}


ListenEndpoint::ListenEndpoint()
    : host(), port(0)
{}

ListenEndpoint::ListenEndpoint(const std::string& h, uint16_t p)
    : host(h), port(p)
{}


ServerConfig::ServerConfig()
    : listen()
    , server_names()
    , error_pages()
    , client_max_body_size(1048576)
    , locations()
{}
