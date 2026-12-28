/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (MOLLOCH) */
/* The engine without JUCE: engine_test BANK.bin STROKES.s16 [out.wav]. Tuning, the low keys, the tremolo, chords, the end of a note. */
#include "../dsp/band.h"
#include "../dsp/patterns.h"
#include <cstdio>
#include <memory>
using namespace ml;
static int bad = 0; static void ok(bool a, const char *what) { printf("%s %s\n", a ? "  ok  " : "FAILED", what); bad += !a; }
struct Out { std::vector<float> l, r; };
static Tank tank;
struct Play { std::unique_ptr<Band> b = std::make_unique<Band>(); Out o; Play() { b->prepare(&tank); b->k.hall = 0; b->k.human = 0; b->k.noise = 0; }
    void run(double s) { for (int n = (int)(s * SR / Q); n-- > 0;) { float L[Q], R[Q]; b->knobs(); b->render(L, R); o.l.insert(o.l.end(), L, L + Q); o.r.insert(o.r.end(), R, R + Q); } } };
static double rms(const std::vector<float> &x, double a, double b) { double e = 0; const size_t i = (size_t)(a * SR), j = std::min(x.size(), (size_t)(b * SR)); for (size_t k = i; k < j; k++) e += (double)x[k] * x[k]; return std::sqrt(e / std::max<size_t>(1, j - i)); }
/* the pitch: the period near where it should be, over many periods */
static double cents(const std::vector<float> &x, double at, double note)
{
    const double P = SR / hz(note); const int m = std::min(10, std::max(1, (int)(2400 / P))) /* more, and 60 cents are a whole period */, W = 9600; const size_t s = (size_t)(at * SR); double best = -1, lag = 0; auto c = [&](double d) { double q = 0, e = 1e-20, f = 1e-20; for (int i = 0; i < W; i++) { const double p = (double)s + i + d; const size_t k = (size_t)p; const double fr = p - (double)k, y = x[k] * (1 - fr) + x[k + 1] * fr, z = x[s + (size_t)i]; q += y * z; e += y * y; f += z * z; } return q / std::sqrt(e * f); };
    for (double t = -60; t <= 60; t += 2) { const double d = m * P * std::pow(2., -t / 1200), q = c(d); if (q > best) { best = q; lag = t; } } for (double t = lag - 2, z = lag; t <= z + 2; t += .25) { const double q = c(m * P * std::pow(2., -t / 1200)); if (q > best) { best = q; lag = t; } } return best > .6 ? lag : 999;
}
int main(int n, char **a)
{
    if (n < 3) return 2; { FILE *f = fopen(a[1], "rb"); std::vector<char> d(1 << 20); d.resize(fread(d.data(), 1, d.size(), f)); fclose(f); if (!tank.parse(d.data(), d.size())) return 2; f = fopen(a[2], "rb"); tank.pcm.resize((size_t)tank.total + 4096); const size_t got = fread(tank.pcm.data(), 2, tank.pcm.size(), f); fclose(f); if (got + 8192 < (size_t)tank.total) return 2; tank.ready = true; }
    { double worst = 0; int at = 0, silent = 0; for (int p = OPENS[0]; p <= TOP; p++) { Play x; x.b->on(p, .8f, 1); x.run(1.0); const double c = cents(x.o.l, .45, p); if (c > 900) silent++; else if (std::fabs(c) > std::fabs(worst)) { worst = c; at = p; } } printf("       worst %.1f cents at %d, no pitch: %d\n", worst, at, silent); ok(silent == 0 && std::fabs(worst) < 16, "every key from the low C to the 22nd fret sounds in tune"); }
    { bool quiet = true; for (int p : { 19, 20, 21, 22, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33 }) { Play x; x.b->on(p, .9f, 1); x.run(.3); x.b->off(p); x.run(.2); quiet &= rms(x.o.l, 0, .5) < 1e-5; } ok(quiet, "the switches below the low C make no sound of their own"); }
    { Play x; x.b->on(OPENS[0], .9f, 1); x.run(.5); ok(rms(x.o.l, .1, .5) > 1e-3 && !x.b->pattern(), "the low C is a string, not a switch"); }
    { Play x; x.b->on(48, .8f, 1); x.run(.2); x.b->on(K_NECK, 1, 1); x.run(.05); x.b->off(K_NECK); const bool stays = x.b->g[0].now(x.b->key[48].str).pick == BRIDGE; x.b->on(60, .8f, 1); x.run(.1); const bool neu = x.b->g[0].now(x.b->key[60].str).pick == NECK && x.b->lampPick == NECK; x.b->on(K_BRIDGE, 1, 1); x.b->on(55, .8f, 1); x.run(.1); ok(stays && neu && x.b->g[0].now(x.b->key[55].str).pick == BRIDGE, "D0 and D#0 switch the pickup; what still rings keeps its own"); }
    /* the tremolo */
    auto chord = [](Play &x) { for (int p : { 36, 43, 48, 52, 55 }) x.b->on(p, .8f, 1); };
    { Play x; chord(x); x.run(2); ok(x.o.l == x.o.r, "wheel down: left and right are the same, sample for sample"); }
    { Play x, y; chord(x); chord(y); x.b->k.swayDepth = 1; x.b->k.swayMono = false; x.b->k.swayRate = y.b->k.swayRate = 2; x.run(3); y.run(3); int turns = 0, side = 0; double most = 0, sum = 0; for (double t = .5; t < 2.98; t += .02) { const double l = rms(x.o.l, t, t + .02), r = rms(x.o.r, t, t + .02), d = 20 * std::log10((l + 1e-9) / (r + 1e-9)); most = std::max(most, std::fabs(d)); const int s = d > 3 ? 1 : d < -3 ? -1 : side; if (s != side) { turns += side != 0; side = s; } const double u = rms(y.o.l, t, t + .02); sum = std::max(sum, std::fabs(10 * std::log10((l * l + r * r) / (2 * u * u)))); }
        printf("       %d turns in 2.5 s at 2 Hz, up to %.0f dB apart, loudness changes %.1f dB\n", turns, most, sum); ok(turns >= 9 && turns <= 10 && most > 20 && sum < .6, "DEPTH up, MONO off: it sways from side to side in time, always as loud"); }
    { Play x, y; chord(x); chord(y); x.b->k.swayDepth = 1; x.b->k.swayMono = true; x.b->k.swayRate = 3; x.run(3); y.run(3); double lo = 0, hi = -99; for (double t = .5; t < 2.98; t += .02) { const double d = 20 * std::log10(rms(x.o.l, t, t + .02) / rms(y.o.l, t, t + .02)); lo = std::min(lo, d); hi = std::max(hi, d); } printf("       %.1f to %.1f dB\n", lo, hi); ok(x.o.l == x.o.r && lo < -12 && hi < .3 && hi > -1.5, "MONO: the loudness swells and fades, nothing moves"); }
    { Play x; chord(x); x.b->k.swayDepth = 1; x.b->k.swayMono = false; x.run(1.03); x.b->k.swayDepth = 0; x.run(1.5); double d = 0, j = 0; for (size_t i = (size_t)(2 * SR); i < x.o.l.size(); i++) d = std::max(d, (double)std::fabs(x.o.l[i] - x.o.r[i])); Play y; chord(y); y.run(2.53); for (size_t i = (size_t)(1.0 * SR) + 3; i < (size_t)(1.6 * SR); i++) j = std::max(j, std::fabs((double)x.o.l[i] - 2 * x.o.l[i - 1] + x.o.l[i - 2]) - 3 * std::fabs((double)y.o.l[i] - 2 * y.o.l[i - 1] + y.o.l[i - 2])); ok(d == 0, "wheel back down: in the middle again"); printf("       roughest step %.5f\n", j); ok(j < .01, "without a click"); }
    { Play x; x.b->k.swayBeats = 1; x.b->bpm = 90; x.b->wheel = 1; x.run(.1); ok(std::fabs(x.b->sway.rate - 1.5f) < 1e-4, "in time with the song: a beat at 90 bpm is 1.5 Hz"); }
    { Play x; x.b->on(60, .8f, 1); x.b->press = 1; x.run(1.5); Play y; y.b->on(60, .8f, 1); y.b->wheel = 1; y.run(1.5); ok(x.b->g[0].vd > .2f && y.b->g[0].vd > .2f, "the pressure of the key and the wheel both shake the finger"); }
    { Play x; int c[8] = { 36, 43, 48, 52, 55, 60, 64, 67 }; for (int p : c) x.b->on(p, .8f, 1); x.run(2); int on = 0; for (int p : c) on += x.b->key[p].str >= 0 && x.b->g[0].now(x.b->key[p].str).on; ok(on == 8, "eight keys, eight notes"); for (int p : c) x.b->off(p); x.run(1.5); ok(rms(x.o.l, 3.2, 3.5) < 1e-4, "let go: silence"); }
    { Play x; x.b->on(38, .8f, 1); x.run(12); double was = 1e9; bool falls = true; for (double t = 1; t < 11; t += 1) { const double e = rms(x.o.l, t, t + 1); falls &= e < was * 1.12; was = e; } const double end = 20 * std::log10(rms(x.o.l, 10, 11) / rms(x.o.l, 1, 2)); printf("       after 10 s: %.0f dB\n", end); ok(falls && end > -45, "a low note rings on and dies away evenly"); }
    { Play x; Rng r; r.s = 7; x.b->k.hall = .6f; x.b->k.delay = .5f; x.b->k.drive = .4f; bool fine = true; for (int i = 0; i < 900; i++) { const int p = 19 + (int)(r.u() * 66); if (r.u() < .6f) x.b->on(p, .2f + .8f * r.u(), 1); else x.b->off(p); x.b->wheel = r.u(); x.b->press = r.u(); x.b->wheelBend(r.b()); x.b->k.swayMono = r.u() < .5f; x.b->k.swayWave = (int)(r.u() * 4); x.run(.02); } float top = 0; for (auto *v : { &x.o.l, &x.o.r }) for (float q : *v) { fine &= std::isfinite(q); top = std::max(top, std::fabs(q)); } printf("       loudest %.2f\n", top); ok(fine && top < 8, "wild playing: every number stays a number"); }
    if (n > 3) { Play x; x.b->k.hall = .55f; x.b->k.delay = .4f; x.b->k.human = .5f; for (int p : { 36, 43, 48, 51, 55 }) { x.b->on(p, .7f, 1); x.run(.05); } x.run(3); for (int p : { 36, 43, 48, 51, 55 }) x.b->off(p); x.run(1); FILE *f = fopen(a[3], "wb"); for (size_t i = 0; i < x.o.l.size(); i++) { fwrite(&x.o.l[i], 4, 1, f); fwrite(&x.o.r[i], 4, 1, f); } fclose(f); }
    printf(bad ? "%d FAILED\n" : "all good\n", bad); return bad != 0;
}
