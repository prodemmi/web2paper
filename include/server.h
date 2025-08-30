#define CPPHTTPLIB_THREAD_POOL_COUNT 8
#include "httplib.h"

#include "web2paper.h"

using str = std::string;

class server
{
private:
    int port;
    str host;
    web2paper *w2p;
    httplib::Server srv;

public:
    server(str h, int p) : host(h), port(p), w2p(nullptr) {}
    ~server() { 
        if (w2p) {
            delete w2p;
            w2p = nullptr;
        }
    }

    void registerRoutes();
    void startServer();
};