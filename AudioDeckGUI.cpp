#include "AudioDeckGUI.h"

//==============================================================================
// Constructor
AudioDeckGUI::AudioDeckGUI(AudioPlayer* _player,
    AudioFormatManager& formatManagerToUse,
    AudioThumbnailCache& cacheToUse)
    : player(_player), waveform(formatManagerToUse, cacheToUse)
{
    addAndMakeVisible(btnPlay);
    addAndMakeVisible(btnRestart);
    addAndMakeVisible(btnPause);
    addAndMakeVisible(btnLoad);
    addAndMakeVisible(sldVolume);
    addAndMakeVisible(sldSpeed);
    addAndMakeVisible(sldPosition);
    addAndMakeVisible(waveform);
    addAndMakeVisible(lblVolumeUp);
    addAndMakeVisible(lblSpeedUp);
    addAndMakeVisible(lblWetUp);
    addAndMakeVisible(lblDryUp);
    addAndMakeVisible(lblDampingUp);
    addAndMakeVisible(lblRoomSizeUp);
    addAndMakeVisible(lblVolumeDown);
    addAndMakeVisible(lblSpeedDown);
    addAndMakeVisible(lblWetDown);
    addAndMakeVisible(lblDryDown);
    addAndMakeVisible(lblDampingDown);
    addAndMakeVisible(lblRoomSizeDown);
    addAndMakeVisible(sldWet);
    addAndMakeVisible(sldDry);
    addAndMakeVisible(sldDamping);
    addAndMakeVisible(sldRoomSize);
    addAndMakeVisible(turntableRight);

    // Add button listeners
    btnPlay.addListener(this);
    btnRestart.addListener(this);
    btnPause.addListener(this);
    btnLoad.addListener(this);

    // Add slider listeners
    sldVolume.addListener(this);
    sldSpeed.addListener(this);
    sldPosition.addListener(this);
    sldWet.addListener(this);
    sldDry.addListener(this);
    sldDamping.addListener(this);
    sldRoomSize.addListener(this);

    // Configure slider display settings
    for (auto* slider : { &sldPosition, &sldVolume, &sldSpeed, &sldWet, &sldDry, &sldDamping, &sldRoomSize })
    {
        slider->setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
    }

    // Set slider ranges
    sldVolume.setRange(0.0, 1.0);
    sldSpeed.setRange(0.1, 2.0);
    sldPosition.setRange(0.0, 1.0);
    sldWet.setRange(0.0, 1.0);
    sldDry.setRange(0.0, 1.0);
    sldDamping.setRange(0.0, 1.0);
    sldRoomSize.setRange(0.0, 2.0);

    // Initialize default slider values
    sldVolume.setValue(0.3);
    sldSpeed.setValue(1.0);

    // Set slider styles
    for (auto* slider : { &sldSpeed, &sldVolume, &sldWet, &sldDry, &sldDamping, &sldRoomSize })
    {
        slider->setSliderStyle(Slider::LinearVertical);
    }

    // Assign labels to sliders
    struct LabelPair
    {
        Label* labelUp;
        Label* labelDown;
        const char* textUp;
        const char* textDown;
    };

    const LabelPair labels[] = {
        { &lblVolumeUp, &lblVolumeDown, "Volume +", "Volume -" },
        { &lblSpeedUp, &lblSpeedDown, "Speed +", "Speed -" },
        { &lblWetUp, &lblWetDown, "Wet Reverb +", "Wet Reverb -" },
        { &lblDryUp, &lblDryDown, "Dry Reverb +", "Dry Reverb -" },
        { &lblDampingUp, &lblDampingDown, "Damping +", "Damping -" },
        { &lblRoomSizeUp, &lblRoomSizeDown, "Room Size +", "Room Size -" }
    };

    for (const auto& label : labels)
    {
        label.labelUp->setText(label.textUp, juce::dontSendNotification);
        label.labelDown->setText(label.textDown, juce::dontSendNotification);

        // Explicitly set justification for labels
        label.labelUp->setJustificationType(juce::Justification::centred);
        label.labelDown->setJustificationType(juce::Justification::centred);

        // Ensure the labels are made visible
        addAndMakeVisible(*label.labelUp);
        addAndMakeVisible(*label.labelDown);
    }

    turntableRight.setImage(ImageFileFormat::loadFrom(File("/Users/somya/Downloads/Somyafinaldjapp 3/turntable.png")));

    startTimer(200);
}

// Destructor
AudioDeckGUI::~AudioDeckGUI()
{
    stopTimer(); 
}

// Paint method for drawing GUI elements
void AudioDeckGUI::paint (juce::Graphics& g)
{
    juce::ColourGradient gradient(juce::Colours::darkblue, 0, 0, juce::Colours::purple, getWidth(), getHeight(), false);
    g.setGradientFill(gradient);
    g.fillAll();

    g.setColour(juce::Colours::white);
    g.setFont(18.0f);
}

