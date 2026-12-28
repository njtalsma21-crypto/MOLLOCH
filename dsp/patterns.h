/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (MOLLOCH) */
/* The strumming hand. Two bars of sixteenths each, all written for this plugin.
 *   0-5  the chord's notes from the lowest up, open        a-f  the same, palm muted     
 *   v ^  a strum down / up                                 m w  the same, palm muted        x    a dead stroke over all strings
 *   |    the hand stops the strings                        .    nothing new, what sounds rings on
 * second line: how strong, 1-9 (a dot: 6) */
#pragma once
namespace ml {
struct Pattern { const char *name, *play, *force; };
inline const Pattern PATTERNS[] = {
    { "LAST TRAIN",     "a.a.3.a.a.a.2.a.a.a.4.a.a.3.2.a.", "9.5.8.6.7.5.7.5.9.5.8.6.7.7.6.5." },
    { "DEAD END",       "v.......^...v...v.......v...|...", "9.......6...7...9.......8...5..." },
    { "NO ALIBI",       "0.2.1.3.0.2.1.4.0.2.1.3.0.4.3.2.", "9.6.7.7.8.6.7.8.9.6.7.7.8.8.7.6." },
    { "COLD COFFEE",    "0.......3...2.......1...4...2...", "8.......6...5.......6...7...5..." },
    { "SMOKE BREAK",    "0..2..3..4..3.2.0..2..3..4..2.1.", "9..6..7..8..6.6.9..6..7..8..6.6." },
    { "NEXT OF KIN",    "v...............^.......v.......", "9...............6.......7......." },
    { "BAD NEWS",       "m.m.m.m.v...m.m.m.m.m.m.v...^...", "9.6.7.6.9...8.6.7.6.8.6.9...6..." },
    { "OVERTIME",       "a.a.b.a.c.a.b.a.a.a.b.a.d.c.b.a.", "9.5.7.5.8.5.7.5.9.5.7.5.8.7.6.5." },
    { "WET STREET",     "0.1.2.3.4.3.2.1.0.1.2.4.5.4.2.1.", "9.5.6.6.8.6.6.5.9.5.6.7.8.7.6.5." },
    { "HOTEL BAR",      "0...v...1...^...0...v.^.1...^...", "9...7...7...5...9...7.5.7...6..." },
    { "SLOW LEAK",      "0.....1.....2.....3.....4...3...", "8.....6.....6.....7.....8...6..." },
    { "NO SIGNAL",      "5.4.3.2.1.0.....4.3.2.1.0.......", "8.7.6.6.6.9.....8.7.6.6.9......." },
    { "UNPAID RENT",    "a..a..2.a..a..3.a..a..4.a.3.2.1.", "9..6..8.8..6..8.9..6..8.8.7.7.6." },
    { "FLAT TIRE",      "m..m..v.m..m..^.m..m..v.x.x.v.^.", "9..6..9.8..6..7.9..6..9.5.5.8.6." },
    { "LIGHTS OUT",     "v.|.....v.|.....v.|.v.|.v.......", "9.5.....8.5.....9.5.8.5.9......." },
    { "LONG WAY DOWN",  "5...4...3...2...4...3...2...1...", "8...7...6...6...8...7...6...6..." } };
constexpr int NPAT = 16, STEPS = 32;
inline int patternFor(int i) { i = i < 0 ? 0 : i >= NPAT ? NPAT - 1 : i; return i; }
struct Shape { const char *name; int n, at[6]; };      /* what one single key becomes */
inline const Shape SHAPES[] = { { "AS PLAYED", 1, { 0 } }, { "OCTAVE", 2, { 0, 12 } }, { "MAJOR", 5, { 0, 7, 12, 16, 19 } }, { "MINOR", 5, { 0, 7, 12, 15, 19 } }, { "SUS 2", 5, { 0, 7, 12, 14, 19 } }, { "ADD 9", 5, { 0, 7, 14, 16, 19 } }, { "MINOR 7", 5, { 0, 7, 10, 15, 19 } } };
constexpr int NSHAPE = 7;
}
