#line 1 "/home/slawek/dev/Klawiatura/test/layout_config/compiler/ConfigCopyPaster.cpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct ConfigBlock {
    std::string path;
    std::string signature;
    std::string content;
};

static const std::string BEGIN_MARKER = "// __CONFIG__ _BEGIN_";
static const std::string END_MARKER = "// __CONFIG__ _END_";
static const std::string REPLACE = "// __CONFIG__ REPLACE ";
static const std::string REPLACE_END = "// __CONFIG__ REPLACE_END";

std::string trim(const std::string &s) {
    const auto begin = s.find_first_not_of(" \t\r");
    const auto end = s.find_last_not_of(" \t\r");

    if (begin == std::string::npos) return {};

    return s.substr(begin, end - begin + 1);
}

std::vector<ConfigBlock> parseConfigFile(const std::string &filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Failed to open: " + filename);

    std::vector<ConfigBlock> blocks;
    std::string line;
    ConfigBlock current;
    bool inside = false;

    while (std::getline(file, line)) {
        if (!inside) {
            if (line.rfind(BEGIN_MARKER, 0) != 0) continue;

            auto header = trim(line.substr(BEGIN_MARKER.size()));
            auto split = header.find_first_of(" \t");

            if (split == std::string::npos) throw std::runtime_error("Invalid CONFIG BEGIN: " + line);

            current.path = header.substr(0, split);
            current.signature = trim(header.substr(split));

            if (current.signature.empty()) throw std::runtime_error("Missing signature: " + line);

            current.content.clear();
            inside = true;
        } else if (trim(line) == END_MARKER) {
            blocks.push_back(std::move(current));
            inside = false;
        } else {
            current.content += line + '\n';
        }
    }

    if (inside) throw std::runtime_error("Missing CONFIG END");

    return blocks;
}

void paste(const ConfigBlock &block) {
    std::ifstream in(block.path);
    if (!in) throw std::runtime_error("Failed to open: " + block.path);

    const std::string marker = REPLACE + block.signature;

    std::string output;
    std::string line;
    bool replacing = false;
    bool found = false;

    while (std::getline(in, line)) {
        const auto trimmed = trim(line);

        if (!replacing && trimmed == marker) {
            output += line + '\n';
            output += block.content;
            replacing = true;
            found = true;
        } else if (replacing && trimmed == REPLACE_END) {
            output += line + '\n';
            replacing = false;
        } else if (!replacing) {
            output += line + '\n';
        }
    }

    if (replacing) throw std::runtime_error("Missing REPLACE_END in: " + block.path);

    if (!found) throw std::runtime_error("Missing replacement marker '" + marker + "' in: " + block.path);

    std::ofstream out(block.path);
    if (!out) throw std::runtime_error("Failed to write: " + block.path);

    out << output;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file>\n";
        return 1;
    }

    try {
        const auto configFile = std::filesystem::absolute(argv[1]);
        const auto baseDir = configFile.parent_path();

        for (auto &block : parseConfigFile(configFile.string())) {
            block.path = (baseDir / block.path).lexically_normal().string();

            paste(block);
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 1;
}