// Resize components
void AudioDeckGUI::resized()
{
    double rowH = getHeight() / 11;
    double controlsW = getWidth() / 6;
    double labelH = rowH / 2;  // Height for labels

    turntableRight.setBounds(getWidth() / 2 + controlsW, rowH * 6.5, controlsW * 2, rowH * 4);  // Right turntable

    // Position sliders
    sldVolume.setBounds(0, rowH, controlsW, rowH * 3);
    sldWet.setBounds(controlsW, rowH, controlsW, rowH * 3);
    sldDry.setBounds(controlsW * 2, rowH, controlsW, rowH * 3);
    sldDamping.setBounds(controlsW * 3, rowH, controlsW, rowH * 3);
    sldRoomSize.setBounds(controlsW * 4, rowH, controlsW, rowH * 3);
    sldSpeed.setBounds(controlsW * 5, rowH, controlsW, rowH * 3);

    // Position top labels
    lblVolumeUp.setBounds(0, rowH - labelH, controlsW, labelH);
    lblWetUp.setBounds(controlsW, rowH - labelH, controlsW, labelH);
    lblDryUp.setBounds(controlsW * 2, rowH - labelH, controlsW, labelH);
    lblDampingUp.setBounds(controlsW * 3, rowH - labelH, controlsW, labelH);
    lblRoomSizeUp.setBounds(controlsW * 4, rowH - labelH, controlsW, labelH);
    lblSpeedUp.setBounds(controlsW * 5, rowH - labelH, controlsW, labelH);

    // Position bottom labels
    lblVolumeDown.setBounds(0, rowH * 4, controlsW, labelH);
    lblWetDown.setBounds(controlsW, rowH * 4, controlsW, labelH);
    lblDryDown.setBounds(controlsW * 2, rowH * 4, controlsW, labelH);
    lblDampingDown.setBounds(controlsW * 3, rowH * 4, controlsW, labelH);
    lblRoomSizeDown.setBounds(controlsW * 4, rowH * 4, controlsW, labelH);
    lblSpeedDown.setBounds(controlsW * 5, rowH * 4, controlsW, labelH);

    btnPlay.setBounds(0, rowH * 4.5, getWidth() / 3, rowH * 1.5);
    btnPause.setBounds(getWidth() / 3, rowH * 4.5, getWidth() / 3, rowH * 1.5);
    btnRestart.setBounds((getWidth() / 3) * 2, rowH * 4.5, getWidth() / 3, rowH * 1.5);
    btnLoad.setBounds(0, rowH * 6, getWidth(), rowH);

    waveform.setBounds(0, rowH * 7, getWidth() * 2.5 / 4, rowH * 4);
    sldPosition.setBounds(0, rowH * 10.5, getWidth(), rowH / 2);
}



// Button click event handling
void AudioDeckGUI::buttonClicked(Button* button)
{
    if (button == &btnLoad) // If load button has been clicked
    {
        FileChooser chooser{ "Please Select A File.." };
        if (chooser.browseForFileToOpen())
        {
            // Pass URL to audioplayer and waveform
            player->loadURL(URL{ chooser.getResult() });
            waveform.loadURL(URL{ chooser.getResult() });
        }
    }
    
    if (button == &btnPlay)
    {
        std::cout << "Play Button Has Been Clicked " << std::endl;

        if (!player->getIsPlaying()) {
            player->start();  // Resume playback
        }

        isTurntableRotating = true;
    }

    if (button == &btnPause)
    {
        std::cout << "Pause Button Has Been Clicked " << std::endl;
        player->pause(); // Pause without resetting position
        isTurntableRotating = false;
    }
    
    if (button == &btnRestart)
    {
        std::cout << "Restart Button Has Been Clicked " << std::endl;
        player->setPositionRelative(0.0);  // Restart audio from the beginning
        player->start();
        isTurntableRotating = true;
    }
}



void AudioDeckGUI::sliderValueChanged(Slider* slider)
{
    if (slider == &sldPosition)
    {
        player->setPositionRelative(slider->getValue());
    }
    
    if (slider == &sldVolume)
    {
        player->setGain(slider->getValue());
    }

    if (slider == &sldSpeed)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &sldWet)
    {
        player->setWetLevel(slider->getValue());
    }
    
    if (slider == &sldDry)
    {
        player->setDryLevel(slider->getValue());
    }
    
    if (slider == &sldDamping)
    {
        player->setDamping(slider->getValue());
    }
    
    if (slider == &sldRoomSize)
    {
        player->setRoomSize(slider->getValue()); 
    }
}


void AudioDeckGUI::loadTrackFromPlaylist(URL audioURL)
{
    player->loadURL(audioURL);
    waveform.loadURL(audioURL);
}

void AudioDeckGUI::timerCallback()
{
    waveform.setPositionRelative(player->getPositionRelative()); // Update waveform playhead position

    if (isTurntableRotating) // Only rotate when audio is playing
    {
        turntableRightAngle += 5.0f; // Adjust speed as needed
        if (turntableRightAngle >= 360.0f)
            turntableRightAngle = 0.0f; // Reset after full rotation

        // Apply rotation
        turntableRight.setTransform(AffineTransform::rotation(juce::degreesToRadians(turntableRightAngle),
                                                              turntableRight.getBounds().getCentreX(),
                                                              turntableRight.getBounds().getCentreY()));
    }
}


bool AudioDeckGUI::isInterestedInFileDrag(const StringArray& files)
{
    std::cout << "AudioDeckGUI::isInterestedInFileDrag" << std::endl;
    return true;
}

void AudioDeckGUI::filesDropped(const StringArray& files, int x, int y)
{
    std::cout << "AudioDeckGUI::filesDropped" << std::endl;
    if (files.size() == 1)
    {
        player->loadURL(URL{ File{files[0]} });
        waveform.loadURL(URL{ File{files[0]} });
    }
}
