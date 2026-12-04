#include "search_core.hpp"
#include <chrono>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <directory> <whole-word>\n";
        return 2;
    }
    const std::string directory = argv[1], term = argv[2];
    if (!valid_term(term)) { std::cerr << "Search term must contain only letters, digits, or underscore.\n"; return 2; }
    try {
        const auto files = list_text_files(directory);
        std::vector<FileResult> results;
        results.reserve(files.size());
        const auto start = std::chrono::steady_clock::now();
        for (const auto& path : files) results.push_back(search_one_file(path, term));
        const auto stop = std::chrono::steady_clock::now();
        const double elapsed = std::chrono::duration<double, std::milli>(stop - start).count();
        print_results(results, "sequential", 1, elapsed);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
