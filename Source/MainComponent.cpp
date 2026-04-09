

#include "MainComponent.h"

//==============================================================================
MainComponent::MainComponent()
{
    // set the size of the component
    setSize (800, 600);

    // Request audio input permissions if required
    if (RuntimePermissions::isRequired (RuntimePermissions::recordAudio)
        && ! RuntimePermissions::isGranted (RuntimePermissions::recordAudio))
    {
        RuntimePermissions::request (RuntimePermissions::recordAudio,
                                     [&] (bool granted) { if (granted)  setAudioChannels (2, 2); });
    }  
    else
    {
        // Specify the number of input and output channels to open
        setAudioChannels (0, 2);
    }  
    // Add GUI components to the main component
    addAndMakeVisible(deckGUI1);
    addAndMakeVisible(deckGUI2);
    addAndMakeVisible(playlistComponent);
    
    // Register basic audio formats
    formatManager.registerBasicFormats();
}
// Destructor: shuts down the audio device and clears the audio source
MainComponent::~MainComponent()
{
    shutdownAudio();
}

//==============================================================================
void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    // Prepare playlist component and audio players
    playlistComponent.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);
    
    // Prepare mixer source and add input sources
    mixerSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    mixerSource.addInputSource(&player1, false);
    mixerSource.addInputSource(&player2, false);

 }
// Retrieves the next audio block and passes it to the mixer source
void MainComponent::getNextAudioBlock (const AudioSourceChannelInfo& bufferToFill)
{
    mixerSource.getNextAudioBlock(bufferToFill);
}
// Releases resources when the audio device stops or is restarted
void MainComponent::releaseResources()
{
    // This will be called when the audio device stops, or when it is being restarted due to a setting change.
    playlistComponent.releaseResources();
    
    player1.releaseResources();
    player2.releaseResources();
    mixerSource.releaseResources();
}

//==============================================================================
void MainComponent::paint (Graphics& g)
{
    // Fill the background with a solid colour
    g.fillAll (getLookAndFeel().findColour (ResizableWindow::backgroundColourId));
}

// Resizes and arranges the GUI components
void MainComponent::resized()
{
    deckGUI1.setBounds(0, 0, getWidth()/2, getHeight() -200);
    deckGUI2.setBounds(getWidth()/2, 0, getWidth()/2, getHeight() - 200);
    playlistComponent.setBounds(0, getHeight() - 200, getWidth(), getHeight());
}
