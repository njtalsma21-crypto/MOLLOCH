#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "BinaryData.h"

namespace molloch
{
struct TransparentDialLookAndFeel : public juce::LookAndFeel_V4
{
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override
    {
        const float radius = juce::jmin(width, height) * 0.42f;
        const float cx = x + width * 0.5f;
        const float cy = y + height * 0.5f;
        const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        juce::Path arc;
        arc.addCentredArc(cx, cy, radius, radius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(juce::Colour(0xffff8c2a).withAlpha(0.85f));
        g.strokePath(arc, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        juce::Path tick;
        tick.addRectangle(-1.5f, -radius * 0.78f, 3.0f, radius * 0.35f);
        g.setColour(juce::Colours::white.withAlpha(0.92f));
        g.fillPath(tick, juce::AffineTransform::rotation(angle).translated(cx, cy));
    }
};

class SkinOverlayComponent : public juce::Component
{
public:
    explicit SkinOverlayComponent(juce::AudioProcessorValueTreeState& state)
        : apvts(state)
    {
        loadSkins();

        // 16 Rotary Dials matching the MOLLOCH faceplate (8 top row, 8 bottom row)
        // Update any string below if your APVTS parameter IDs use different names
        const char* paramIds[16] = {
            "fret", "noise", "vibrato", "human", "swing", "rate", "depth", "wave",
            "drive", "bass", "middle", "treble", "repeats", "delayLevel", "decay", "hallLevel"
        };

        for (int i = 0; i < 16; ++i)
        {
            auto* s = dials.add(new juce::Slider(juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox));
            s->setLookAndFeel(&dialLnf);
            s->setPopupDisplayEnabled(true, false, this);
            addAndMakeVisible(s);

            if (apvts.getParameter(paramIds[i]) != nullptr)
                attachments.add(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, paramIds[i], *s));
        }

        // Invisible clickable hitbox over the MOLLOCH logo (top-right) to cycle skins
        skinButton.setButtonText("");
        skinButton.setAlpha(0.0f);
        skinButton.setTooltip("Click to switch MOLLOCH skin");
        skinButton.onClick = [this]
        {
            currentSkin = (currentSkin + 1) % skins.size();
            repaint();
        };
        addAndMakeVisible(skinButton);
    }

    ~SkinOverlayComponent() override
    {
        for (auto* s : dials)
            s->setLookAndFeel(nullptr);
    }

    void paint(juce::Graphics& g) override
    {
        if (skins.isEmpty())
            return;

        const auto& img = skins.getReference(currentSkin);
        if (img.isValid())
            g.drawImage(img, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);
    }

    void resized() override
    {
        const float w = static_cast<float>(getWidth());
        const float h = static_cast<float>(getHeight());

        const float colX[8] = { 0.068f, 0.160f, 0.252f, 0.358f, 0.450f, 0.556f, 0.658f, 0.760f };
        const float rowY[2] = { 0.715f, 0.875f };
        const int knobSize = juce::roundToInt(w * 0.068f);

        for (int r = 0; r < 2; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                const int idx = r * 8 + c;
                const int cx = juce::roundToInt(w * colX[c]);
                const int cy = juce::roundToInt(h * rowY[r]);
                dials[idx]->setBounds(cx - knobSize / 2, cy - knobSize / 2, knobSize, knobSize);
            }
        }

        skinButton.setBounds(juce::roundToInt(w * 0.63f), juce::roundToInt(h * 0.02f),
                             juce::roundToInt(w * 0.35f), juce::roundToInt(h * 0.16f));
    }

private:
    void loadSkins()
    {
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_01_platinum_blue_png, BinaryData::skin_01_platinum_blue_pngSize));
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_02_gold_pool_png, BinaryData::skin_02_gold_pool_pngSize));
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_03_toy_diorama_png, BinaryData::skin_03_toy_diorama_pngSize));
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_04_holo_cyan_png, BinaryData::skin_04_holo_cyan_pngSize));
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_05_hiphop_cassette_png, BinaryData::skin_05_hiphop_cassette_pngSize));
        skins.add(juce::ImageCache::getFromMemory(BinaryData::skin_06_nasa_moon_png, BinaryData::skin_06_nasa_moon_pngSize));
    }

    juce::AudioProcessorValueTreeState& apvts;
    TransparentDialLookAndFeel dialLnf;
    juce::OwnedArray<juce::Slider> dials;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> attachments;
    juce::TextButton skinButton;
    juce::Array<juce::Image> skins;
    int currentSkin = 0;
};
} // namespace molloch
