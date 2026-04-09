#include <JuceHeader.h>
#include "PlaylistComponent.h"
#include <fstream>

//==============================================================================
PlaylistComponent::PlaylistComponent(AudioFormatManager& _formatManager)
    : formatManager(_formatManager)
{
    //set up playlist library table
    tableComponent.getHeader().addColumn("Track Title",1, 250);
    tableComponent.getHeader().addColumn("Duration", 2, 100);
    tableComponent.getHeader().addColumn("Deck 1", 3, 100);
    tableComponent.getHeader().addColumn("Deck 2 ", 4, 100);
    tableComponent.getHeader().addColumn("Delete ", 5, 100);
    tableComponent.setModel(this);
    addAndMakeVisible(tableComponent);

    //add search bar and listener
    addAndMakeVisible(searchBar);
    searchBar.addListener(this);
    //add label for search bar
    addAndMakeVisible(searchLabel);
    searchLabel.setText("Find Track: ", juce::dontSendNotification);

}

PlaylistComponent::~PlaylistComponent(){}
//==============================================================================
// Paints the component background
void PlaylistComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (ResizableWindow::backgroundColourId));
}

// Resizes and positions the components within the PlaylistComponent
void PlaylistComponent::resized()
{
    double rowH = getHeight() / 8;
    double colW = getWidth() / 6;

    //set position of search functionality
    searchLabel.setBounds(0, 0, colW, rowH -40);
    searchBar.setBounds(colW, 0, colW * 5, rowH -40);
    //set position of table
    tableComponent.setBounds(0, rowH - 40, getWidth(), rowH*7);

}


//==============================================================================
// Returns the number of rows in the table, based on the filtered titles
int PlaylistComponent::getNumRows()
{
    return interestedTitle.size(); // length of filtered vector
}

// Paints the background of a table row
void PlaylistComponent::paintRowBackground(Graphics& g,
    int rowNumber,
    int width,
    int height,
    bool rowIsSelected)
{
    if (rowIsSelected)
    {
        g.fillAll(juce::Colours::orange); // Selected row background color
    }
    else {
        g.fillAll(juce::Colours::darkturquoise);// Unselected row background color
    }
}

// Paints the content of a table cell
void PlaylistComponent::paintCell(Graphics& g,
    int rowNumber,
    int columnId,
    int width,
    int height,
    bool rowIsSelected)
{
    // // Track Title Column
    if (columnId == 1)
    {
        g.drawText(interestedTitle[rowNumber],
            1, rowNumber,
            width - 4, height,
            Justification::centredLeft,
            true);
    }
    // / Duration Column
    if (columnId == 2)
    {
        g.drawText(std::to_string(interestedDuration[rowNumber]) + "s",
            1, rowNumber,
            width - 4, height,
            Justification::centredLeft,
            true);
    }
}

// Creates or updates a custom component for a cell (buttons for players and delete)
Component* PlaylistComponent::refreshComponentForCell(int rowNumber,
    int columnId,
    bool isRowSelected,
    Component* existingComponentToUpdate)
{
    // Create buttons for each line in the 3rd column to add to the Left channel deck
    if (columnId == 3)// Player buttons for Deck 1
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Deck 1" };
            String id{ std::to_string(rowNumber) };
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::darkslategrey);
        }
    }
    // Create buttons for each line in the 3rd column to add to the Right channel deck
    if (columnId == 4)// Player buttons for Deck 2
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Deck 2" };
            // add 1000 to id to allow buttons to be processed differently between channels
            String id{ std::to_string(rowNumber + 1000) }; // Differentiate between Deck 1 and Deck 2
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::darkslategrey);
        }
    }
    // New column for the delete button
    if (columnId == 5)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{ "Delete" };
            String id{ std::to_string(rowNumber) };
            btn->setComponentID(id);
            btn->addListener(this);
            existingComponentToUpdate = btn;
            btn->setColour(TextButton::buttonColourId, juce::Colours::red);
        }
    }
    return existingComponentToUpdate;
}


//==============================================================================
//AudioSource pure virtual functions
void PlaylistComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate){}
void PlaylistComponent::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill){}
void PlaylistComponent::releaseResources(){}


