#include "MainComponent.h"

MainComponent::MainComponent()
{
    setSize(1100, 700);

    if (juce::RuntimePermissions::isRequired(juce::RuntimePermissions::recordAudio) &&
        !juce::RuntimePermissions::isGranted(juce::RuntimePermissions::recordAudio))
    {
        juce::RuntimePermissions::request(juce::RuntimePermissions::recordAudio,
                                          [&] (bool granted) { setAudioChannels(granted ? 2 : 0, 2); });
    }
    else
    {
        // Configure the number of input and output audio channels.
        setAudioChannels(2, 2);
    }

    // Add and display UI components.
    addAndMakeVisible(playlistComponent);
    addAndMakeVisible(audioDeckGUI1);
    addAndMakeVisible(audioDeckGUI2);

    // Register basic audio formats.
    formatManager.registerBasicFormats();
}

// Destructor
MainComponent::~MainComponent()
{
    // Shut down the audio device and release the audio source.
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{

    // Initialize resources needed for audio playback.
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);

    // Add players to the mixer source.
    mixerSource.addInputSource(&player1, false);
    mixerSource.addInputSource(&player2, false);
}

// Process audio blocks
void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    // Fill the audio buffer with data from the mixer source.
    mixerSource.getNextAudioBlock(bufferToFill);
}

// Release audio resources
void MainComponent::releaseResources()
{

    player1.releaseResources();
    player2.releaseResources();
    mixerSource.releaseResources();
}

void MainComponent::paint(juce::Graphics& g)
{
    // Fill the background with the default color.
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

// Handle component resizing
void MainComponent::resized()
{
    // Adjust the layout of child components when the window is resized.
    double rowHeight = getHeight() / 5;

    audioDeckGUI1.setBounds(0, 0, getWidth() / 2, rowHeight * 3);
    audioDeckGUI2.setBounds(getWidth() / 2, 0, getWidth() / 2, rowHeight * 3);

    playlistComponent.setBounds(0, rowHeight * 3, getWidth(), rowHeight * 2);
}

