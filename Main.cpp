
#include <JuceHeader.h>
#include "MainComponent.h"


class NewProjectApplication : public juce::JUCEApplication
{
public:
    NewProjectApplication() {}

    const juce::String getApplicationName() override       { return ProjectInfo::projectName; }
    const juce::String getApplicationVersion() override    { return ProjectInfo::versionString; }
    bool moreThanOneInstanceAllowed() override             { return true; }

    void initialise(const juce::String& commandLine) override
    {
        // Application startup code goes here.
        mainWindow.reset(new MainWindow(getApplicationName()));
    }

    // Cleanup function
    void shutdown() override
    {
        mainWindow = nullptr; // Deletes the main window.
    }

    void systemRequestedQuit() override
    {
      
        quit();
    }

    // Handle another instance of the application starting
    void anotherInstanceStarted(const juce::String& commandLine) override
    {
       
    }

    class MainWindow : public juce::DocumentWindow
    {
    public:
        MainWindow(juce::String name)
            : DocumentWindow(name,
                             juce::Desktop::getInstance().getDefaultLookAndFeel()
                                                         .findColour(juce::ResizableWindow::backgroundColourId),
                             DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);

           #if JUCE_IOS || JUCE_ANDROID
            setFullScreen(true);
           #else
            setResizable(true, true);
            centreWithSize(getWidth(), getHeight());
           #endif

            setVisible(true);
        }

        // Handle window close button press
        void closeButtonPressed() override
        {
            // When the user clicks the close button, request the application to quit.
            JUCEApplication::getInstance()->systemRequestedQuit();
        }



    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
    };

private:
    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(NewProjectApplication)
