#include "web2paper.h"

#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
#include <regex>
#include <locale>
#include <codecvt>
#include <cmath>
#include <wkhtmltox/pdf.h>
#include <cstdio>
#include <unistd.h>
#include <uuid/uuid.h>

web2paper::web2paper() {}

web2paper::~web2paper() {}

std::string web2paper::random_string(size_t length)
{
    static const char chars[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static thread_local std::mt19937_64 rng{std::random_device{}()};
    std::uniform_int_distribution<size_t> dist(0, sizeof(chars) - 2);
    std::string s;
    s.reserve(length);
    for (size_t i = 0; i < length; ++i)
        s.push_back(chars[dist(rng)]);
    return s;
}

bool web2paper::write_file(const fs::path &p, const std::string &data)
{
    std::ofstream ofs(p, std::ios::binary);
    if (!ofs)
        return false;
    ofs.write(data.data(), static_cast<std::streamsize>(data.size()));
    return ofs.good();
}

bool web2paper::read_file(const fs::path &p, std::string &out)
{
    std::ifstream ifs(p, std::ios::binary);
    if (!ifs)
        return false;
    std::ostringstream ss;
    ss << ifs.rdbuf();
    out = ss.str();
    return true;
}

int web2paper::run_cmd(const std::string &cmd)
{
    return std::system(cmd.c_str());
}

std::string make_temp_html_filename()
{
    uuid_t binuuid;
    uuid_generate_random(binuuid);

    char uuid_str[37];
    uuid_unparse_lower(binuuid, uuid_str);

    std::string tmp_file = std::string("/tmp/web2paper_") + uuid_str + ".html";
    return tmp_file;
}

void web2paper::build_pdf_from_html_string(
    const std::string &html_string,
    std::string &out_pdf,
    const std::string &page_size = "A4",
    const std::string &page_orientation = "Portrait")
{
    wkhtmltopdf_init(0);
    wkhtmltopdf_global_settings *gs = wkhtmltopdf_create_global_settings();
    wkhtmltopdf_object_settings *os = wkhtmltopdf_create_object_settings();

    wkhtmltopdf_set_global_setting(gs, "out", "");
    wkhtmltopdf_set_global_setting(gs, "page-size", page_size.c_str());
    wkhtmltopdf_set_global_setting(gs, "orientation", page_orientation.c_str());
    wkhtmltopdf_set_global_setting(gs, "margin-top", "10mm");
    wkhtmltopdf_set_global_setting(gs, "margin-bottom", "10mm");
    wkhtmltopdf_set_global_setting(gs, "margin-left", "10mm");
    wkhtmltopdf_set_global_setting(gs, "margin-right", "10mm");
    wkhtmltopdf_set_global_setting(gs, "load.error_handling", "ignore");

    wkhtmltopdf_set_object_setting(os, "load.wait_time", "2000");
    wkhtmltopdf_set_object_setting(os, "web.default_encoding", "utf-8");

    std::string tmp_html = make_temp_html_filename();
    std::ofstream tmp_file(tmp_html);
    if (!tmp_file)
        throw std::runtime_error("Failed to open temp HTML file for writing");
    tmp_file << html_string;
    tmp_file.close();

    wkhtmltopdf_set_object_setting(os, "page", tmp_html.c_str());

    wkhtmltopdf_converter *conv = wkhtmltopdf_create_converter(gs);
    wkhtmltopdf_add_object(conv, os, nullptr);

    if (!wkhtmltopdf_convert(conv))
    {
        wkhtmltopdf_destroy_converter(conv);
        std::remove(tmp_html.c_str());
        wkhtmltopdf_deinit();
        throw std::runtime_error("PDF conversion failed");
    }

    const unsigned char *pdf_data = nullptr;
    long pdf_len = wkhtmltopdf_get_output(conv, &pdf_data);
    out_pdf.assign(reinterpret_cast<const char *>(pdf_data), pdf_len);

    wkhtmltopdf_destroy_converter(conv);
    std::remove(tmp_html.c_str());
    wkhtmltopdf_deinit();
}
