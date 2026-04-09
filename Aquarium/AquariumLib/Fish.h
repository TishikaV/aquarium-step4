/**
* @file Fish.h
 * @author Tishika Vashisth
 *
 */

#ifndef AQUARIUM_FISH_H
#define AQUARIUM_FISH_H

#include "Item.h"

/**
 * Base class for a fish
 * This applies to all of the fish, but not the decor
 * items in the aquarium.
 */
class Fish : public Item {
private:
    /// Fish speed in the X direction in pixels per second
    double mSpeedX = 0;

    /// Fish speed in the Y direction in pixels per second
    double mSpeedY = 0;

protected:
    /**
     * Constructor
     * @param aquarium The aquarium we are in
     * @param filename Filename for the image we use
     */
    Fish(Aquarium *aquarium, const std::wstring &filename);

    /**
     * Set the fish speed
     * @param x Speed in X
     * @param y Speed in Y
     */
    void SetSpeed(double x, double y);

    /**
     * Randomize speed within given ranges
     */
    void RandomizeSpeed(double minX, double maxX, double minY, double maxY);

public:
    /// Default constructor (disabled)
    Fish() = delete;

    /// Copy constructor (disabled)
    Fish(const Fish &) = delete;

    /// Assignment operator
    void operator=(const Fish &) = delete;

    /**
     * Handle updates in time of our fish
     * @param elapsed Time elapsed since the class call
     */
    void Update(double elapsed) override;

    /**
     * Save this item to an XML node
     * @param node The parent node we are going to be a child of
     * @return wxXmlNode that we saved the item into
     */
    wxXmlNode *XmlSave(wxXmlNode *node) override;

    /**
     * Load this item from an XML node
     * @param node XML node we are loading from
     */
    void XmlLoad(wxXmlNode *node) override;
};

#endif //AQUARIUM_FISH_H
