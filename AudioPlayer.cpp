#include "AudioPlayer.h"


AudioPlayer::AudioPlayer(AudioFormatManager& _formatManager) : formatManager(_formatManager)
{

    reverbParameters.damping = 0;
    reverbParameters.dryLevel = 1.0;
    reverbParameters.wetLevel = 0;
    reverbParameters.roomSize = 0;
    reverbSource.setParameters(reverbParameters);
}
AudioPlayer::~AudioPlayer()
{

}

void AudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{

    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    reverbSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void AudioPlayer::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill)
{
    reverbSource.getNextAudioBlock(bufferToFill);

}

void AudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
    reverbSource.releaseResources();
}

void AudioPlayer::loadURL(URL audioURL)
{
    // Use the createInputStream method without InputStreamOptions (for older versions of JUCE)
    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));

    if (reader != nullptr) {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader, true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());

        DBG("Track Loaded Successfully!");
    }
    else {
        DBG("Failed to Load Track!");
    }
}




void AudioPlayer::setGain(double gain)
{
    if (gain < 0 || gain > 1.0)
    {
        std::cout << "DJAudioPlayer::setGain gain should be between 0 and 1" << std::endl;
    }
    else {
        transportSource.setGain(gain); //set gain of audio source
    }

}

void AudioPlayer::setSpeed(double ratio)
{
    if (ratio < 0 || ratio > 2.0)
    {
        std::cout << "DJAudioPlayer::setSpeed ratio should be between 0 and 2" << std::endl;
    }
    else {
        resampleSource.setResamplingRatio(ratio); //set play speed of audio source
    }
}

void AudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs); // set position of track
}

void AudioPlayer::setPositionRelative(double pos)
{
    if (pos < 0 || pos > 1.0)
    {
        std::cout << "DJAudioPlayer::setPositionRelative pos should be between 0 and 1" << std::endl;
    }
    else {
        double posInSecs = transportSource.getLengthInSeconds() * pos;
        setPosition(posInSecs);
    }
}


double AudioPlayer::getSongLength() 
{
    return transportSource.getLengthInSeconds(); 
}

void AudioPlayer::start()
{
    if (isPlaying) {
        DBG("Audio is already playing.");
    } else {
        transportSource.start(); // Start the transport source from its current position
        isPlaying = true;         // Set the 'isPlaying' flag to true when the audio is playing
        DBG("Playback Resumed!"); // Debug message to confirm the playback resumed
    }
}



void AudioPlayer::stop()
{
    transportSource.stop(); //stop audio source
    transportSource.setPosition(0.0); //set position to start of track
}

void AudioPlayer::pause()
{
    if (isPlaying) {
        transportSource.stop(); // Stop the audio source
        isPlaying = false;      // Set the 'isPlaying' flag to false to indicate that audio is paused
        DBG("Playback Paused!"); // Debug message to confirm the pause was called
    }
}


// Inside AudioPlayer.cpp

bool AudioPlayer::getIsPlaying() const
{
    return isPlaying;  // Return the value of isPlaying
}


double AudioPlayer::getPositionRelative()
{
    return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();  //return relative position of track currently
}

void AudioPlayer::setWetLevel(float wetLevel)
{
    
    if (wetLevel < 0 || wetLevel > 1.0)
    {
        DBG("AudioPlayer::setWetLevel level should be between 0 and 1.0");
    }
    else {
        reverbParameters.wetLevel = wetLevel;
        reverbSource.setParameters(reverbParameters);
    }
}

void AudioPlayer::setDryLevel(float dryLevel)
{
    
    if (dryLevel < 0 || dryLevel > 1.0)
    {
        DBG("AudioPlayer::setDryLevel level should be between 0 and 1.0");
    }
    else {
        reverbParameters.dryLevel = dryLevel;
        reverbSource.setParameters(reverbParameters);
    }
}

void AudioPlayer::setDamping(float dampingAmt)
{
    
    if (dampingAmt < 0 || dampingAmt > 1.0)
    {
        DBG("AudioPlayer::setDamping amount should be between 0 and 1.0");
    }
    else {
        reverbParameters.damping = dampingAmt;
        reverbSource.setParameters(reverbParameters);
    }
}

void AudioPlayer::setRoomSize(float size)
{
    
    if (size < 0 || size > 1.0)
    {
        DBG("AudioPlayer::setRoomSize size should be between 0 and 1.0");
    }
    else {
        reverbParameters.roomSize = size;
        reverbSource.setParameters(reverbParameters);
    }
}
