#include "server.h"
#include <filesystem>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

void server::registerRoutes()
{
    this->srv.set_pre_routing_handler([](const httplib::Request &req, httplib::Response &res)
                                      {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
        return httplib::Server::HandlerResponse::Unhandled; });

    this->srv.Options(".*", [](const httplib::Request &, httplib::Response &res)
                      {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
        res.status = 200; });

    this->srv.Get("/health", [](const httplib::Request &, httplib::Response &res)
                  { res.set_content("OK", "text/plain"); });

    this->srv.Get("/", [](const httplib::Request &, httplib::Response &res) {
        std::ifstream ifs("preview.html");
        if (!ifs) {
            res.status = 404;
            res.set_content("File not found", "text/plain");
            return;
        }

        std::stringstream buffer;
        buffer << ifs.rdbuf();
        std::string html = buffer.str();

        if (html.empty()) {
            res.status = 404;
            res.set_content("File not found", "text/plain");
        } else {
            res.set_content(html, "text/html");
        }
    });

    this->w2p = new web2paper();

    web2paper *ptr = w2p;

    this->srv.Post("/convert", [ptr](const httplib::Request &req, httplib::Response &res)
                   {
    try {
        if (req.body.empty()) {
            res.status = 400;
            res.set_content("Body must contain HTML.", "text/plain");
            return;
        }

        printf("Received HTML content: %s\n", req.body.c_str());
        
        
        if (req.body.find("@import") != std::string::npos) {
            printf("Warning: HTML contains @import rules which may cause delays\n");
        }
        
        if (req.body.find("font-family:") != std::string::npos) {
            printf("Info: HTML contains font-family declarations\n");
        }

        std::string pdf_data;
        std::string page_size = "A4";
        if(req.has_param("page_size")) {
            page_size = req.get_param_value("page_size");
        }
         std::string page_orientation = "Portrait";
        if(req.has_param("page_orientation")) {
            page_orientation = req.get_param_value("page_orientation");
        }

        
        auto start_time = std::chrono::high_resolution_clock::now();
        
        printf("Starting PDF conversion...\n");
        ptr->build_pdf_from_html_string(req.body, pdf_data, page_size, page_orientation);
        
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        printf("PDF conversion completed in %ld ms\n", duration.count());

        if (pdf_data.empty()) {
            res.status = 500;
            res.set_content("PDF conversion produced empty result", "text/plain");
            return;
        }

        res.set_header("Content-Type", "application/pdf");
        res.set_header("Content-Disposition", "attachment; filename=\"document.pdf\"");
        res.set_header("Content-Length", std::to_string(pdf_data.size()));
        res.set_content(pdf_data, "application/pdf");

        printf("Successfully generated PDF with %zu bytes\n", pdf_data.size());

    } catch (const std::exception &e) {
        printf("Error: %s\n", e.what());
        res.status = 500;
        res.set_content(std::string("Server error: ") + e.what(), "text/plain");
    } catch (...) {
        printf("Unknown error occurred\n");
        res.status = 500;
        res.set_content("Unknown server error occurred.", "text/plain");
    } });
}

void server::startServer()
{
    std::cout << "Starting server on " << host << ":" << port << std::endl;
    std::cout << "Health check: http://" << host << ":" << port << "/health" << std::endl;
    std::cout << "Convert endpoint: http://" << host << ":" << port << "/convert" << std::endl;

    if (!this->srv.listen(host, port))
    {
        std::cerr << "Failed to start server on " << host << ":" << port << std::endl;
    }
}