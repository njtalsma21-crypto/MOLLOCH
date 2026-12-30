#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "BinaryData.h"
 
/* Skins are background pictures only: no knobs or buttons of their own. */
namespace molloch
{
inline juce::Array<juce::Image> loadSkins()
{
    juce::StringArray names;
    for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
        if (juce::String(BinaryData::namedResourceList[i]).startsWith("skin_"))
            names.add(BinaryData::namedResourceList[i]);
    names.sort(false);
 
    juce::Array<juce::Image> images;
    for (const auto &n : names)
    {
        int size = 0;
        if (const char *data = BinaryData::getNamedResource(n.toRawUTF8(), size))
            images.add(juce::ImageFileFormat::loadFrom(data, (size_t) size));
    }
    return images;
}
 
inline int currentSkin = 0;      /* 0 = the original look, 1.. = your skins */
inline const juce::Array<juce::Image> &skins() { static const auto s = loadSkins(); return s; }
inline void nextSkin() { currentSkin = (currentSkin + 1) % (skins().size() + 1); }
inline void drawSkin(juce::Graphics &g, juce::Rectangle<float> area)
{
    if (currentSkin > 0) g.drawImage(skins()[currentSkin - 1], area, juce::RectanglePlacement::stretchToFit);
}
}
