#include <iostream>
#include <string>
#include <fstream>
#include <ryml/ryml.hpp>
#include <ryml/ryml_std.hpp>

// Define the struct to hold configuration data
struct Config {
    std::string path_raw;
    std::string path_L2_ori;
    std::string path_offline_save;
    std::string path_factor_save;
    std::string mode;
    int offline_sleep_sec;
    bool save_kline_data;
};

// Function to parse the YAML file into the Config struct
Config parseConfig(const std::string& filepath) {
    Config config;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open config file " << filepath << std::endl;
        exit(1);
    }
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    ryml::Tree tree = ryml::parse_in_place(ryml::to_substr(content));
    ryml::ConstNodeRef root = tree.rootref();

    root["path_raw"] >> config.path_raw;
    root["path_L2_ori"] >> config.path_L2_ori;
    root["path_offline_save"] >> config.path_offline_save;
    root["path_factor_save"] >> config.path_factor_save;
    root["mode"] >> config.mode;
    root["offline_sleep_sec"] >> config.offline_sleep_sec;
    root["save_kline_data"] >> config.save_kline_data;

    return config;
}

int main() {
    Config config = parseConfig("config.yaml");

    std::cout << "Configuration Loaded:" << std::endl;
    std::cout << "  path_raw: " << config.path_raw << std::endl;
    std::cout << "  path_L2_ori: " << config.path_L2_ori << std::endl;
    std::cout << "  path_offline_save: " << config.path_offline_save << std::endl;
    std::cout << "  path_factor_save: " << config.path_factor_save << std::endl;
    std::cout << "  mode: " << config.mode << std::endl;
    std::cout << "  offline_sleep_sec: " << config.offline_sleep_sec << std::endl;
    std::cout << "  save_kline_data: " << (config.save_kline_data ? "true" : "false") << std::endl;

    return 0;
}