//==============================================================================
// Handles button clicks (Player or Delete buttons)
void PlaylistComponent::buttonClicked(Button* button)
{
    //get id of button
    int id = std::stoi(button->getComponentID().toStdString());
    // Check if the delete button was clicked
    if (button->getButtonText() == "Delete") // Check if the delete button was clicked
    {
        removeTrack(id);
    }
    //if id is less than 1000, it should be allocated to Deck 1
    if (id < 1000)
    {
        addToChannelList(interestedFiles[id], 0);
    }
    //if id is 1000 of more, it should be allocated to Deck 2
    else
    {
        addToChannelList(interestedFiles[id - 1000], 1);
    }
    
}


//==============================================================================
// Allows file drag-and-drop into the PlaylistComponent
bool PlaylistComponent::isInterestedInFileDrag(const StringArray& files)
{
    return true; // allows files to be dragged and dropped
}

// Handles files dropped onto the PlaylistComponent
void PlaylistComponent::filesDropped(const StringArray& files, int x, int y)
{
    //perform if files have been dropped (mouse released with files)
    for (String filename : files)
    {
        //for each file URL, get filepath and file name
        std::string filepath = String(filename).toStdString();
        std::size_t startFilePos = filepath.find_last_of("\\");
        std::size_t startExtPos = filepath.find_last_of(".");
        std::string extn = filepath.substr(startExtPos + 1, filepath.length() - startExtPos);
        std::string file = filepath.substr(startFilePos + 1, filepath.length() - startFilePos - extn.size() - 2);

        //update vectors for file details
        inputFiles.push_back(filepath);
        trackTitles.push_back(file);

        //compute adudio length of the file and update vectors for file details
        getAudioLength(URL{ File{filepath} });

    }
    
    //Initialise interested titles as the full list.
    interestedTitle = trackTitles;
    interestedFiles = inputFiles;

    //update the music library table to include added files
    tableComponent.updateContent();
}


//==============================================================================
// Handles changes in the search bar text to filter tracks
void PlaylistComponent::textEditorTextChanged(TextEditor& textEditor)
{
    //whenever the search box is modified, clear the vectors that will be used for the table
    interestedTitle.clear();
    interestedDuration.clear();
    interestedFiles.clear();

    // start at position 0 of the original library list
    int pos = 0;
    for (std::string track : trackTitles)
    {
        //check if the texts typed in the search box is a substring of the track title we are currently processing
        if (track.find(searchBar.getText().toStdString()) != std::string::npos)
        {
            //if there is a match, push the item to the vector of the import table
            interestedTitle.push_back(trackTitles[pos]);
            interestedDuration.push_back(trackDurations[pos]);
            interestedFiles.push_back(inputFiles[pos]);
        }
        ++pos;
    }
    //update the contents of the table after looping
    tableComponent.updateContent();
}


//==============================================================================
// Add music file to list of the respective Left/Right channel's playlist
void PlaylistComponent::addToChannelList(std::string filepath, int channel)
{
    if (channel == 0) //left
    {
        playListL.push_back(filepath);
    }
    if (channel == 1) //right
    {
        playListR.push_back(filepath);
    }
}

// get audio length metadata
void PlaylistComponent::getAudioLength(URL audioURL)
{
    double trackLen = 0.0;

    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));

    if (reader != nullptr) // good file!
    {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader,
            true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());
        double trackLen = transportSource.getLengthInSeconds(); // get length of audio
        trackDurations.push_back(trackLen); // add audio length to vector
    }


    // Updated when text is entered into the search bar
    interestedDuration = trackDurations;
}

// Removes a track from the playlist
void PlaylistComponent::removeTrack(int id)
{
    // Remove the track from the vectors
    interestedTitle.erase(interestedTitle.begin() + id);
    interestedDuration.erase(interestedDuration.begin() + id);
    interestedFiles.erase(interestedFiles.begin() + id);
    
    // Also remove from the main vectors
    trackTitles.erase(trackTitles.begin() + id);
    trackDurations.erase(trackDurations.begin() + id);
    inputFiles.erase(inputFiles.begin() + id);
    
    // Opens LibraryHistory.txt and deletes track
    std::ofstream history("LibraryHistory.txt");
    for (int i = 0; i < trackTitles.size(); ++i)
    {
        history << trackTitles[i] << std::endl;
    }
    history.close();
    // Update the table content after deletion
    tableComponent.updateContent();
}


