// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include <ranges>

#include <gtest/gtest.h>

#include "clover/dsp/env_adsr.hpp"

using namespace clover;
using namespace dsp;

TEST(dsp_env_dahdsr, initializes_blank) {
    dadhdsr_case_fallthrough env;

    EXPECT_FLOAT_EQ(env.delay(), 0.f);
    EXPECT_FLOAT_EQ(env.attack(), 0.f);
    EXPECT_FLOAT_EQ(env.attack_gain(), 1.f);
    EXPECT_FLOAT_EQ(env.hold(), 0.f);
    EXPECT_FLOAT_EQ(env.decay(), 0.f);
    EXPECT_FLOAT_EQ(env.sustain(), 1.f);
    EXPECT_FLOAT_EQ(env.release(), 0.f);

    EXPECT_FALSE(env.is_active());

    EXPECT_FLOAT_EQ(env.tick(), 0.f);
}

TEST(dsp_env_dahdsr, sets_correctly) {
    dadhdsr_case_fallthrough env;

    env.set(10, 20, 30, 40, 0.5, 50);

    EXPECT_FLOAT_EQ(env.delay(), 10);
    EXPECT_FLOAT_EQ(env.attack(), 20);
    EXPECT_FLOAT_EQ(env.hold(), 30);
    EXPECT_FLOAT_EQ(env.decay(), 40);
    EXPECT_FLOAT_EQ(env.sustain(), 0.5);
    EXPECT_FLOAT_EQ(env.release(), 50);

    env.delay(100);
    EXPECT_FLOAT_EQ(env.delay(), 100);

    env.attack(200);
    EXPECT_FLOAT_EQ(env.attack(), 200);

    env.hold(300);
    EXPECT_FLOAT_EQ(env.hold(), 300);

    env.decay(400);
    EXPECT_FLOAT_EQ(env.decay(), 400);

    env.sustain(0.25);
    EXPECT_FLOAT_EQ(env.sustain(), 0.25);

    env.release(500);
    EXPECT_FLOAT_EQ(env.release(), 500);

    env.set(1, 2, 0.8, 3, 4, 0.5, 5);

    EXPECT_FLOAT_EQ(env.delay(), 1);
    EXPECT_FLOAT_EQ(env.attack(), 2);
    EXPECT_FLOAT_EQ(env.attack_gain(), 0.8);
    EXPECT_FLOAT_EQ(env.hold(), 3);
    EXPECT_FLOAT_EQ(env.decay(), 4);
    EXPECT_FLOAT_EQ(env.sustain(), 0.5);
    EXPECT_FLOAT_EQ(env.release(), 5);
}

TEST(dsp_env_dahdsr, key_must_be_on) {
    dadhdsr_case_fallthrough env;
    env.set(5, 5, 5, 5, 0.5, 5);

    for (auto _ : std::views::iota(0, 10))
        EXPECT_EQ(env.tick(), 0);
}

TEST(dsp_env_dahdsr, runs_correctly) {
    dadhdsr_case_fallthrough env;
    env.set(5, 5, 5, 5, 0.5, 5);

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::ready);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);

    for (auto _ : std::views::iota(0, 5))
        EXPECT_FLOAT_EQ(env.tick(), 0);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);

    for (auto _ : std::views::iota(0, 4))
        EXPECT_FLOAT_EQ(env.tick(), 1.0);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.9);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_FLOAT_EQ(env.tick(), 0.7);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    for (auto _ : std::views::iota(0, 4))
        EXPECT_FLOAT_EQ(env.tick(), 0.5);

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);
    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.1);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::ready);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_FLOAT_EQ(env.tick(), 0);
}

TEST(dsp_env_dahdsr, runs_correctly_attack_gain) {
    dadhdsr_case_fallthrough env;
    env.set(5, 5, 0.8, 5, 5, 0.5, 5);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);

    for (auto _ : std::views::iota(0, 5))
        EXPECT_FLOAT_EQ(env.tick(), 0);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    EXPECT_FLOAT_EQ(env.tick(), 0.16);
    EXPECT_FLOAT_EQ(env.tick(), 0.32);
    EXPECT_FLOAT_EQ(env.tick(), 0.48);
    EXPECT_FLOAT_EQ(env.tick(), 0.64);

    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);

    for (auto _ : std::views::iota(0, 4))
        EXPECT_FLOAT_EQ(env.tick(), 0.8);

    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.74);
    EXPECT_FLOAT_EQ(env.tick(), 0.68);
    EXPECT_FLOAT_EQ(env.tick(), 0.62);
    EXPECT_FLOAT_EQ(env.tick(), 0.56);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, zero_delay_skips_to_attack) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 5, 5, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);

    for (auto _ : std::views::iota(0, 4))
        EXPECT_FLOAT_EQ(env.tick(), 1.0);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.9);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_FLOAT_EQ(env.tick(), 0.7);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, zero_delay_attack_skips_to_hold) {
    dadhdsr_case_fallthrough env;
    env.set(0, 0, 5, 5, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);

    for (auto _ : std::views::iota(0, 4))
        EXPECT_FLOAT_EQ(env.tick(), 1.0);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.9);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_FLOAT_EQ(env.tick(), 0.7);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, zero_delay_attack_hold_skips_to_decay) {
    dadhdsr_case_fallthrough env;
    env.set(0, 0, 0, 5, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.9);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_FLOAT_EQ(env.tick(), 0.7);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, zero_delay_attack_hold_decay_skips_to_sustain) {
    dadhdsr_case_fallthrough env;
    env.set(0, 0, 0, 0, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_FLOAT_EQ(env.tick(), 0.5);
}

TEST(dsp_env_dahdsr, mid_delay_update) {
    dadhdsr_case_fallthrough env;
    env.set(10, 5, 5, 5, 0.5, 5);

    env.key_on();

    for (auto _ : std::views::iota(0, 3))
        EXPECT_FLOAT_EQ(env.tick(), 0);

    env.delay(15);

    for (auto _ : std::views::iota(0, 12)) {
        EXPECT_FLOAT_EQ(env.tick(), 0);
        EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);
    }

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);
}

