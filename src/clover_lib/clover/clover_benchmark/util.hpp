#pragma once

// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include <cstdint>
#include <string>

#include "gtest/gtest.h"  // IWYU pragma: keep

#include "clover/clover_benchmark/intercept_reporter.hpp"  // IWYU pragma: keep

#define bm_assert(name, min_perf, target_perf)            \
    BENCHMARK(name);                                      \
    [[maybe_unused]] static const bool bm_assert_##name = \
            clover_bm::register_assert(#name, min_perf, target_perf)

namespace clover_bm {

struct assert_threshold {
    std::string name;
    double min_perf;
    double target_perf;
};

bool register_assert(const char* name, double min_perf, double target_perf);
int register_assertion_tests();

using bm_int = uint_fast16_t;

constexpr bm_int fs_48k          = 48000;
constexpr bm_int nyquist_48k     = fs_48k / 2;
constexpr bm_int seconds_10      = 10;
constexpr bm_int samples_10s_48k = fs_48k * seconds_10;
constexpr bm_int duration        = seconds_10;

}  // namespace clover_bm
