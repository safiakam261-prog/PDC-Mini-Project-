#include "search_core.hpp"
#include <chrono>
#include <omp.h>

int main(int argc, char** argv) {
    if (argc < 4 || argc > 5) {
        std::cerr << "Usage: " << argv[0] << " <directory> <whole-word> <threads> [dynamic|static]\n";
        return 2;
    }
    const std::string directory = argv[1], term = argv[2];
    const int threads = std::stoi(argv[3]);
    const std::string schedule = argc == 5 ? argv[4] : "dynamic";
    if (!valid_term(term) || threads < 1 || (schedule != "dynamic" && schedule != "static")) {
        std::cerr << "Invalid term, thread count, or schedule.\n"; return 2;
    }
    try {
        const auto files = list_text_files(directory);
        std::vector<FileResult> results(files.size());
        std::vector<std::string> errors(files.size());
        omp_set_num_threads(threads);
        omp_set_schedule(schedule == "dynamic" ? omp_sched_dynamic : omp_sched_static, 1);
        const auto start = std::chrono::steady_clock::now();
        #pragma omp parallel for schedule(runtime)
        for (long long i = 0; i < static_cast<long long>(files.size()); ++i) {
            try { results[static_cast<std::size_t>(i)] = search_one_file(files[static_cast<std::size_t>(i)], term); }
            catch (const std::exception& e) { errors[static_cast<std::size_t>(i)] = e.what(); }
        }
        const auto stop = std::chrono::steady_clock::now();
        for (const auto& error : errors) if (!error.empty()) { std::cerr << "Error: " << error << '\n'; return 1; }
        const double elapsed = std::chrono::duration<double, std::milli>(stop - start).count();
        print_results(results, "openmp_" + schedule, threads, elapsed);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n'; return 1;
    }
}
