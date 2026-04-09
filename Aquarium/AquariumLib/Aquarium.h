/**
* @file Aquarium.h
 * @author Tishika Vashisth
 *
 * The aquarium class.
 */

#ifndef AQUARIUMLIB_AQUARIUM_H
#define AQUARIUMLIB_AQUARIUM_H

#include <wx/dc.h>
#include <wx/bitmap.h>
#include <wx/string.h>
#include <memory>
#include <vector>
#include <random>

class Item;
class wxXmlNode;

/**
 * The aquarium class
 */
class Aquarium {
public:
    Aquarium();               ///< Aquarium constructor

    void OnDraw(wxDC* dc);    ///< Draw the aquarium
    void Add(std::shared_ptr<Item> item);
    void MoveToFront(std::shared_ptr<Item> item);
    std::shared_ptr<Item> HitTest(int x, int y);

    /**
     * Save the aquarium as a .aqua XML file.
     *
     * Open an XML file and stream the aquarium data to it.
     *
     * @param filename The filename of the file to save the aquarium to
     */
    void Save(const wxString &filename);

    /**
     * Load the aquarium from a .aqua XML file.
     *
     * Opens the XML file and reads the nodes, creating items as appropriate.
     *
     * @param filename The filename of the file to load the aquarium from.
     */
    void Load(const wxString &filename);

    /**
     * Clear the aquarium data.
     *
     * Deletes all known items in the aquarium.
     */
    void Clear();

    /**
     * Handle updates for animation
     * @param elapsed The time since the last update
     */
    void Update(double elapsed);

    /**
     * Get the random number generator
     * @return Pointer to the random number generator
     */
    std::mt19937 &GetRandom() {return mRandom;}

    /**
     * Get the width of the aquarium
     * @return Aquarium width in pixels
     */
    int GetWidth() const { return mBackground->GetWidth(); }

    /**
     * Get the height of the aquarium
     * @return Aquarium height in pixels
     */
    int GetHeight() const { return mBackground->GetHeight(); }

private:
    std::unique_ptr<wxBitmap> mBackground;  ///< Background image to use

    /// All of the items to populate our aquarium
    std::vector<std::shared_ptr<Item>> mItems;

    /// Random number generator
    std::mt19937 mRandom;

    /**
     * Handle a node of type item.
     * @param node XML node
     */
    void XmlItem(wxXmlNode *node);
};

#endif // AQUARIUMLIB_AQUARIUM_H
