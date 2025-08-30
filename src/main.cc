/*
    --- Written by prodemmi (malekpour-dev.ir)
    --- 2025 Aug 28
    --- It improves HTML-to-PDF rendering for tables, reports, and similar content.
*/

#include "server.h"
#include <qt5/QtWidgets/qapplication.h>

int main(int argc, char **argv)
{
    QApplication app(argc, argv); 

    std::string host = argc > 1 ? argv[1] : "127.0.0.1";
    int port = argc > 2 ? std::stoi(argv[2]) : 8080;

    server srv(host, port);

    srv.registerRoutes();
    srv.startServer();

    return 0;
}
