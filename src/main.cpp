#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <future>
#include <iostream>
#include <string>
#include <vector>

#include "colors.hpp"
#include "httplib.h"

struct Site {
    std::string name;
    std::string url;
};

struct CheckResult {
    std::string name;
    bool up = false;
    std::string detail;
};

static std::string get_default_config_path() {
#ifdef _WIN32
    const char* home = std::getenv("USERPROFILE");
#else
    const char* home = std::getenv("HOME");
#endif
    if (!home) return "";
    return std::string(home) + "/.amiup/sites.conf";
}

static std::string trim(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::vector<Site> parse_config(const std::string& path) {
    std::vector<Site> sites;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto pipe = line.find('|');
        if (pipe != std::string::npos) {
            sites.push_back({trim(line.substr(0, pipe)), trim(line.substr(pipe + 1))});
        } else {
            sites.push_back({line, line});
        }
    }
    return sites;
}

struct UrlParts {
    std::string base; // e.g. "https://host:port"
    std::string path; // e.g. "/health"
};

static UrlParts split_url(const std::string& url) {
    // Find scheme
    auto scheme_end = url.find("://");
    if (scheme_end == std::string::npos) {
        return {"http://" + url, "/"};
    }
    auto host_start = scheme_end + 3;
    auto path_start = url.find('/', host_start);
    if (path_start == std::string::npos) {
        return {url, "/"};
    }
    return {url.substr(0, path_start), url.substr(path_start)};
}

static CheckResult check_site(const Site& site) {
    CheckResult result;
    result.name = site.name;

    auto parts = split_url(site.url);
    httplib::Client client(parts.base);
    client.set_connection_timeout(5);
    client.set_read_timeout(5);
    client.set_follow_location(true);

    auto res = client.Get(parts.path);
    if (!res) {
        result.up = false;
        result.detail = httplib::to_string(res.error());
    } else if (res->status == 200) {
        result.up = true;
        result.detail = "HTTP 200";
    } else {
        result.up = false;
        result.detail = "HTTP " + std::to_string(res->status);
    }
    return result;
}

int main(int argc, char* argv[]) {
    colors::enable_virtual_terminal();

    std::string config_path;
    if (argc > 1) {
        config_path = argv[1];
    } else {
        config_path = get_default_config_path();
    }

    if (config_path.empty() || !std::filesystem::exists(config_path)) {
        std::cerr << colors::RED << "Config file not found: " << colors::RESET
                  << (config_path.empty() ? "(could not determine home directory)" : config_path)
                  << "\n\n";
        std::cerr << "Create it with:\n\n"
                  << "  mkdir -p ~/.amiup\n"
                  << "  cat > ~/.amiup/sites.conf << 'EOF'\n"
                  << "  # My sites\n"
                  << "  Google | https://www.google.com\n"
                  << "  GitHub | https://github.com\n"
                  << "  EOF\n\n";
        std::cerr << "Or pass a path: " << colors::BOLD << "amiup /path/to/sites.conf" << colors::RESET << "\n";
        return 1;
    }

    auto sites = parse_config(config_path);
    if (sites.empty()) {
        std::cerr << colors::YELLOW << "No sites found in " << config_path << colors::RESET << "\n";
        return 1;
    }

    std::cout << colors::CYAN << "Checking " << sites.size() << " site(s)..." << colors::RESET << "\n\n";

    // Launch async tasks
    std::vector<std::future<CheckResult>> futures;
    for (const auto& site : sites) {
        futures.push_back(std::async(std::launch::async, check_site, site));
    }

    // Collect results
    int up_count = 0;
    for (auto& f : futures) {
        auto result = f.get();
        if (result.up) {
            up_count++;
            std::cout << colors::GREEN << colors::BOLD << "  [UP]   " << colors::RESET
                      << result.name << " — " << result.detail << "\n";
        } else {
            std::cout << colors::RED << colors::BOLD << "  [DOWN] " << colors::RESET
                      << result.name << " — " << result.detail << "\n";
        }
    }

    int total = static_cast<int>(sites.size());
    std::cout << "\n";
    if (up_count == total) {
        std::cout << colors::GREEN << colors::BOLD << up_count << "/" << total << " sites UP" << colors::RESET << "\n";
    } else {
        std::cout << colors::YELLOW << colors::BOLD << up_count << "/" << total << " sites UP" << colors::RESET << "\n";
    }

    return (up_count == total) ? 0 : 1;
}
