#pragma once
#include <JuceHeader.h>
class AudioPlayer : public AudioSource {
public:
    
    AudioPlayer(AudioFormatManager& _formatManager);
    ~AudioPlayer();

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadURL(URL audioURL);
    void setGain(double gain);
    void setSpeed(double ratio);
    void setPositionRelative(double pos);
    double getPositionRelative();
    void setPosition(double posInSecs);
    void start();
    void pause();
    void stop();
    double getSongLength();

    void setWetLevel(float wetLevel);
    void setDryLevel(float dryLevel);
    void setDamping(float dampingAmt);
    void setRoomSize(float size);
    bool getIsPlaying() const;


private:
    
    AudioFormatManager& formatManager;
    std::unique_ptr<AudioFormatReaderSource> readerSource;
    AudioTransportSource transportSource;
    ResamplingAudioSource resampleSource{ &transportSource, false, 2 };
    ReverbAudioSource reverbSource{ &resampleSource, false };
    Reverb::Parameters reverbParameters;
    bool isPlaying = false;
    

};
