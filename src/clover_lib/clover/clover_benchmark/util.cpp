// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include "clover/clover_benchmark/util.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "clover/clover_benchmark/intercept_reporter.hpp"

namespace clover_bm {

namespace {

    std::vector<assert_threshold>& thresholds() {
        static std::vector<assert_threshold> instance;
        return instance;
    }

    struct table_row {
        const assert_threshold* threshold;
        double achieved;
    };

    std::string fixed(double value, int precision) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(precision) << value;
        return out.str();
    }

    constexpr int bg_below_min   = 124;
    constexpr int bg_below_goal  = 57;
    constexpr int bg_at_goal     = 22;
    constexpr int fg_white       = 231;
    constexpr int achieved_width = 10;

    std::string background(int code) {
        return "\033[48;5;" + std::to_string(code) + "m";
    }

    std::string foreground(int code) {
        return "\033[38;5;" + std::to_string(code) + "m";
    }

    std::string pad_left(std::string text, int width) {
        if (static_cast<int>(text.size()) < width)
            text.insert(0, width - text.size(), ' ');
        return text;
    }

    constexpr const char* reset = "\033[0m";

}  // namespace

bool register_assert(const char* name, double min_perf, double target_perf) {
    thresholds().push_back({name, duration / min_perf, duration / target_perf});
    return true;
}

int print_assertion_table(bool colored) {
    std::vector<table_row> rows;
    std::size_t name_width = std::string("benchmark").size();

    for (const auto& threshold : thresholds()) {
        auto it = InterceptReporter::run_map.find(threshold.name);
        if (it == InterceptReporter::run_map.end())
            it = InterceptReporter::run_map.find(threshold.name + "_mean");
        if (it == InterceptReporter::run_map.end())
            continue;

        rows.push_back({&threshold, duration / it->second});
        name_width = std::max(name_width, threshold.name.size());
    }

    if (rows.empty())
        return 0;

    int below_min = 0;

    std::cout << '\n'
              << std::left << std::setw(static_cast<int>(name_width)) << "benchmark" << "  " << std::right
              << std::setw(8) << "min" << std::setw(8) << "target" << "  " << std::setw(achieved_width)
              << "achieved" << '\n';

    for (const auto& row : rows) {
        const assert_threshold& threshold = *row.threshold;
        const std::string min_text        = fixed(threshold.min_count, 0);
        const std::string target_text     = fixed(threshold.target_count, 0);
        const std::string achieved        = pad_left(fixed(row.achieved, 1), achieved_width);

        int bg_code = bg_at_goal;
        if (row.achieved < threshold.min_count) {
            bg_code = bg_below_min;
            ++below_min;
        } else if (row.achieved < threshold.target_count) {
            bg_code = bg_below_goal;
        }

        std::cout << std::left << std::setw(static_cast<int>(name_width)) << threshold.name << "  "
                  << std::right << std::setw(8) << min_text << std::setw(8) << target_text << "  ";
        if (colored)
            std::cout << background(bg_code) << foreground(fg_white);
        std::cout << achieved;
        if (colored)
            std::cout << reset;
        std::cout << '\n';
    }

    return below_min;
}

}  // namespace clover_bm
