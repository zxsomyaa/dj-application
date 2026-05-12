#pragma once
#include <JuceHeader.h>
#include "AudioPlayer.h"
#include "WaveformComponent.h"

//==============================================================================
/*
*/
class AudioDeckGUI : public Component,
                     public Button::Listener,
                     public Slider::Listener,
                     public FileDragAndDropTarget,
                     public Timer
{
public:
    AudioDeckGUI(AudioPlayer* player,
                AudioFormatManager& formatManagerToUse,
                AudioThumbnailCache& cacheToUse);

    ~AudioDeckGUI() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void buttonClicked(Button*) override;
    void sliderValueChanged(Slider* slider) override;
    bool isInterestedInFileDrag(const StringArray& files) override;
    void filesDropped(const StringArray& files, int x, int y) override;
    void timerCallback() override;
    void loadTrackFromPlaylist(URL audioURL);


private:


    TextButton btnLoad{"LOAD TRACK"};
    TextButton btnPlay{"PLAY"};
    TextButton btnPause{"PAUSE"};
    TextButton btnRestart{"RESTART"};

    Slider sldWet;
    Slider sldDry;
    Slider sldDamping;
    Slider sldRoomSize;
    Slider sldVolume;
    Slider sldSpeed;
    Slider sldPosition;

    Label lblVolumeUp;
    Label lblSpeedUp;
    Label lblWetUp;
    Label lblDryUp;
    Label lblDampingUp;
    Label lblRoomSizeUp;

    Label lblVolumeDown;
    Label lblSpeedDown;
    Label lblWetDown;
    Label lblDryDown;
    Label lblDampingDown;
    Label lblRoomSizeDown;
    
    juce::ImageComponent turntableLeft;
    juce::ImageComponent turntableRight;
    
    float turntableRightAngle = 0.0f;
    bool isTurntableRotating = false;
    bool isRepeating = false;
    bool isPlaying = false;


    AudioPlayer* player;
    WaveformComponent waveform;
 
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioDeckGUI)
};
