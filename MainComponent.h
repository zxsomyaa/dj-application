#pragma once

#include <JuceHeader.h>
#include "AudioPlayer.h"
#include "AudioDeckGUI.h"
#include "PlaylistComponent.h"


class MainComponent : public juce::AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbCache{ 100 };

    AudioPlayer player1{ formatManager };
    AudioDeckGUI audioDeckGUI1{ &player1, formatManager, thumbCache };

    AudioPlayer player2{ formatManager };
    AudioDeckGUI audioDeckGUI2{ &player2, formatManager, thumbCache };

    MixerAudioSource mixerSource;
    AudioPlayer playlistPlayer{ formatManager };
    PlaylistComponent playlistComponent{ &playlistPlayer, &audioDeckGUI1, &audioDeckGUI2 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
