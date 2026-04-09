/**
* @file Item.h
 * @author Tishika Vashisth
 *
 * Base class for any item in our aquarium.
 */

#ifndef AQUARIUMLIB_ITEM_H
#define AQUARIUMLIB_ITEM_H

#include <memory>

class Aquarium;
class wxXmlNode;

/**
 * Base class for any item in our aquarium.
 */
class Item {
private:
    /// The aquarium this item is contained in
    Aquarium* mAquarium;

    // Item location in the aquarium
    double mX = 0;   ///< X location for the center of the item
    double mY = 0;   ///< Y location for the center of the item

    /// The underlying image
    std::unique_ptr<wxImage> mItemImage;

    /// The bitmap we can display for this item
    std::unique_ptr<wxBitmap> mItemBitmap;

    /// True mirrors the item image
    bool mMirror = false;

protected:
    /**
     * Constructor
     * @param aquarium The aquarium this item is a member of
     * @param filename The name of the file to display for this item
     */
    Item(Aquarium* aquarium, const std::wstring &filename);

    /**
     * Get the pointer to the Aquarium object
     * @return Pointer to Aquarium object
     */
    Aquarium *GetAquarium() { return mAquarium; }

    /**
     * Get item width
     */
    int GetItemWidth() const { return mItemBitmap->GetWidth(); }

    /**
     * Get item height
     */
    int GetItemHeight() const { return mItemBitmap->GetHeight(); }

public:
    /// Default constructor (disabled)
    Item() = delete;

    /// Copy constructor (disabled)
    Item(const Item&) = delete;

    /// Assignment operator (disabled)
    void operator=(const Item&) = delete;

    /// Virtual destructor
    virtual ~Item();

    /**
     * Draw this item
     * @param dc Device context to draw on
     */
    virtual void Draw(wxDC* dc);

    /**
     * Test this item to see if it has been clicked on
     * @param x X location on the aquarium to test in pixels
     * @param y Y location on the aquarium to test in pixels
     * @return true if clicked on
     */
    virtual bool HitTest(int x, int y);

    /**
     * Handle a double-click on this item
     * @param aquarium The aquarium this item is in
     */
    virtual void DoubleClickTest(Aquarium* aquarium);

    /**
     * Save this item to an XML node
     * @param node The parent node we are going to be a child of
     * @return wxXmlNode that we saved the item into
     */
    virtual wxXmlNode *XmlSave(wxXmlNode *node);

    /**
     * Load this item from an XML node
     * @param node XML node we are loading from
     */
    virtual void XmlLoad(wxXmlNode *node);

    /**
     * Handle updates for animation
     * @param elapsed The time since the last update
     */
    virtual void Update(double elapsed) {}

    /**
     * The X location of the item
     * @return X location in pixels
     */
    double GetX() const { return mX; }

    /**
     * The Y location of the item
     * @return Y location in pixels
     */
    double GetY() const { return mY; }

    /**
     * Set the item location
     * @param x X location in pixels
     * @param y Y location in pixels
     */
    void SetLocation(double x, double y) { mX = x; mY = y; }

    /**
     * Set the mirror status
     * @param m New mirror flag
     */
    void SetMirror(bool m);
};

#endif // AQUARIUMLIB_ITEM_H
