/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (MOLLOCH) */
/* What stands between the guitar and the ear: the tone knob, compressor and overdrive in front, the amp with its speaker, chorus, delay and room behind it. */
#pragma once
#include "voice.h"
namespace ml {
/* 4 x oversampling for everything that distorts */
struct Over { Biq up[2], dn[2]; void prepare() { for (int i = 0; i < 2; i++) { up[i].set(Biq::LOW, 17000, i ? 1.3 : .54, 0, SR * 4); dn[i].set(Biq::LOW, 17000, i ? 1.3 : .54, 0, SR * 4); up[i].clear(); dn[i].clear(); } }
    template <class F> float run(float x, F f) { float o = 0; for (int k = 0; k < 4; k++) { float u = k == 0 ? x * 4 : 0; for (auto &b : up) u = b.p(u); u = f(u); for (auto &b : dn) u = b.p(u); if (k == 3) o = u; } return o; } };
struct Front {      /* one guitar's way to the amp */
    LP1 cut; Biq hump; float tone = 1, env = 0; Over od; Biq lo, dc, top;
    void prepare() { cut.z = 0; hump.clear(); env = 0; od.prepare(); lo.set(Biq::HIGH, 260, .6); lo.clear(); dc.set(Biq::HIGH, 25, .7); dc.clear(); top.set(Biq::LOW, 5200, .7); top.clear(); knob(1); }
    void knob(float t) { tone = t; cut.f(260 * std::pow(40., t)); hump.set(Biq::BELL, 700, 1.2, 4.5 * std::max(0.f, 1 - t * 1.6f)); }
    float p(float x, float comp, float drive)
    {
        if (tone < .995f) x = hump.p(cut.p(x));
        const float a = std::fabs(x); env += (a - env) * (a > env ? .0045f : .00016f);
        if (comp > .003f) { const float th = .16f * std::pow(.10f, comp), s = .72f * std::min(1.f, comp * 1.6f); if (env > th) x *= std::pow(env / th, -s); x *= std::pow(std::max(1.f, .8f / th), .94f * s); }      /* a full chord stays as loud, what's softer comes up */
        if (drive > .003f) { const float g = 1.5f + 34 * drive * drive, m = std::min(1.f, drive * 5); const float b = lo.p(x); float y = od.run(b * g, [](float u) { u += .22f; return (u / std::sqrt(1 + u * u)) - .21485f; }); y = top.p(dc.p(y)) * (.30f - .10f * drive) + (x - b) * .85f; x += (y - x) * m; }
        return x;
    }
};
struct Amp {
    Biq hp, dc, cab[7], eq[3]; Over ov; float drive = .381f, make = 2.75f, sag = 0, g0 = .381f, m0 = 2.75f;
    void box(float var)      /* no two speakers are the same */
    {
        cab[0].set(Biq::HIGH, 40, .8); cab[1].set(Biq::BELL, 117.2 * var, .8, -7.57); cab[2].set(Biq::BELL, 448.2 * var, .7, -7.38); cab[3].set(Biq::BELL, 1307 * var, .8, -8.6); cab[4].set(Biq::LOW, 5000 * var, .61); cab[5].set(Biq::LOW, 6250 * var, .6); cab[6].set(Biq::HIGHSHELF, 7500, .7, -5);
    }
    void prepare(float var)
    {
        hp.set(Biq::HIGH, 38, .7); dc.set(Biq::HIGH, 30, .7); ov.prepare(); sag = 0; box(var); for (auto &b : cab) b.clear(); for (auto &b : eq) b.clear(); hp.clear(); dc.clear(); stack(.5f, .5f, .5f); drive = g0; make = m0;
    }
    void stack(float b, float m, float t) { eq[0].set(Biq::LOWSHELF, 150, .7, 18 * (b - .5f)); eq[1].set(Biq::BELL, 720, .6, 16 * (m - .5f)); eq[2].set(Biq::HIGHSHELF, 1900, .7, 20 * (t - .5f)); }
    void gain(float k) { const float d = .118f * std::pow(130.f, k - .2f); g0 = 3.2f * std::max(.03f, d); m0 = 3.3f * std::pow(d / .118f, d > .118f ? -.70f : -.97f) * (k > .6f ? 1 + 1.25f * std::pow((k - .6f) / .4f, 1.5f) : 1.f); }      /* .2: the clean tone of the examples */
    float p(float x)
    {
        drive += (g0 - drive) * .0006f; make += (m0 - make) * .0006f; x = hp.p(x) * drive; const float e = std::fabs(x); sag += (e - sag) * (e > sag ? .002f : .00012f); x /= 1 + .035f * sag + .20f * std::max(0.f, sag - .5f);
        float o = dc.p(ov.run(x, [](float u) { const float y = std::tanh(u + .18f) - .17808f; return y - .08f * y * y * y; })); for (auto &b : cab) o = b.p(o); for (auto &b : eq) o = b.p(o); return o * make;
    }
};
/* the tremolo, as in NACHTEULE: the sound sways between left and right, or (mono) swells and fades as in an old amp. It sits behind the amp and before delay and hall, so the room stands still while the guitar sways. Depth 0 lets everything through untouched */
struct Sway {
    double ph = 0; float w = 0, rate = 1, depth = 0, to = 0, mono = 0, monoTo = 0, k = .01f; int wave = 3;
    void prepare() { ph = 0; w = 0; depth = 0; mono = monoTo; }
    void set(float hz, float d, int shape, bool m) { rate = std::min(20.f, std::max(.02f, hz)); to = d; wave = shape; monoTo = m ? 1.f : 0.f; k = (float)std::min(1., 2 * PI * std::max(60., rate * 4.) / SR); }
    float at() const { return w; }
    void run(float &l, float &r)
    {
        mono = depth < 1e-4f ? monoTo : mono + (monoTo - mono) * .0012f; depth += (to - depth) * .0012f; if (depth < 1e-4f && to <= 0) { depth = 0; ph = 0; w = 0; return; }      /* the wheel comes up: it always begins in the middle */
        ph += rate / SR; ph -= std::floor(ph); const float x = wave == 0 ? (ph < .5 ? 1.f : -1.f) : wave == 1 ? (float)(2 * ph - 1) : wave == 2 ? (float)(ph < .25 ? 4 * ph : ph < .75 ? 2 - 4 * ph : 4 * ph - 4) : (float)std::sin(2 * PI * ph); w += (x - w) * k;
        const float a = (1 + depth * w) * .785398f, gl = 1.414214f * std::cos(a), gr = 1.414214f * std::sin(a), m = 1 - depth * (.5f + .5f * w) * .92f; l *= gl * (1 - mono) + m * mono; r *= gr * (1 - mono) + m * mono;
    }
};
/* what the room does with it. The delay as in a rack of the eighties: dark, every echo darker, the clock wavers a little, on both sides alike. The plate: 23 ms of nothing, then a wash that melts; its lines sway slowly, so nothing rings on one note.
 * Nothing moves from side to side by itself. */
struct Behind {
    static constexpr int ND = 1 << 18, NL = 8, M = 1 << 13; std::vector<float> d[2]; int w = 0; double lfo = 0, time = 24000, timeTo = 24000; LP1 dark[2]; Biq thin[2]; float delay = 0, rep = .5f, hall = 0;
    std::vector<float> t[NL], pre, ap[2][4]; int tw = 0, pi = 0, ai[4] = {}; LP1 damp[NL]; Biq low[2]; float g[NL] = {}, dec = -1; double sway[NL] = {}; int still = 1 << 20;
    static int len(int k) { static const int n[NL] = { 1931, 2389, 2843, 3329, 3907, 4483, 5189, 5987 }; return n[k]; } static int al(int k) { static const int n[4] = { 223, 367, 547, 811 }; return n[k]; }
    void prepare()
    {
        for (int k = 0; k < 2; k++) { d[k].assign(ND, 0.f); dark[k].f(2100); dark[k].z = 0; thin[k].set(Biq::HIGH, 130, .7); thin[k].clear(); low[k].set(Biq::HIGH, 150, .7); low[k].clear(); for (int q = 0; q < 4; q++) ap[k][q].assign((size_t)(al(q) + k * 18), 0.f); }
        for (int k = 0; k < NL; k++) { t[k].assign(M, 0.f); damp[k].f(3300); damp[k].z = 0; sway[k] = k * .785; } pre.assign((size_t)(.023 * SR), 0.f); std::fill(ai, ai + 4, 0); w = tw = pi = 0; lfo = 0; time = timeTo; dec = -1; delay = hall = 0; still = 1 << 20; plate(.4f);
    }
    void plate(float x) { if (std::fabs(x - dec) < .002f) return; dec = x; const double t60 = .7 * std::pow(26., x); for (int k = 0; k < NL; k++) g[k] = (float)std::pow(10, -3. * len(k) / (t60 * SR)); }      /* .7 to 18 seconds */
    void echo(double seconds) { timeTo = std::min((double)ND - 4096, std::max(480., seconds * SR)); }
    /* de, ha: how much of each is heard; re: how much of every echo comes back */
    void run(float &l, float &r, float de, float re, float ha)
    {
        delay += (de - delay) * .0008f; hall += (ha - hall) * .0008f; rep += (re - rep) * .0008f; w = (w + 1) & (ND - 1);
        if (delay > .001f) {
            if (std::fabs(timeTo - time) > .5) time += (timeTo - time) * .00012; lfo += 2 * PI * .43 / SR; if (lfo > 2 * PI) lfo -= 2 * PI; const double p = w - time - 34 * std::sin(lfo); const int n = (int)std::floor(p); const float f = (float)(p - n); float x[2];
            for (int k = 0; k < 2; k++) x[k] = d[k][(size_t)(n & (ND - 1))] * (1 - f) + d[k][(size_t)((n + 1) & (ND - 1))] * f; const float fb = .92f * rep; auto tape = [](float u) { return u / std::sqrt(1 + .35f * u * u); };
            d[0][(size_t)w] = thin[0].p(dark[0].p(tape(l + x[0] * fb))); d[1][(size_t)w] = thin[1].p(dark[1].p(tape(r + x[1] * fb))); const float q = delay * (.35f + .75f * delay); l += x[0] * q; r += x[1] * q;
        } else d[0][(size_t)w] = d[1][(size_t)w] = 0;
        if (hall > .001f) {
            const float x = pre[(size_t)pi]; pre[(size_t)pi] = .5f * (l + r); if (++pi >= (int)pre.size()) pi = 0; float y[2]; for (int k = 0; k < 2; k++) { y[k] = low[k].p(x); for (int q = 0; q < 4; q++) { auto &a = ap[k][q]; const size_t at = (size_t)((ai[q]) % (int)a.size()); const float b = a[at], o = b - .64f * y[k]; a[at] = y[k] + .64f * o; y[k] = o; } } for (int q = 0; q < 4; q++) ai[q] = (ai[q] + 1) % ((al(q)) * (al(q) + 18));
            tw = (tw + 1) & (M - 1); float o[NL], s = 0; static const double rate[NL] = { .11, .17, .23, .13, .29, .19, .31, .37 };
            for (int k = 0; k < NL; k++) { if ((tw & 15) == 0) { sway[k] += 16 * 2 * PI * rate[k] / SR; if (sway[k] > 2 * PI) sway[k] -= 2 * PI; at[k] = (float)(len(k) + 11 * std::sin(sway[k])); } far[k] += (at[k] - far[k]) * .004f; const float p = (float)tw - far[k]; const int n = (int)std::floor(p); const float f = p - (float)n; o[k] = damp[k].p(t[k][(size_t)(n & (M - 1))] * (1 - f) + t[k][(size_t)((n + 1) & (M - 1))] * f) * g[k]; s += o[k]; }
            s *= .25f; for (int k = 0; k < NL; k++) t[k][(size_t)tw] = y[k & 1] * .34f + o[k] - s;
            const float q = hall * (.45f + 1.05f * hall) * lift; l += (o[0] + o[2] - o[4] + o[6] * .8f + o[7] * .6f) * q; r += (o[1] + o[3] - o[5] + o[7] * .8f + o[6] * .6f) * q;
        }
    }
    float at[NL] = { 1931, 2389, 2843, 3329, 3907, 4483, 5189, 5987 }, far[NL] = { 1931, 2389, 2843, 3329, 3907, 4483, 5189, 5987 }, lift = 1.35f;
    /* is there still something in the room? */
    float left() const { float a = 0; if (hall > .001f) for (int k = 0; k < NL; k++) for (int i = 0; i < M; i += 97) a = std::max(a, std::fabs(t[k][(size_t)i])); if (delay > .001f) for (int i = 0; i < ND; i += 211) a = std::max(a, std::fabs(d[0][(size_t)i])); return a; }
};
}
