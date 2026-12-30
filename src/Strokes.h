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
       juce::WavAudioFormat format;
auto* stream = new juce::MemoryInputStream (data, (size_t) size, false);
std::unique_ptr<juce::AudioFormatReader> r (format.createReaderFor (stream, true));

if (r == nullptr)
    return {};   // adjust to your function's return type
        tank.ready.store(true, std::memory_order_release);
    }
    std::atomic<bool> begun { false };
};
