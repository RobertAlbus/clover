// Clover Audio Framework
// Copyright (C) 2023  Rob W. Albus
// Licensed under the GPLv3. See LICENSE for details.

#include <algorithm>

#include "clover/dsp/env_adsr.hpp"

namespace clover::dsp {

env_adsr::env_adsr() = default;

void env_adsr::set(float a, float d, float s, float r) {
    attack(a);
    decay(d);
    sustain(s);
    release(r);
}

void env_adsr::set(float a, float a_gain, float d, float s, float r) {
    attack(a);
    attack_gain(a_gain);
    decay(d);
    sustain(s);
    release(r);
}

float env_adsr::attack() {
    return m_attack_samples;
}

float env_adsr::attack_gain() {
    return m_attack_gain;
}

float env_adsr::decay() {
    return m_decay_samples;
}

float env_adsr::sustain() {
    return m_sustain;
}

float env_adsr::release() {
    return m_release_samples;
}

void env_adsr::attack(float duration) {
    m_attack_samples = std::max(duration, 1.f);
    if (m_state == state::attack) {
        m_env.m_target_step = duration;
    }
}

void env_adsr::attack_gain(float a_gain) {
    m_attack_gain = a_gain;
    if (m_state == state::attack) {
        m_env.set(m_attack_gain);
    }
}

void env_adsr::decay(float duration) {
    m_decay_samples = std::max(duration, 1.f);
    if (m_state == state::decay) {
        m_env.m_target_step = duration;
    }
}

void env_adsr::sustain(float value) {
    m_sustain = value;

    if (m_state == state::decay || m_state == state::sustain) {
        m_env.m_to = value;
    }
}

void env_adsr::release(float duration) {
    m_release_samples = std::max(duration, 1.f);
    if (m_state == state::release) {
        m_env.m_target_step = duration;
    }
}

void env_adsr::key_on() {
    m_state = state::attack;
    m_env.set(0, m_attack_gain, m_attack_samples);
    m_env.tick();
}

void env_adsr::key_off() {
    if (m_state < state::release) {
        m_state = state::release;
        m_env.set(0, m_release_samples);

        // churn one tick to begin release on next sample
        m_env.tick();
    }
}

bool env_adsr::is_active() {
    return m_state >= state::attack;
}

float env_adsr::tick() {
    float signal = m_env.tick();

    switch (m_state) {
        case state::attack: {
            if (m_env.m_current_step >= m_attack_samples) {
                m_env.set(m_sustain, m_decay_samples);
                m_state = state::decay;
            }
            break;
        }
        case state::decay: {
            if (m_env.m_current_step >= m_decay_samples) {
                m_state = state::sustain;
                m_env.set(m_sustain, 0);
            }
            break;
        }
        case state::release: {
            if (m_env.m_current_step >= m_release_samples) {
                m_state = state::complete;
            }
            break;
        }
        default:
            break;
    }

    return signal;
}

dahdsr::dahdsr() = default;

void dahdsr::set(float del, float a, float h, float dec, float s, float r) {
    delay(del);
    attack(a);
    hold(h);
    decay(dec);
    sustain(s);
    release(r);
}

void dahdsr::set(float del, float a, float a_gain, float h, float dec, float s, float r) {
    delay(del);
    attack(a);
    attack_gain(a_gain);
    hold(h);
    decay(dec);
    sustain(s);
    release(r);
}

float dahdsr::delay() {
    return duration_delay;
}

float dahdsr::attack() {
    return duration_attack;
}

float dahdsr::attack_gain() {
    return gain_attack;
}

float dahdsr::hold() {
    return duration_hold;
}

float dahdsr::decay() {
    return duration_decay;
}

float dahdsr::sustain() {
    return gain_sustain;
}

float dahdsr::release() {
    return duration_release;
}

void dahdsr::delay(float duration) {
    duration_delay = std::max(duration, 0.f);
    if (current_state == state::delay) {
        env.m_target_step = duration;
    }
}

void dahdsr::attack(float duration) {
    duration_attack = std::max(duration, 0.f);
    if (current_state == state::attack) {
        env.m_target_step = duration;
    }
}

void dahdsr::attack_gain(float gain) {
    gain_attack = gain;
    if (current_state == state::attack) {
        env.set(gain_attack);
    }
}

void dahdsr::hold(float duration) {
    duration_hold = std::max(duration, 0.f);
    if (current_state == state::hold) {
        env.m_target_step = duration;
    }
}

void dahdsr::decay(float duration) {
    duration_decay = std::max(duration, 0.f);
    if (current_state == state::decay) {
        env.m_target_step = duration;
    }
}

void dahdsr::sustain(float value) {
    gain_sustain = value;

    if (current_state == state::decay || current_state == state::sustain) {
        env.m_to = value;
    }
}

void dahdsr::release(float duration) {
    duration_release = std::max(duration, 0.f);
    if (current_state == state::release) {
        env.m_target_step = duration;
    }
}

void dahdsr::key_on() {
    if (current_state < skip_retrig_until)
        return;
    if (current_state == state::release) {
        env.set(gain_sustain, duration_decay);
        current_state = state::decay;
    } else {
        current_state = state::delay;
        env.set(0, 0, duration_delay);
    }
}

void dahdsr::key_off() {
    if (current_state < state::release) {
        current_state = state::release;
        env.set(0, duration_release);

        // churn one tick to begin release on next sample
        env.tick();
    }
}

bool dahdsr::is_active() {
    return current_state < state::ready;
}

float dahdsr::tick() {
    bool advance = true;
    while (advance) {
        advance = false;

        switch (current_state) {
            case state::delay: {
                if (env.m_current_step >= duration_delay) {
                    env.set(0, gain_attack, duration_attack);
                    current_state = state::attack;
                    advance       = true;
                }
                break;
            }
            case state::attack: {
                if (env.m_current_step >= duration_attack) {
                    env.set(gain_attack, gain_attack, duration_hold);
                    current_state = state::hold;
                    advance       = true;
                }
                break;
            }
            case state::hold: {
                if (env.m_current_step >= duration_hold) {
                    env.set(gain_attack, gain_sustain, duration_decay);
                    current_state = state::decay;
                    advance       = true;
                }
                break;
            }
            case state::decay: {
                if (env.m_current_step >= duration_decay) {
                    env.set(gain_sustain, 0);
                    current_state = state::sustain;
                    advance       = true;
                }
                break;
            }
            case state::release: {
                if (env.m_current_step >= duration_release) {
                    current_state = state::ready;
                    advance       = true;
                }
                break;
            }
            default:
                break;
        }
    }

    return env.tick();
}

dadhdsr_case_fallthrough::dadhdsr_case_fallthrough() = default;

void dadhdsr_case_fallthrough::set(float del, float a, float h, float dec, float s, float r) {
    delay(del);
    attack(a);
    hold(h);
    decay(dec);
    sustain(s);
    release(r);
}

void dadhdsr_case_fallthrough::set(float del, float a, float a_gain, float h, float dec, float s, float r) {
    delay(del);
    attack(a);
    attack_gain(a_gain);
    hold(h);
    decay(dec);
    sustain(s);
    release(r);
}

float dadhdsr_case_fallthrough::delay() {
    return duration_delay;
}

float dadhdsr_case_fallthrough::attack() {
    return duration_attack;
}

float dadhdsr_case_fallthrough::attack_gain() {
    return gain_attack;
}

float dadhdsr_case_fallthrough::hold() {
    return duration_hold;
}

float dadhdsr_case_fallthrough::decay() {
    return duration_decay;
}

float dadhdsr_case_fallthrough::sustain() {
    return gain_sustain;
}

float dadhdsr_case_fallthrough::release() {
    return duration_release;
}

void dadhdsr_case_fallthrough::delay(float duration) {
    duration_delay = std::max(duration, 0.f);
    if (current_state == state::delay) {
        env.m_target_step = duration;
    }
}

void dadhdsr_case_fallthrough::attack(float duration) {
    duration_attack = std::max(duration, 0.f);
    if (current_state == state::attack) {
        env.m_target_step = duration;
    }
}

void dadhdsr_case_fallthrough::attack_gain(float gain) {
    gain_attack = gain;
    if (current_state == state::attack) {
        env.set(gain_attack);
    }
}

void dadhdsr_case_fallthrough::hold(float duration) {
    duration_hold = std::max(duration, 0.f);
    if (current_state == state::hold) {
        env.m_target_step = duration;
    }
}

void dadhdsr_case_fallthrough::decay(float duration) {
    duration_decay = std::max(duration, 0.f);
    if (current_state == state::decay) {
        env.m_target_step = duration;
    }
}

void dadhdsr_case_fallthrough::sustain(float value) {
    gain_sustain = value;

    if (current_state == state::decay || current_state == state::sustain) {
        env.m_to = value;
    }
}

void dadhdsr_case_fallthrough::release(float duration) {
    duration_release = std::max(duration, 0.f);
    if (current_state == state::release) {
        env.m_target_step = duration;
    }
}

void dadhdsr_case_fallthrough::key_on() {
    if (current_state < skip_retrig_until)
        return;
    if (current_state == state::release) {
        env.set(gain_sustain, duration_decay);
        current_state = state::decay;
    } else {
        current_state = state::delay;
        env.set(0, 0, duration_delay);
    }
}

void dadhdsr_case_fallthrough::key_off() {
    if (current_state < state::release) {
        current_state = state::release;
        env.set(0, duration_release);

        // churn one tick to begin release on next sample
        env.tick();
    }
}

bool dadhdsr_case_fallthrough::is_active() {
    return current_state < state::ready;
}

float dadhdsr_case_fallthrough::tick() {
    switch (current_state) {
        case state::delay: {
            if (env.m_current_step < duration_delay)
                break;
            env.set(0, gain_attack, duration_attack);
            current_state = state::attack;
            [[fallthrough]];
        }
        case state::attack: {
            if (env.m_current_step < duration_attack)
                break;
            env.set(gain_attack, gain_attack, duration_hold);
            current_state = state::hold;
            [[fallthrough]];
        }
        case state::hold: {
            if (env.m_current_step < duration_hold)
                break;
            env.set(gain_attack, gain_sustain, duration_decay);
            current_state = state::decay;
            [[fallthrough]];
        }
        case state::decay: {
            if (env.m_current_step < duration_decay)
                break;
            env.set(gain_sustain, 0);
            current_state = state::sustain;
            [[fallthrough]];
        }
        case state::sustain: {
            break;
        }
        case state::release: {
            if (env.m_current_step < duration_release)
                break;
            current_state = state::ready;
            [[fallthrough]];
        }
        case state::ready:
        default: {
            break;
        }
    }

    return env.tick();
}

}  // namespace clover::dsp
