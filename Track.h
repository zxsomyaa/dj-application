#pragma once
#include <JuceHeader.h>

class Track
{
public:
    // class Track object to store track information
    Track(URL _trackURL,
        String _title,
        String _length);


    URL trackURL;
    String title;
    String length;

};