TEST(dsp_env_dahdsr, mid_attack_update) {
    dadhdsr_case_fallthrough env;
    env.set(0, 10, 5, 5, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_FLOAT_EQ(env.tick(), 0.1);
    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);

    env.attack(20);

    for (auto i : std::views::iota(4, 20))
        EXPECT_FLOAT_EQ(env.tick(), static_cast<float>(i) / 20.f);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);
}

TEST(dsp_env_dahdsr, mid_hold_update) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 10, 5, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);

    for (auto _ : std::views::iota(0, 3))
        EXPECT_FLOAT_EQ(env.tick(), 1.0);

    env.hold(15);

    for (auto _ : std::views::iota(0, 12)) {
        EXPECT_FLOAT_EQ(env.tick(), 1.0);
        EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::hold);
    }

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.9);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);
    EXPECT_FLOAT_EQ(env.tick(), 0.7);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, mid_decay_update) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 5, 10, 0.5, 5);

    env.key_on();

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);
    EXPECT_FLOAT_EQ(env.tick(), 0.8);

    for (auto _ : std::views::iota(0, 5))
        EXPECT_FLOAT_EQ(env.tick(), 1.0);

    EXPECT_FLOAT_EQ(env.tick(), 1.0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.95);

    env.decay(20);

    for (auto i : std::views::iota(2, 20))
        EXPECT_FLOAT_EQ(env.tick(), 1.f - static_cast<float>(i) / 40.f);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
}

TEST(dsp_env_dahdsr, mid_sustain_update) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 5, 5, 0.5, 5);

    env.key_on();

    for (auto _ : std::views::iota(0, 16))
        env.tick();

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_FLOAT_EQ(env.tick(), 0.5);

    env.sustain(0.1);

    EXPECT_FLOAT_EQ(env.tick(), 0.1);
    EXPECT_FLOAT_EQ(env.tick(), 0.1);
    EXPECT_FLOAT_EQ(env.tick(), 0.1);
}

TEST(dsp_env_dahdsr, mid_release_update) {
    dadhdsr_case_fallthrough env;
    env.set(0, 2, 2, 2, 0.5, 5);

    env.key_on();

    for (auto _ : std::views::iota(0, 6))
        env.tick();

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);

    env.release(10);

    EXPECT_FLOAT_EQ(env.tick(), 0.35);
    EXPECT_FLOAT_EQ(env.tick(), 0.30);
    EXPECT_FLOAT_EQ(env.tick(), 0.25);
    EXPECT_FLOAT_EQ(env.tick(), 0.20);
    EXPECT_FLOAT_EQ(env.tick(), 0.15);
    EXPECT_FLOAT_EQ(env.tick(), 0.10);
    EXPECT_FLOAT_EQ(env.tick(), 0.05);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::ready);
}

TEST(dsp_env_dahdsr, key_on_retrigger_sustain_rules) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 5, 5, 0.5, 5);
    env.skip_retrig_until = dadhdsr_case_fallthrough::state::sustain;

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);

    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.6);

    for (auto _ : std::views::iota(0, 20))
        env.tick();

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::delay);

    EXPECT_FLOAT_EQ(env.tick(), 0);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::attack);
}

TEST(dsp_env_dahdsr, key_on_retrigger_release_rules) {
    dadhdsr_case_fallthrough env;
    env.set(0, 2, 2, 2, 0.5, 5);
    env.skip_retrig_until = dadhdsr_case_fallthrough::state::release;

    env.key_on();

    for (auto _ : std::views::iota(0, 10))
        env.tick();

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);
}

TEST(dsp_env_dahdsr, key_on_during_release_reenters_decay) {
    dadhdsr_case_fallthrough env;
    env.set(0, 2, 2, 3, 0.5, 5);
    env.skip_retrig_until = dadhdsr_case_fallthrough::state::release;

    env.key_on();

    for (auto _ : std::views::iota(0, 8))
        env.tick();

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);
    EXPECT_FLOAT_EQ(env.tick(), 0.5);

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    env.key_on();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::decay);

    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.3);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.5);
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    EXPECT_FLOAT_EQ(env.tick(), 0.5);
}

TEST(dsp_env_dahdsr, key_off_only_once) {
    dadhdsr_case_fallthrough env;
    env.set(0, 5, 5, 5, 0.5, 10);

    env.key_on();

    for (auto _ : std::views::iota(0, 20))
        env.tick();

    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::sustain);

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.45);
    EXPECT_FLOAT_EQ(env.tick(), 0.4);
    EXPECT_FLOAT_EQ(env.tick(), 0.35);

    env.key_off();
    EXPECT_EQ(env.current_state, dadhdsr_case_fallthrough::state::release);

    EXPECT_FLOAT_EQ(env.tick(), 0.3);
    EXPECT_FLOAT_EQ(env.tick(), 0.25);
    EXPECT_FLOAT_EQ(env.tick(), 0.2);
    EXPECT_FLOAT_EQ(env.tick(), 0.15);
}
