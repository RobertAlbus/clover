#pragma once

// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include "clover/dsp/env_linear.hpp"

namespace clover::dsp {

struct env_adsr {
    enum struct state {
        init,
        complete,
        attack,
        decay,
        sustain,
        release,
    };

    float m_attack_samples  = 0;
    float m_attack_gain     = 1;
    float m_sustain         = 0;
    float m_decay_samples   = 0;
    float m_release_samples = 0;
    float m_elapsed_samples = 1;

    state m_state = state::init;
    env_linear m_env;

    env_adsr();

    void set(float a, float d, float s, float r);
    void set(float a, float a_gain, float d, float s, float r);
    float attack();
    float attack_gain();
    float decay();
    float sustain();
    float release();

    void attack(float duration);
    void attack_gain(float duration);
    void decay(float duration);
    void sustain(float value);
    void release(float duration);

    void key_on();
    void key_off();

    bool is_active();

    float tick();
};

struct dahdsr {
    enum struct state {
        delay,
        attack,
        hold,
        decay,
        sustain,
        release,
        ready,
    };

    // configuration
    float duration_delay   = 0;
    float duration_attack  = 0;
    float duration_hold    = 0;
    float duration_decay   = 0;
    float duration_release = 0;

    float gain_attack  = 1;
    float gain_sustain = 1;

    state skip_retrig_until = state::ready;
    state current_state     = state::ready;

    // state
    float m_elapsed_samples = 1;
    clover::dsp::env_linear env;

    dahdsr();

    void set(float del, float a, float h, float dec, float s, float r);
    void set(float del, float a, float a_gain, float h, float dec, float s, float r);

    float delay();
    float attack();
    float attack_gain();
    float hold();
    float decay();
    float sustain();
    float release();

    void delay(float duration);
    void attack(float duration);
    void attack_gain(float gain);
    void hold(float duration);
    void decay(float duration);
    void sustain(float value);
    void release(float duration);

    void key_on();
    void key_off();

    bool is_active();

    float tick();
};

struct dadhdsr_case_fallthrough {
    enum struct state {
        delay,
        attack,
        hold,
        decay,
        sustain,
        release,
        ready,
    };

    // configuration
    float duration_delay   = 0;
    float duration_attack  = 0;
    float duration_hold    = 0;
    float duration_decay   = 0;
    float duration_release = 0;

    float gain_attack  = 1;
    float gain_sustain = 1;

    state skip_retrig_until = state::ready;
    state current_state     = state::ready;

    // state
    float m_elapsed_samples = 1;
    clover::dsp::env_linear env;

    dadhdsr_case_fallthrough();

    void set(float del, float a, float h, float dec, float s, float r);
    void set(float del, float a, float a_gain, float h, float dec, float s, float r);

    float delay();
    float attack();
    float attack_gain();
    float hold();
    float decay();
    float sustain();
    float release();

    void delay(float duration);
    void attack(float duration);
    void attack_gain(float gain);
    void hold(float duration);
    void decay(float duration);
    void sustain(float value);
    void release(float duration);

    void key_on();
    void key_off();

    bool is_active();

    float tick();
};
}  // namespace clover::dsp