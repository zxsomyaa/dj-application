#include <JuceHeader.h>
#include "WaveformComponent.h"

//==============================================================================
WaveformComponent::WaveformComponent(AudioFormatManager& formatManagerToUse,
    AudioThumbnailCache& cacheToUse) : audioThumb(1000, formatManagerToUse, cacheToUse),
position(0), fileLoaded(false)
{

   
    audioThumb.addChangeListener(this); 
}

WaveformComponent::~WaveformComponent()
{
}

void WaveformComponent::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */

    g.fillAll(juce::Colours::black);

    g.setColour (juce::Colours::purple);
    g.drawRect (getLocalBounds(), 1);

    
    if (fileLoaded) { 
        audioThumb.drawChannel(g, getLocalBounds(), 0, audioThumb.getTotalLength(), 0, 1.0f);
        g.setColour(Colours::gold);
        g.drawRect(position * getWidth(), 0, getWidth() / 20, getHeight());
        g.setColour(juce::Colours::beige);
        g.drawText(trackName, getLocalBounds(),
            juce::Justification::bottomLeft, true);
    }
    else {
        // draw some placeholder text
        g.setFont(30.0f);
        g.drawText("No Sound File Loaded.", getLocalBounds(), Justification::centred, true);
    }

}

void WaveformComponent::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
}

void WaveformComponent::loadURL(URL audioURL)
{
    
    audioThumb.clear();
    fileLoaded = audioThumb.setSource(new URLInputSource(audioURL));
    if (fileLoaded) { 
        DBG("URL loaded");
        trackName = audioURL.getFileName();
    }
    else {
        DBG("URL not loaded");
    }
}

void WaveformComponent::changeListenerCallback(ChangeBroadcaster* source)
{
    repaint();
}

void WaveformComponent::setPositionRelative(double pos)
{
    if (pos != position && pos > 0)
    {
        position = pos;
        repaint();
    }
}
