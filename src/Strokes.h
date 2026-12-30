/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (MOLLOCH) */
/* The recorded pick strokes, unpacked in the background, once for all windows of the plugin (juce::SharedResourcePointer). */
#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include "BinaryData.h"
#include "band.h"

class Strokes : private juce::Thread
{
public:
    Strokes() : juce::Thread("guitar strokes") {}
    ~Strokes() override { signalThreadShouldExit(); stopThread(6000); }
    void need() { if (!begun.exchange(true)) startThread(juce::Thread::Priority::normal); }
    bool ready() const { return tank.ready.load(std::memory_order_acquire); }
    bool wait(int ms) { need(); const auto end = juce::Time::getMillisecondCounter() + (juce::uint32)ms; while (!ready() && juce::Time::getMillisecondCounter() < end) juce::Thread::sleep(5); return ready(); }
    ml::Tank tank;
private:
    void run() override
    {
        int n = 0; const char *d = BinaryData::getNamedResource("bank_bin", n); if (d == nullptr || !tank.parse(d, (size_t)n)) return;
        int size = 0; const char *o = BinaryData::getNamedResource("strokes_ogg", size); if (o == nullptr) return;
        
        // FIXED LINE: Uses std::make_unique AND passes the required 'true' boolean argument
        juce::OggVorbisAudioFormat ogg; 
        std::unique_ptr<juce::AudioFormatReader> r(ogg.createReaderFor(std::make_unique<juce::MemoryInputStream>(o, (size_t)size, false), true)); 
        if (r == nullptr) return;
        
        const int len = (int)juce::jmin((juce::int64)tank.total, r->lengthInSamples); tank.pcm.assign((size_t)tank.total + 64, 0); juce::AudioBuffer<float> b((int)r->numChannels, 32768);
        for (int at = 0; at < len; at += 32768) { if (threadShouldExit()) return; const int c = juce::jmin(32768, len - at); r->read(&b, 0, c, at, true, true); const float *s = b.getReadPointer(0); for (int k = 0; k < c; k++) tank.pcm[(size_t)(at + k)] = (int16_t)juce::roundToInt(juce::jlimit(-1.f, 1.f, s[k]) * 32767.f); }
        tank.ready.store(true, std::memory_order_release);
    }
    std::atomic<bool> begun { false };
};
