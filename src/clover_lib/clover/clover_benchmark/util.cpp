// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include "clover/clover_benchmark/util.hpp"

#include <string>
#include <utility>
#include <vector>

#include "gtest/gtest.h"

#include "clover/clover_benchmark/intercept_reporter.hpp"

namespace clover_bm {

namespace {

    std::vector<assert_threshold>& thresholds() {
        static std::vector<assert_threshold> instance;
        return instance;
    }

    class assert_test : public ::testing::Test {
       public:
        assert_test(std::string name, double value, double limit)
            : m_name(std::move(name)), m_value(value), m_limit(limit) {
        }

        void TestBody() override {
            EXPECT_LE(m_value, m_limit) << m_name;
        }

       private:
        std::string m_name;
        double m_value;
        double m_limit;
    };

}  // namespace

bool register_assert(const char* name, double min_perf, double target_perf) {
    thresholds().push_back({name, min_perf, target_perf});
    return true;
}

int register_assertion_tests() {
    int registered = 0;

    for (const auto& threshold : thresholds()) {
        auto it = InterceptReporter::run_map.find(threshold.name);
        if (it == InterceptReporter::run_map.end())
            it = InterceptReporter::run_map.find(threshold.name + "_mean");
        if (it == InterceptReporter::run_map.end())
            continue;

        const double value = it->second;

        ::testing::RegisterTest(
                "minimum_performance",
                threshold.name.c_str(),
                nullptr,
                nullptr,
                __FILE__,
                __LINE__,
                [threshold, value]() -> assert_test* {
                    return new assert_test(threshold.name, value, threshold.min_perf);
                });

        ::testing::RegisterTest(
                "ideal_performance",
                threshold.name.c_str(),
                nullptr,
                nullptr,
                __FILE__,
                __LINE__,
                [threshold, value]() -> assert_test* {
                    return new assert_test(threshold.name, value, threshold.target_perf);
                });

        registered += 2;
    }

    return registered;
}

}  // namespace clover_bm
