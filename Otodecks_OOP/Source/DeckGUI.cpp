

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include <cmath>
#include "PlaylistComponent.h"

//==============================================================================
//construct DeckGUI object
DeckGUI::DeckGUI(DJAudioPlayer* _player,
                 PlaylistComponent* _playlistComponent,
                AudioFormatManager& formatManagerToUse,
                AudioThumbnailCache& cacheToUse,
                 int channelToUse
                 ) : player(_player),
                    playlistComponent(_playlistComponent),
                    waveformDisplay(formatManagerToUse, cacheToUse),
                    channel(channelToUse)
{
    // UI component setup
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(loadButton);
    addAndMakeVisible(importButton);
    addAndMakeVisible(loopButton);
    // Button setup
    playButton.addListener(this);
    stopButton.addListener(this);
    loadButton.addListener(this);
    importButton.addListener(this);
    loopButton.addListener(this);
    loopButton.setClickingTogglesState(true);
    //timestamp slider GUI
    addAndMakeVisible(posSlider);
    posSlider.addListener(this);
    posSlider.setRange(0.0, 1.0);
    posSlider.setSliderStyle(Slider::SliderStyle::LinearHorizontal);
    posSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    
    //volume slider GUI
    addAndMakeVisible(volSlider);
    volSlider.addListener(this);
    volSlider.setRange(0.0, 1.0);
    volSlider.setValue(0.5); //set default volume value
    volSlider.setSliderStyle(Slider::SliderStyle::LinearBarVertical);
    volSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible(volLabel);
    volLabel.setText("VOLUME", juce::dontSendNotification);
    volLabel.attachToComponent(&volSlider, false);
    volLabel.setJustificationType(juce::Justification::centred);
    getLookAndFeel().setColour(juce::Slider::trackColourId, juce::Colours:: darkslateblue); //set colour theme
    
    // speed slider GUI
    addAndMakeVisible(speedSlider);
    speedSlider.addListener(this);
    speedSlider.setRange(0.3, 4, 0); // let min be half and maximum 4 times speed
    speedSlider.setValue(1); //default speed 1x
    speedSlider.setSliderStyle(Slider::SliderStyle::RotaryHorizontalDrag);
    speedSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 25);
    addAndMakeVisible(speedLabel);
    speedLabel.setText("SPEED", juce:: dontSendNotification);
    speedLabel.attachToComponent(&speedSlider, false);
    speedLabel.setJustificationType(juce:: Justification:: centred);
    getLookAndFeel().setColour(juce::Slider::rotarySliderFillColourId, juce::Colours:: darkslateblue);//set colour theme
    
    // waveform GUI
    addAndMakeVisible(waveformDisplay);
    
    nextImport.getHeader().addColumn("Imported list", 1, 100);
    nextImport.setModel(this);
    addAndMakeVisible(nextImport);

    startTimer(100);


}
//Destructor
DeckGUI::~DeckGUI()
{
    stopTimer();
}
//Paints the DeckGUI component.
void DeckGUI::paint (Graphics& g)
{
    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    g.setColour (juce::Colours::white);
    g.setFont (14.0f);
    // give text labels for position slider
    g.drawText("TIMESTAMP", 0, posSlider.getY(), getWidth() / 4 - 10, posSlider.getHeight() - 35, juce::Justification::centred, true);
}
//Called when the component is resized.
void DeckGUI::resized()
{
    double rowH = getHeight() / 6;
    double colW = getWidth() / 4;
//  waveform resize
    waveformDisplay.setBounds(0, 0, getWidth(), rowH * 2);
// slider resize
    posSlider.setBounds(0, rowH * 2, getWidth(), rowH);
    volSlider.setBounds(colW * 3, rowH * 3, colW * 0.7, rowH * 2);
    speedSlider.setBounds(colW +40, rowH * 3 , colW*1.5, rowH*2);
//  table resize
    nextImport.setBounds(10, rowH * 3, colW * 1.5 - 20, rowH * 2);
//  button resize
    importButton.setBounds(20, rowH * 5 + 30, colW - 40, rowH-40);
    playButton.setBounds(colW *2-30, rowH * 5 + 30, colW-40, rowH-40);
    stopButton.setBounds(colW *3 -55, rowH * 5 + 30, colW-40, rowH-40);
    loadButton.setBounds(colW -5, rowH * 5 + 30 ,colW-40, rowH -40);
    loopButton.setBounds(colW * 3 + 18, rowH * 5 + 30, colW-40, rowH-40);
}
//Handles button click events.
void DeckGUI::buttonClicked(Button* button)
{
//     button Pointer to the button that was clicked.
    if (button == &playButton)
    {
        std::cout << "Play button was clicked " << std::endl;
        player->start();
    }
    else if (button == &stopButton)
    {
        std::cout << "Stop button was clicked " << std::endl;
        player->stop();
    }
    else if (button == &loadButton)
    {
        auto fileChooserFlags = FileBrowserComponent::canSelectFiles;
        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
        {
            File selectedFile = chooser.getResult();
            if (selectedFile.existsAsFile())
            {
                std::string filePath = selectedFile.getFullPathName().toStdString();

                // Add the selected file to the appropriate playlist
                if (channel == 0)
                {
                    playlistComponent->playListL.push_back(filePath);
                }
                else if (channel == 1)
                {
                    playlistComponent->playListR.push_back(filePath);
                }

                // Refresh the up-next table
                nextImport.updateContent();
            }
        });
    }
    else if (button == &importButton)
    {
        // Check if a row is selected
        if (selectedRow != -1)
        {
            // Play the selected row's audio and remove it from the playlist
            if (channel == 0 && selectedRow < playlistComponent->playListL.size())
            {
                URL fileURL = URL{ File{playlistComponent->playListL[selectedRow]} };
                player->loadURL(fileURL);
                waveformDisplay.loadURL(fileURL);
                playlistComponent->playListL.erase(playlistComponent->playListL.begin() + selectedRow);
            }
            else if (channel == 1 && selectedRow < playlistComponent->playListR.size())
            {
                URL fileURL = URL{ File{playlistComponent->playListR[selectedRow]} };
                player->loadURL(fileURL);
                waveformDisplay.loadURL(fileURL);
                playlistComponent->playListR.erase(playlistComponent->playListR.begin() + selectedRow);
            }

            // Reset selectedRow to -1 after playing the selected song
            selectedRow = -1;
        }
        else
        {
            // If no row is selected, play the next song in the playlist
            if (channel == 0 && !playlistComponent->playListL.empty())
            {
                URL fileURL = URL{ File{playlistComponent->playListL[0]} };
                player->loadURL(fileURL);
                waveformDisplay.loadURL(fileURL);
                playlistComponent->playListL.erase(playlistComponent->playListL.begin());
            }
            else if (channel == 1 && !playlistComponent->playListR.empty())
            {
                URL fileURL = URL{ File{playlistComponent->playListR[0]} };
                player->loadURL(fileURL);
                waveformDisplay.loadURL(fileURL);
                playlistComponent->playListR.erase(playlistComponent->playListR.begin());
            }
        }

        // Change button text from "IMPORT" to "NEXT"
        if (importButton.getButtonText() == "IMPORT")
        {
            importButton.setButtonText("NEXT");
        }
    }

    // Refresh the up-next table whenever a button is clicked
    nextImport.updateContent();
}
//row selection
void DeckGUI::listBoxItemClicked(int row, const MouseEvent&)
{
    selectedRow = row; // Update the selected row
}
void DeckGUI::selectedRowsChanged(int lastRowSelected)
{
    selectedRow = lastRowSelected;
}


