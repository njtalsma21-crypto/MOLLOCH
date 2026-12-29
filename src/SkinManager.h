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

        // Make skin click-through so underlying controls work
        setInterceptsMouseClicks(false, true);

        // Create dials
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

        // Create mode buttons
        const char* modeIds[12] = {
            "open", "mute", "neck", "bridge", "dead", "slide",
            "ring", "stop", "down", "up", "knock", "scratch"
        };

        for (int i = 0; i < 12; ++i)
        {
            auto* btn = modeButtons.add(new juce::TextButton(modeIds[i]));
            btn->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff181b22));
            btn->setColour(juce::TextButton::textColourOffId, juce::Colour(0xffff8c2a));
            addAndMakeVisible(btn);

            if (apvts.getParameter(modeIds[i]) != nullptr)
                buttonAttachments.add(new juce::AudioProcessorValueTreeState::ButtonAttachment(apvts, modeIds[i], *btn));
        }

        // Create skin button
        skinButton.setButtonText("SKIN");
        skinButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff181b22));
        skinButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffff8c2a));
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

        // Position dials
        const float colX[8] = { 0.081f, 0.176f, 0.270f, 0.373f, 0.467f, 0.570f, 0.672f, 0.774f };
        const float rowY[2] = { 0.760f, 0.908f };
        const int knobSize = juce::roundToInt(w * 0.064f);

        int idx = 0;
        for (int r = 0; r < 2; ++r)
        {
            for (int c = 0; c < 8; ++c)
            {
                if (idx < dials.size())
                {
                    int kx = juce::roundToInt(colX[c] * w);
                    int ky = juce::roundToInt(rowY[r] * h);
                    dials[idx]->setBounds(kx - knobSize / 2, ky - knobSize / 2, knobSize, knobSize);
                }
                ++idx;
            }
        }

        // Position mode buttons
        const float modeX[12] = {
            0.040f, 0.130f, 0.215f, 0.305f, 0.395f, 0.480f,
            0.565f, 0.650f, 0.735f, 0.820f, 0.905f, 0.985f
        };
        const float modeY = 0.665f;
        const int modeBtnW = juce::roundToInt(w * 0.075f);
        const int modeBtnH = juce::roundToInt(h * 0.045f);

        for (int i = 0; i < modeButtons.size(); ++i)
        {
            int bx = juce::roundToInt(modeX[i] * w) - modeBtnW / 2;
            int by = juce::roundToInt(modeY * h);
            modeButtons[i]->setBounds(bx, by, modeBtnW, modeBtnH);
        }

        // Position skin button
        skinButton.setBounds(getWidth() - 78, 12, 64, 24);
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
    juce::OwnedArray<juce::TextButton> modeButtons;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> buttonAttachments;
    juce::TextButton skinButton;
    juce::Array<juce::Image> skins;
    int currentSkin = 0;
};
} // namespace molloch
