#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct FileResult {
    std::string path;
    std::uint64_t occurrences = 0;
    std::uint64_t matching_lines = 0;
    std::uint64_t bytes = 0;
};

inline std::string lower_ascii(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

inline bool is_word_char(unsigned char ch) {
    return std::isalnum(ch) != 0 || ch == '_';
}

inline std::uint64_t count_whole_word(const std::string& line_lower, const std::string& term_lower) {
    std::uint64_t count = 0;
    std::size_t pos = 0;
    while ((pos = line_lower.find(term_lower, pos)) != std::string::npos) {
        const bool left_ok = pos == 0 || !is_word_char(static_cast<unsigned char>(line_lower[pos - 1]));
        const std::size_t after = pos + term_lower.size();
        const bool right_ok = after == line_lower.size() || !is_word_char(static_cast<unsigned char>(line_lower[after]));
        if (left_ok && right_ok) ++count;
        pos += term_lower.size();
    }
    return count;
}

inline std::vector<std::string> list_text_files(const std::string& directory) {
    fs::path root(directory);
    if (!fs::exists(root) || !fs::is_directory(root))
        throw std::runtime_error("Input path is not a directory: " + directory);
    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(root)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
            files.push_back(entry.path().string());
    }
    std::sort(files.begin(), files.end());
    return files;
}

inline FileResult search_one_file(const std::string& path, const std::string& term) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot open file: " + path);
    FileResult result;
    result.path = path;
    result.bytes = fs::file_size(path);
    const std::string needle = lower_ascii(term);
    std::string line;
    while (std::getline(input, line)) {
        const auto hits = count_whole_word(lower_ascii(line), needle);
        if (hits) {
            result.occurrences += hits;
            ++result.matching_lines;
        }
    }
    return result;
}

inline void print_results(const std::vector<FileResult>& results, const std::string& mode,
                          int workers, double elapsed_ms) {
    std::uint64_t hits = 0, lines = 0, bytes = 0, files_hit = 0;
    for (const auto& result : results) {
        hits += result.occurrences;
        lines += result.matching_lines;
        bytes += result.bytes;
        files_hit += result.occurrences > 0;
    }
    for (const auto& result : results) {
        if (result.occurrences)
            std::cout << "FILE " << result.path << " occurrences=" << result.occurrences
                      << " matching_lines=" << result.matching_lines << '\n';
    }
    std::cout << std::fixed << std::setprecision(3)
              << "SUMMARY mode=" << mode << " files=" << results.size()
              << " files_with_matches=" << files_hit << " occurrences=" << hits
              << " matching_lines=" << lines << " bytes_scanned=" << bytes
              << " workers=" << workers << " elapsed_ms=" << elapsed_ms << '\n';
}

inline bool valid_term(const std::string& term) {
    if (term.empty()) return false;
    return std::all_of(term.begin(), term.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '_';
    });
}