//Handles slider value changes.
void DeckGUI::sliderValueChanged (Slider* slider)
{
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }

    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
}
//Returns the number of rows in the table.
int DeckGUI::getNumRows()
{
    //number of rows in the table depends on the number of songs loaded to the respective channels
    if (channel == 0) //deck1
    {
        return playlistComponent->playListL.size();
    }
    if (channel == 1) //deck2
    {
        return playlistComponent->playListR.size();
    }
}
//Paints the background of a table row.
void DeckGUI::paintRowBackground(Graphics& g, int rowNumber,
    int width,
    int height,
    bool rowIsSelected)
{
    // set background of table
    if (rowIsSelected)
    {
        g.fillAll(juce::Colours::orange); // Selected row background color
    }
    else {
        g.fillAll(juce::Colours::darkturquoise);// Unselected row background color
    }
}
//Paints the content of a table cell.
void DeckGUI::paintCell(Graphics& g,
    int rowNumber,
    int columnId,
    int width,
    int height,
    bool rowIsSelected)
{
    std::string filepath = "";

    // get file path depending on channel
    if (channel == 0) //deck1
    {
        filepath = playlistComponent->playListL[rowNumber];
    }
    if (channel == 1) //deck2
    {
        filepath = playlistComponent->playListR[rowNumber];
    }

    // get file name from path
    std::size_t startFilePos = filepath.find_last_of("\\");
    std::size_t startExtPos = filepath.find_last_of(".");
    std::string extn = filepath.substr(startExtPos + 1, filepath.length() - startExtPos);
    std::string file = filepath.substr(startFilePos + 1, filepath.length() - startFilePos - extn.size() - 2);
    //
    g.drawText(file,
        1, rowNumber,
        width - 4, height,
        Justification::centredLeft,
        true);
}

//Timer callback function, called periodically.
void DeckGUI::timerCallback()
{
    //loop button is checked
    if (std::to_string(loopButton.getToggleState()) == "1") {
        if(player->getPositionRelative() >= 1) { // If the position reaches the end
            player->setPositionRelative(0); // Restart from the beginning
            player->start(); // Play the audio file
        }
    }
    // loop button is not checked
    if(std::to_string(loopButton.getToggleState()) == "0"){
        if (player->getPositionRelative() >= 1) { // If the position reaches the end
            player->stop(); // Stop the audio file
        }
    }

    waveformDisplay.setPositionRelative(player->getPositionRelative());// Update waveform display
}


