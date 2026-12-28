/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (MOLLOCH) */
/* The strumming hand. Two bars of sixteenths each, all written for this plugin.
 *   0-5  the chord's notes from the lowest up, open        a-f  the same, palm muted        A-F  as flageolets
 *   v ^  a strum down / up                                 m w  the same, palm muted        x    a dead stroke over all strings
 *   |    the hand stops the strings                        .    nothing new, what sounds rings on
 * second line: how strong, 1-9 (a dot: 6) */
#pragma once
namespace ml {
struct Pattern { const char *name, *play, *force; };
inline const Pattern PATTERNS[] = {
    { "NIGHT DRIVE",   "a.b.c.b.a.b.d.b.a.b.c.b.e.d.c.b.", "9.5.7.5.8.5.8.5.9.5.7.5.8.6.7.5." },
    { "GLASS LADDER",  "0..1..2..3..4..30..1..2..4..3.2.", "8..6..6..7..8..68..6..6..8..7.6." },
    { "LATE CHECKOUT", "a..a..1.a..a.2..a..a..3.a..2.1..", "9..6..8.8..6.8..9..6..8.8..7.7.." },
    { "CORNER SHOP",   "x.v.x^.^x.v.x^.^x.v.x^.^x.v^x^x^", "5.8.4634.58.463458.46345.8457463" },
    { "SUNROOF",       "v..^.^v.v..^.^v^v..^.^v.v.^.v^v^", "9..5.67.8..5.6759..5.67.8.6.7565" },
    { "RUBBER BAND",   "aabacabaaabadabaaabacabaeadacaba", "95648565954685659564856585746565" },
    { "WET ASPHALT",   "0.1.2.1.3.2.1.2.0.1.2.1.4.3.2.1.", "8.5.6.5.7.5.5.5.8.5.6.5.8.6.5.5." },
    { "TWO TICKETS",   "a.a.v.a.a.v.a.v.a.a.v.a.a.v.v...", "9.6.8.6.7.8.6.7.9.6.8.6.7.8.8..." },
    { "ELEVATOR",      "A...B...C...D...E...D...C...B...", "8...7...7...8...8...7...7...7..." },
    { "PARKING DECK",  "m.m.m.m.m.m.m.v.m.m.m.m.m.m.v.^.", "9.6.7.6.8.6.7.9.9.6.7.6.8.6.9.6." },
    { "SLOW NEON",     "0.......2...1...3.......4...2...", "8.......6...5...7.......7...5..." },
    { "KARAOKE",       "v...v.^..^v.^.^.v...v.^..^v.^.v.", "9...7.6..67.5.6.9...7.6..67.5.8." },
    { "CIGARETTE BREAK","a.bca.bca.bca.bda.bca.bca.bce.dc", "9.569.568.568.579.569.568.568.76" },
    { "HARD SHOULDER", "v.|.x.v.|.xxv.|.v.|.x.v.|.x^v.|.", "9.5.5.8.5.459.5.9.5.5.8.5.468.5." },
    { "MIRROR BALL",   "0.2.1.3.2.4.3.2.0.2.1.3.2.4.5.3.", "8.6.6.7.6.8.6.5.8.6.6.7.6.8.8.6." },
    { "LAST TRAIN",    "a.a.a.a.a.a.b.c.a.a.a.a.d.c.b.a.", "9.6.8.6.9.6.8.8.9.6.8.6.9.7.7.6." } };
constexpr int NPAT = 16, STEPS = 32;
/* ELEVATOR is made of harmonics, and those are not finished yet (Band::ready): it keeps its number for old projects, is in no list, and WET ASPHALT plays in its place */
constexpr int HIDDEN = 8;
inline int patternFor(int i) { i = i < 0 ? 0 : i >= NPAT ? NPAT - 1 : i; return i == HIDDEN ? 6 : i; }
struct Shape { const char *name; int n, at[6]; };      /* what one single key becomes */
inline const Shape SHAPES[] = { { "AS PLAYED", 1, { 0 } }, { "POWER", 3, { 0, 7, 12 } }, { "MAJOR", 5, { 0, 7, 12, 16, 19 } }, { "MINOR", 5, { 0, 7, 12, 15, 19 } }, { "SUS 2", 5, { 0, 7, 12, 14, 19 } }, { "ADD 9", 5, { 0, 7, 14, 16, 19 } }, { "MINOR 7", 5, { 0, 7, 10, 15, 19 } } };
constexpr int NSHAPE = 7;
}
