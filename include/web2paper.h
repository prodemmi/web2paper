#include <vector>
#include <unordered_map>
#include <map>
#include <filesystem>
#include <iostream>
#include <string>
#include <filesystem>
#include <chrono>
#include <random>
#include <cstring>
#include <stack>

namespace fs = std::filesystem;

struct HTMLNode
{
    std::string tag;
    std::string content;
    std::unordered_map<std::string, std::string> attributes;
    std::string inline_style;
    std::vector<HTMLNode> hildren;
};

class web2paper
{
public:
    web2paper();
    ~web2paper();

    std::string random_string(size_t length = 12);
    bool write_file(const fs::path &p, const std::string &data);
    bool read_file(const fs::path &p, std::string &out);
    int run_cmd(const std::string &cmd);
    
    void build_pdf_from_html_string(const std::string &html_string, std::string &out_pdf, const std::string &page_size, const std::string &page_orientation);
};