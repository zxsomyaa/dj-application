#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class WaveformComponent : public juce::Component, public ChangeListener
{
public:
    WaveformComponent(AudioFormatManager& formatManagerToUse,
             AudioThumbnailCache& cacheToUse);
    ~WaveformComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;


    void changeListenerCallback(ChangeBroadcaster* source) override;
    void loadURL(URL audioURL);

    void setPositionRelative(double pos);

private:
    AudioThumbnail audioThumb;
    double position;
    bool fileLoaded;
    String trackName;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformComponent)
};
