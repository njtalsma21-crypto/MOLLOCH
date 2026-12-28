/* the engine alone, for listening and measuring: live PACK EVENTS OUT.f32 ; events: "bpm end", then "n t on note vel", "k t name value" */
#include "../dsp/band.h"
#include <cstdio>
#include <string>
#include <map>
#include <chrono>
using namespace ml;
int main(int c, char **a)
{
    static Tank tank; { auto all = [](const std::string &n) { std::vector<char> v; if (FILE *h = fopen(n.c_str(), "rb")) { char q[65536]; size_t k; while ((k = fread(q, 1, sizeof q, h)) > 0) v.insert(v.end(), q, q + k); fclose(h); } return v; }; const auto d = all(std::string(a[1]) + "/bank.bin"), p = all(std::string(a[1]) + "/strokes.s16"); if (!tank.parse(d.data(), d.size())) return 1; tank.pcm.assign((size_t)tank.total + 64, 0); std::memcpy(tank.pcm.data(), p.data(), std::min(p.size(), (size_t)tank.total * 2)); tank.ready = true; }      /* DIR: bank.bin and the ogg as 16 bit (ffmpeg -i strokes.ogg -f s16le strokes.s16) */
    static Band b; b.prepare(&tank); FILE *e = fopen(a[2], "r"); double end; if (!e || fscanf(e, "%lf %lf", &b.bpm, &end) != 2) return 1; struct Ev { double t; int k; int on, note; float v; std::string n; }; std::vector<Ev> ev; char k[8];
    while (fscanf(e, "%7s", k) == 1) { Ev x {}; if (k[0] == 'n') { if (fscanf(e, "%lf %d %d %f", &x.t, &x.on, &x.note, &x.v) != 4) break; } else { char nm[32]; if (fscanf(e, "%lf %31s %f", &x.t, nm, &x.v) != 3) break; x.k = 1; x.n = nm; } ev.push_back(x); }
    std::stable_sort(ev.begin(), ev.end(), [](const Ev &p, const Ev &q) { return p.t < q.t; }); std::map<std::string, float *> f { { "tone", &b.k.tone }, { "decay", &b.k.decay }, { "fret", &b.k.fret }, { "noise", &b.k.noise }, { "human", &b.k.human }, { "swing", &b.k.swing }, { "comp", &b.k.comp }, { "drive", &b.k.drive }, { "gain", &b.k.gain }, { "bass", &b.k.bass }, { "mid", &b.k.mid }, { "treble", &b.k.treble }, { "chorus", &b.k.chorus }, { "delay", &b.k.delay }, { "hall", &b.k.hall }, { "wheel", &b.wheel } };
    FILE *o = fopen(a[3], "wb"); size_t i = 0; const long long N = (long long)(end * SR); const auto t0 = std::chrono::steady_clock::now();
    for (long long n = 0; n < N; n += Q) { while (i < ev.size() && ev[i].t * SR <= (double)n) { auto &x = ev[i++]; if (x.k == 0) { if (x.on) b.on(x.note, x.v, 1); else b.off(x.note); } else if (f.count(x.n)) *f[x.n] = x.v; else if (x.n == "pattern") b.k.pattern = x.v > .5f; else if (x.n == "slot") b.k.slot[0] = (int)x.v, b.k.slotNow = 0; else if (x.n == "shape") b.k.shape = (int)x.v; else if (x.n == "solo") b.k.solo = x.v > .5f; else if (x.n == "twice") b.k.twice = x.v > .5f; else if (x.n == "spread") b.k.spread = x.v > .5f; else if (x.n == "pickup") b.k.pickup = (int)x.v; } b.knobs(); float L[Q], R[Q]; b.render(L, R); for (int j = 0; j < Q; j++) { fwrite(&L[j], 4, 1, o); fwrite(&R[j], 4, 1, o); } }
    fclose(o); const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); fprintf(stderr, "cpu %.1f %%\n", 100 * s / end); return 0;
}
