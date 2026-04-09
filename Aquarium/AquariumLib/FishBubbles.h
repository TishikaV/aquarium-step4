/**
* @file FishBubbles.h
 * @author Tishika Vashisth
 *
 * Class for a fish of type Bubbles
 */

#ifndef AQUARIUMLIB_FISHBUBBLES_H
#define AQUARIUMLIB_FISHBUBBLES_H

#include "Fish.h"

/**
 * Class for a fish of type Bubbles
 */
class FishBubbles : public Fish {
private:

public:
    /// Default constructor (disabled)
    FishBubbles() = delete;

    /// Copy constructor (disabled)
    FishBubbles(const FishBubbles &) = delete;

    /// Assignment operator
    void operator=(const FishBubbles &) = delete;

    FishBubbles(Aquarium* aquarium);

    wxXmlNode *XmlSave(wxXmlNode *node) override;
};

#endif //AQUARIUMLIB_FISHBUBBLES_H
