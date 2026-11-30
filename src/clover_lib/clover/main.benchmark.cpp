#include <benchmark/benchmark.h>
#include <cstdlib>
#include <cstring>

#include "clover/clover_benchmark/intercept_reporter.hpp"
#include "clover/clover_benchmark/util.hpp"

int main(int argc, char** argv) {
    bool color = std::getenv("NO_COLOR") == nullptr;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--no-color") != 0)
            continue;

        color = false;

        // splice out flag
        for (int j = i; j < argc - 1; ++j)
            argv[j] = argv[j + 1];
        --argc;
        argv[argc] = nullptr;
        --i;
    }

    // benchmark calls exit(0) after printing --help
    benchmark::Initialize(&argc, argv);

    if (benchmark::ReportUnrecognizedArguments(argc, argv))
        return 1;

    InterceptReporter reporter;
    benchmark::RunSpecifiedBenchmarks(&reporter);
    benchmark::Shutdown();

    return clover_bm::print_assertion_table(color) == 0 ? 0 : 1;
}
