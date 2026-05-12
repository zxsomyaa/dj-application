#pragma once

#include <JuceHeader.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
#include <vector>
#include "AudioPlayer.h"
#include "Track.h"
#include "AudioDeckGUI.h"

//==============================================================================
/*
*/
class PlaylistComponent : public juce::Component, public TableListBoxModel, public Button::Listener, public TextEditor::Listener
{
public:
    PlaylistComponent(AudioPlayer* playListPlayer, AudioDeckGUI* audioDeckGUI1, AudioDeckGUI* audioDeckGUI2);
    ~PlaylistComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    int getNumRows() override;
    void paintRowBackground(Graphics&,
        int  	rowNumber,
        int  	width,
        int  	height,
        bool  	rowIsSelected
    ) override;
    void paintCell(Graphics&,
        int  	rowNumber,
        int  	columnId,
        int  	width,
        int  	height,
        bool  	rowIsSelected
    ) override;

    void buttonClicked(Button* button) override;

    void textEditorTextChanged(TextEditor&) override;

    Component* refreshComponentForCell(int rowNumber,
        int columnId,
        bool isRowSelected,
        Component* existingComponentToUpdate) override;

    String getTrackLengthInMinsAndSecs(double songLength);
    void savePlaylist();
    void loadPlaylist();


private:

    void addPlaylistTrack();

    TextButton loadButton{ "Add Track" };
    TextButton addToDeck1{ "Add to Deck 1" };
    TextButton addToDeck2{ "Add to Deck 2" };

    TextEditor searchBar;

    AudioPlayer* playListPlayer;
    AudioDeckGUI* audioDeckGUI1;
    AudioDeckGUI* audioDeckGUI2;
    TableListBox tableComponent;

    std::vector<Track> tracks;
    std::vector<Track> searchTracks;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlaylistComponent)
};
