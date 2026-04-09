

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "DeckGUI.h"
#include "PlaylistComponent.h"

//==============================================================================
/*
    This component lives inside our window, and this is where you should put all
    your controls and content.
*/
class MainComponent   : public AudioAppComponent
{
public:
    //==============================================================================
    MainComponent();
    ~MainComponent();

    //==============================================================================
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    //==============================================================================
    void paint (Graphics& g) override;
    void resized() override;

private:
    //==============================================================================
    // Your private member variables go here...
     
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbCache{100}; 
    int channelL = 0;
    int channelR = 1;
    
    PlaylistComponent playlistComponent{formatManager};
    
    DJAudioPlayer player1{formatManager};
    DeckGUI deckGUI1{&player1, &playlistComponent, formatManager, thumbCache, channelL};

    DJAudioPlayer player2{formatManager};
    DeckGUI deckGUI2{&player2, &playlistComponent, formatManager, thumbCache, channelR};

    MixerAudioSource mixerSource; 
    
    
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
