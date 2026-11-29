// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include <ranges>

#include "benchmark/benchmark.h"

#include "clover/dsp/env_adsr.hpp"

#include "clover/clover_benchmark/util.hpp"

using namespace clover::dsp;

static void BM_dadhdsr_loop_busy(benchmark::State& state) {
    auto range = std::views::iota(0, static_cast<int>(clover_bm::samples_10s_48k));
    dahdsr env;
    env.set(480, 4800, 4800, 4800, 0.7, 4800);

    int counter = 0;

    for (const auto& i : state) {
        for (const auto& i : range) {
            if (counter == 0) {
                env.key_on();
            } else if (counter == 6000) {
                env.key_off();
            } else if (counter == 26000) {
                counter = -1;
            }
            ++counter;
            benchmark::DoNotOptimize(env.tick());
        }
    }
}

static void BM_dadhdsr_fallthrough_busy(benchmark::State& state) {
    auto range = std::views::iota(0, static_cast<int>(clover_bm::samples_10s_48k));
    dadhdsr_case_fallthrough env;
    env.set(480, 4800, 4800, 4800, 0.7, 4800);

    int counter = 0;

    for (const auto& i : state) {
        for (const auto& i : range) {
            if (counter == 0) {
                env.key_on();
            } else if (counter == 6000) {
                env.key_off();
            } else if (counter == 26000) {
                counter = -1;
            }
            ++counter;
            benchmark::DoNotOptimize(env.tick());
        }
    }
}

static void BM_dadhdsr_loop_zero_skip(benchmark::State& state) {
    auto range = std::views::iota(0, static_cast<int>(clover_bm::samples_10s_48k));
    dahdsr env;
    env.set(0, 0, 0, 0, 0.5, 0);

    int counter = 0;

    for (const auto& i : state) {
        for (const auto& i : range) {
            if (counter == 0) {
                env.key_on();
            } else if (counter == 1) {
                env.key_off();
            } else if (counter == 2) {
                counter = -1;
            }
            ++counter;
            benchmark::DoNotOptimize(env.tick());
        }
    }
}

static void BM_dadhdsr_fallthrough_zero_skip(benchmark::State& state) {
    auto range = std::views::iota(0, static_cast<int>(clover_bm::samples_10s_48k));
    dadhdsr_case_fallthrough env;
    env.set(0, 0, 0, 0, 0.5, 0);

    int counter = 0;

    for (const auto& i : state) {
        for (const auto& i : range) {
            if (counter == 0) {
                env.key_on();
            } else if (counter == 1) {
                env.key_off();
            } else if (counter == 2) {
                counter = -1;
            }
            ++counter;
            benchmark::DoNotOptimize(env.tick());
        }
    }
}

bm_assert(
        BM_dadhdsr_loop_busy,
        clover_bm::duration / 3000.,  // min
        clover_bm::duration / 4500.   // target
);

bm_assert(
        BM_dadhdsr_fallthrough_busy,
        clover_bm::duration / 3000.,  // min
        clover_bm::duration / 4500.   // target
);

bm_assert(
        BM_dadhdsr_loop_zero_skip,
        clover_bm::duration / 150.,  // min
        clover_bm::duration / 300.   // target
);

bm_assert(
        BM_dadhdsr_fallthrough_zero_skip,
        clover_bm::duration / 150.,  // min
        clover_bm::duration / 300.   // target
);
