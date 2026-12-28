// play BANK S16 SCORE OUT.f32 : lines "t on n v" "t off n" "t set name value"
#include "../../dsp/band.h"
#include <cstdio>
#include <memory>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
using namespace ml; static Tank tank;
int main(int, char **a)
{
    { std::ifstream f(a[1], std::ios::binary); std::vector<char> d((std::istreambuf_iterator<char>(f)), {}); if (!tank.parse(d.data(), d.size())) return 2; FILE *g = fopen(a[2], "rb"); tank.pcm.resize((size_t)tank.total + 4096); if (fread(tank.pcm.data(), 2, tank.pcm.size(), g) < 1) return 2; fclose(g); tank.ready = true; }
    auto b = std::make_unique<Band>(); b->prepare(&tank); b->k.hall = 0; std::map<std::string, float *> K { { "drive", &b->k.drive }, { "gain", &b->k.gain }, { "hall", &b->k.hall }, { "delay", &b->k.delay }, { "tone", &b->k.tone }, { "vib", &b->k.vib }, { "human", &b->k.human }, { "noise", &b->k.noise }, { "decay", &b->k.decay }, { "bass", &b->k.bass }, { "mid", &b->k.mid }, { "treble", &b->k.treble }, { "rate", &b->k.swayRate }, { "beats", &b->k.swayBeats }, { "wheel", &b->wheel }, { "fret", &b->k.fret }

        , { "repeats", &b->k.repeats }, { "echo", &b->k.echoBeats }, { "long", &b->k.plate }

    };
    std::ifstream s(a[3]); std::string line; struct E { double t; std::string w, x; float v; }; std::vector<E> e; double end = 0; while (std::getline(s, line)) { std::istringstream q(line); E z; z.v = 0; if (!(q >> z.t >> z.w)) continue; if (z.w != "end") q >> z.x; q >> z.v; end = std::max(end, z.t); e.push_back(z); } std::stable_sort(e.begin(), e.end(), [](auto &p, auto &q) { return p.t < q.t; });
    FILE *o = fopen(a[4], "wb"); size_t i = 0; for (long long n = 0; n * Q < end * SR; n++) { while (i < e.size() && e[i].t * SR <= (double)n * Q) { auto &z = e[i++]; if (z.w == "on") b->on(std::stoi(z.x), z.v, 1); else if (z.w == "off") b->off(std::stoi(z.x)); else if (z.w == "set") { if (z.x == "bpm") b->bpm = z.v; else if (z.x == "solo") b->k.solo = z.v > 0; else if (z.x == "slide") b->k.slide = z.v > 0; else if (z.x == "spread") b->k.spread = z.v > 0; else if (z.x == "press") b->press = z.v; else if (z.x == "pick") b->pickAs((int)z.v); else if (z.x == "neck") b->pickAs(z.v > 0 ? NECK : BRIDGE); else if (z.x == "mute") b->playAs(z.v > 0 ? MUTE : OPEN); else if (K.count(z.x)) *K[z.x] = z.v; else return 3; } }
        float L[Q], R[Q]; b->knobs(); b->render(L, R); for (int j = 0; j < Q; j++) { fwrite(&L[j], 4, 1, o); fwrite(&R[j], 4, 1, o); } }
    fclose(o); return 0;
}
