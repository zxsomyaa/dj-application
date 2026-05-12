#include <JuceHeader.h>
#include "PlaylistComponent.h"

//==============================================================================
PlaylistComponent::PlaylistComponent(AudioPlayer* playListPlayer, AudioDeckGUI* audioDeckGUI1, AudioDeckGUI* audioDeckGUI2 )
    : playListPlayer(playListPlayer), audioDeckGUI1(audioDeckGUI1), audioDeckGUI2(audioDeckGUI2)
{
    // Set columns for table component
    tableComponent.getHeader().addColumn("Track Title", 1, 400);
    tableComponent.getHeader().addColumn("Song Length", 2, 150);
    tableComponent.getHeader().addColumn("Song Size", 3, 150);  // New Song Size column
    tableComponent.getHeader().addColumn("Remove", 4, 200);  // Column for Remove button
    tableComponent.setModel(this);  // Removed Preview column

    // Add UI components and buttons
    addAndMakeVisible(loadButton);
    addAndMakeVisible(addToDeck1);
    addAndMakeVisible(addToDeck2);
    addAndMakeVisible(tableComponent);
    addAndMakeVisible(searchBar);
    searchBar.setTextToShowWhenEmpty("Click Here To Search For Your Track", juce::Colours::white);

    // Add button listeners
    loadButton.addListener(this);
    addToDeck1.addListener(this);
    addToDeck2.addListener(this);
    searchBar.addListener(this);

    // Load playlist on startup
    loadPlaylist();
}

PlaylistComponent::~PlaylistComponent()
{
    savePlaylist();
}

void PlaylistComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId)); // Background color
    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1); // Draw border
}

void PlaylistComponent::resized()
{
    int rowH = getHeight() / 16;
    int colW = getWidth() / 4;  

    // Set bounds for the table component
    tableComponent.setBounds(0, 0, getWidth(), rowH * 12);

    // Set bounds for search bar and buttons
    searchBar.setBounds(0, rowH * 12 + rowH / 2, getWidth(), rowH * 2);
    loadButton.setBounds(0, rowH * 14 + rowH / 2, colW, rowH * 2);
    addToDeck1.setBounds(colW, rowH * 14 + rowH / 2, colW, rowH * 2);
    addToDeck2.setBounds(colW * 2, rowH * 14 + rowH / 2, colW, rowH * 2);
}

int PlaylistComponent::getNumRows()
{
    return static_cast<int>(searchTracks.size());
}



void PlaylistComponent::paintRowBackground(Graphics& g,
                                           int rowNumber,
                                           int width,
                                           int height,
                                           bool rowIsSelected)
{
    if (rowIsSelected) {
        g.fillAll(Colours::purple);
    }
    else {
        g.fillAll(Colours::darkgrey);
    }
}

void PlaylistComponent::paintCell(Graphics& g,
                                  int rowNumber,
                                  int columnId,
                                  int width,
                                  int height,
                                  bool rowIsSelected)
{
    if (columnId == 1)  // Track Title
    {
        g.drawText(searchTracks[rowNumber].title, 2, 0, width - 4, height, Justification::centredLeft, true);
    }
    else if (columnId == 2)  // Song Length
    {
        g.drawText(searchTracks[rowNumber].length, 2, 0, width - 4, height, Justification::centredLeft, true);
    }
    else if (columnId == 3)  // Song Size
    {
        File trackFile(searchTracks[rowNumber].trackURL.getLocalFile());
        String songSize = "0 MB";

        if (trackFile.existsAsFile())
        {
            uint64 sizeInBytes = trackFile.getSize();
            double sizeInMB = sizeInBytes / (1024.0 * 1024.0);
            songSize = String(sizeInMB, 2) + " MB";
        }

        g.drawText(songSize, 2, 0, width - 4, height, Justification::centredLeft, true);
    }
}

Component* PlaylistComponent::refreshComponentForCell(int rowNumber,
                                                      int columnId,
                                                      bool isRowSelected,
                                                      Component* existingComponentToUpdate)
{
    if (columnId == 4)  // Remove button column
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* removeButton = new TextButton{ "Remove Track" };
            String removeID = "remove_" + std::to_string(rowNumber);
            removeButton->setComponentID(removeID);
            removeButton->addListener(this);
            existingComponentToUpdate = removeButton;
        }
    }
    return existingComponentToUpdate; // Removed Preview button handling
}

void PlaylistComponent::buttonClicked(Button* button)
{
    int rowClicked = tableComponent.getSelectedRow();

    if (button == &loadButton)
    {
        addPlaylistTrack();
    }
    else if (button == &addToDeck1)
    {
        if (rowClicked >= 0 && rowClicked < searchTracks.size()) {
            audioDeckGUI1->loadTrackFromPlaylist(searchTracks[rowClicked].trackURL);
        }
    }
    else if (button == &addToDeck2)
    {
        if (rowClicked >= 0 && rowClicked < searchTracks.size()) {
            audioDeckGUI2->loadTrackFromPlaylist(searchTracks[rowClicked].trackURL);
        }
    }
    else
    {
        String buttonID = button->getComponentID();

        if (buttonID.startsWith("remove_"))
        {
            int trackIndex = buttonID.substring(7).getIntValue();
            if (trackIndex >= 0 && trackIndex < searchTracks.size()) {
                tracks.erase(tracks.begin() + trackIndex);
                searchTracks.erase(searchTracks.begin() + trackIndex);
                tableComponent.updateContent();
            }
        }
    }
}

void PlaylistComponent::addPlaylistTrack() {
    FileChooser chooser{ "Select a file..." };
    if (chooser.browseForFileToOpen())
    {
        File track = chooser.getResult();
        String trackTitle{ track.getFileNameWithoutExtension() };
        URL trackURL{ chooser.getResult() };
       
        playListPlayer->loadURL(trackURL);
        String songLength = getTrackLengthInMinsAndSecs(playListPlayer->getSongLength());

        Track newTrack{ trackURL ,trackTitle ,songLength };
        tracks.push_back(newTrack);
        searchTracks.push_back(newTrack);
        tableComponent.updateContent();
    }
}

String PlaylistComponent::getTrackLengthInMinsAndSecs(double songLength)
{
    int length = round(songLength);
    String totalMinutes =  std::to_string(length / 60);
    String totalSeconds = std::to_string((length % 60));
    return String{ totalMinutes + " Minutes " + totalSeconds + " Seconds" };
}

void PlaylistComponent::textEditorTextChanged(TextEditor &textEditor)
{
    searchTracks.clear();
    
    for (Track& track : tracks)
    {
        std::string title = track.title.toStdString();

        if (title.find(searchBar.getText().toStdString()) != std::string::npos)
        {
            searchTracks.push_back(track);
        }
    }
    tableComponent.updateContent();
}

void PlaylistComponent::savePlaylist()
{
    std::ofstream playlist("playlist.csv");

    for (Track& t : tracks)
    {
        playlist << t.trackURL.toString(false) << "," << t.title << "," << t.length << "\n";
    }
}

void PlaylistComponent::loadPlaylist()
{
    std::ifstream playlist("playlist.csv");
    
    std::string filePath;
    std::string trackTitle;
    std::string trackLength;

    if (playlist.is_open())
    {
        while (getline(playlist, filePath, ','))
        {
            URL trackURL{ filePath };
            getline(playlist, trackTitle, ',');
            getline(playlist, trackLength);
            Track newTrack{ trackURL ,trackTitle,trackLength };
            tracks.push_back(newTrack);
            searchTracks.push_back(newTrack);
        }
    }
    playlist.close();
}
