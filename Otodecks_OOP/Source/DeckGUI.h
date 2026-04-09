

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "PlaylistComponent.h"

//==============================================================================
/*
*/
class DeckGUI    : public Component,
                   public Button::Listener, 
                   public Slider::Listener,
                   public TableListBoxModel,
                   public Timer
{
public:
    DeckGUI(DJAudioPlayer* player,
            PlaylistComponent* playlistComponent,
           AudioFormatManager& formatManagerToUse,
           AudioThumbnailCache& cacheToUse, int channelToUse);
    ~DeckGUI();

    void paint (Graphics&) override;
    void resized() override;

     /** implement Button::Listener */
    void buttonClicked (Button *) override;

    /** implement Slider::Listener */
    void sliderValueChanged (Slider *slider) override;
    //shows the number of rows in the table
    int getNumRows() override;
    // background colour for each row
    void paintRowBackground(Graphics&,
        int rowNumber,
        int width,
        int height,
        bool rowIsSelected) override;
    // drawing rows
    void paintCell(Graphics&,
        int rowNumber,
        int columnId,
        int width,
        int height,
        bool rowIsSelected) override;
    
    // Handle table row selection
    void listBoxItemClicked(int row, const MouseEvent&) ;
    void selectedRowsChanged(int lastRowSelected) override;

    void timerCallback() override; 

private:
    
    // Buttons GUI
    TextButton playButton{"PLAY"};
    TextButton stopButton{"STOP"};
    TextButton loadButton{"LOAD"};
    TextButton importButton{"IMPORT"};
    TextButton loopButton{"LOOP"};
    //Slider GUI
    Slider volSlider;
    Slider speedSlider;
    Slider posSlider;
    
    //slider labels
    Label volLabel;
    Label speedLabel;
    
    //color theme
    LookAndFeel_V4 lookandfeel;

    //Create playlist component associated with the GUI
    PlaylistComponent* playlistComponent;
    //Table for imported songs
    TableListBox nextImport;

    FileChooser fChooser{"Select a file..."};


    WaveformDisplay waveformDisplay;

    DJAudioPlayer* player; 
    
    //variable to include which channel to use (Deck1, Deck2)
    int channel;
    int selectedRow{-1}; // Initialize with -1, indicating no row is selected

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DeckGUI)
};
