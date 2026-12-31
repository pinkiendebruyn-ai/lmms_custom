#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace {

constexpr double kPi = 3.14159265358979323846;

double poly_blep(double u, double dt) {
    if (u < dt) {
        const double x = u / dt;
        return x + x - x * x - 1.0;
    }
    if (u > 1.0 - dt) {
        const double x = (u - 1.0) / dt;
        return x * x + x + x + 1.0;
    }
    return 0.0;
}

double wavemorph_sample(double u, double dt, double morph_amt) {
    const double saw = (2.0 * u - 1.0) - poly_blep(u, dt);
    const double angle = morph_amt * (kPi * 0.5);
    return std::cos(angle) * std::sin(2.0 * kPi * u) + std::sin(angle) * saw;
}

int compute_delay_samples(double t_req, double t_now, double bpm, double snap, double sr) {
    const double safe_bpm = (bpm > 0.0) ? bpm : 120.0;
    const double clamped_snap = std::clamp(snap, 0.0, 1.0);
    if (clamped_snap <= 0.0) {
        return 0;
    }

    double grid_sec = (60.0 / safe_bpm) / 2.0;  // >= 0.67: 1/8
    if (clamped_snap < 0.34) {
        grid_sec = (60.0 / safe_bpm) / 8.0;     // < 0.34: 1/32
    } else if (clamped_snap < 0.67) {
        grid_sec = (60.0 / safe_bpm) / 4.0;     // 0.34..0.67: 1/16
    }

    const double t_grid = std::round(t_req / grid_sec) * grid_sec;
    const double t_snapped = t_req + clamped_snap * (t_grid - t_req);
    return std::max(0, static_cast<int>(std::llround((t_snapped - t_now) * sr)));
}

double next_prng_bipolar(uint32_t& state) {
    state = state * 1664525u + 1013904223u;
    const double norm = static_cast<double>(state >> 8) / static_cast<double>(1u << 24);
    return 2.0 * norm - 1.0;
}

void test_wavemorph_poly_blep_bounds() {
    constexpr double sr = 48000.0;
    constexpr double f0 = 4000.0;
    const double dt = std::clamp(f0 / sr, 1e-6, 0.45);

    double u = 0.0;
    double max_abs = 0.0;
    double max_step_delta = 0.0;
    double prev = wavemorph_sample(u, dt, 1.0);

    for (int i = 0; i < 4096; ++i) {
        u += dt;
        if (u >= 1.0) {
            u -= 1.0;
        }
        const double y = wavemorph_sample(u, dt, 1.0);
        assert(std::isfinite(y));
        max_abs = std::max(max_abs, std::abs(y));
        max_step_delta = std::max(max_step_delta, std::abs(y - prev));
        prev = y;
    }

    assert(max_abs <= 1.1);
    // Naive sawtooth jump across wrap is ~2.0; polyBLEP keeps step delta noticeably lower.
    assert(max_step_delta < 1.85);
}

void test_drumsynth_delay_samples_grid() {
    constexpr double sr = 48000.0;
    constexpr double bpm = 120.0;  // beat = 0.5 s; 1/32 = 0.0625 s; 1/16 = 0.125 s; 1/8 = 0.25 s

    // snap == 0.0 always triggers immediately.
    assert(compute_delay_samples(0.11, 0.05, bpm, 0.0, sr) == 0);

    // 1/32 branch (< 0.34): t_req = 0.05 -> nearest 1/32 grid = 0.0625.
    const int d_32 = compute_delay_samples(0.05, 0.0, bpm, 0.2, sr);
    const double expected_t32 = 0.05 + 0.2 * (0.0625 - 0.05);
    assert(d_32 == static_cast<int>(std::llround(expected_t32 * sr)));

    // 1/16 branch (0.34..0.67): t_req = 0.10 -> nearest 1/16 grid = 0.125.
    const int d_16 = compute_delay_samples(0.10, 0.0, bpm, 0.5, sr);
    const double expected_t16 = 0.10 + 0.5 * (0.125 - 0.10);
    assert(d_16 == static_cast<int>(std::llround(expected_t16 * sr)));

    // 1/8 branch (>= 0.67) at snap == 1.0 snaps exactly onto 0.25 s.
    const int d_8 = compute_delay_samples(0.21, 0.0, bpm, 1.0, sr);
    assert(d_8 == static_cast<int>(std::llround(0.25 * sr)));

    // Negative delta clamps safely to 0.
    assert(compute_delay_samples(0.01, 0.20, bpm, 1.0, sr) == 0);

    // Non-positive BPM falls back to 120.0 BPM.
    assert(compute_delay_samples(0.21, 0.0, 0.0, 1.0, sr) == d_8);
}

void test_pluckstring_dc_stability() {
    constexpr double sr = 48000.0;
    constexpr double f0 = 220.0;
    constexpr double pluck_amt = 0.65;
    constexpr double vel = 0.9;
    constexpr double decay = 0.996;

    const int max_n = static_cast<int>(std::ceil(sr / 20.0)) + 4;
    const int n_len = std::clamp(static_cast<int>(std::llround(sr / f0 - 0.5)), 2, max_n - 2);
    const double exc_gain = (0.15 + 0.85 * pluck_amt) * vel;
    const double alpha = 0.08 + 0.87 * pluck_amt;

    std::vector<double> noise(n_len, 0.0);
    std::vector<double> lp_buf(n_len, 0.0);
    std::vector<double> buf(n_len, 0.0);

    uint32_t rng = 0x12345678u;
    double mean = 0.0;
    for (int i = 0; i < n_len; ++i) {
        noise[i] = next_prng_bipolar(rng);
        mean += noise[i];
    }
    mean /= static_cast<double>(n_len);
    for (int i = 0; i < n_len; ++i) {
        noise[i] -= mean;
    }

    lp_buf[0] = alpha * noise[0];
    for (int i = 1; i < n_len; ++i) {
        lp_buf[i] = lp_buf[i - 1] + alpha * (noise[i] - lp_buf[i - 1]);
    }

    const int comb_offset = std::clamp(
        static_cast<int>(std::llround(static_cast<double>(n_len) * (0.5 - 0.38 * pluck_amt))),
        1,
        n_len - 1
    );
    for (int i = 0; i < n_len; ++i) {
        const double delayed = (i >= comb_offset) ? lp_buf[i - comb_offset] : 0.0;
        buf[i] = std::clamp((lp_buf[i] - 0.5 * delayed) * exc_gain, -1.0, 1.0);
    }

    int idx = 0;
    double prev_sample = 0.0;
    constexpr int total_samples = 24000;
    double tail_sum = 0.0;
    int tail_count = 0;

    for (int s = 0; s < total_samples; ++s) {
        const double curr = buf[idx];
        assert(std::isfinite(curr));
        assert(std::abs(curr) <= 1.0);

        const double y = std::clamp(decay * 0.5 * (curr + prev_sample), -1.0, 1.0);
        prev_sample = curr;
        buf[idx] = y;
        idx = (idx + 1) % n_len;

        if (s >= total_samples - 4096) {
            tail_sum += curr;
            ++tail_count;
        }
    }

    const double tail_dc = tail_sum / static_cast<double>(tail_count);
    assert(std::abs(tail_dc) < 0.01);
}

}  // namespace

int main() {
    test_wavemorph_poly_blep_bounds();
    test_drumsynth_delay_samples_grid();
    test_pluckstring_dc_stability();
    std::cout << "All synth DSP sanity tests passed.\n";
    return 0;
}
