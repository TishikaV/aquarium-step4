/**
* @file Item.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "Item.h"
#include "Aquarium.h"

/**
 * Constructor
 * @param aquarium The aquarium this item is a member of
 * @param filename The name of the file to display for this item
 */
Item::Item(Aquarium* aquarium, const std::wstring &filename) : mAquarium(aquarium)
{
    mItemImage = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
    mItemBitmap = std::make_unique<wxBitmap>(*mItemImage);
}

/**
 * Destructor
 */
Item::~Item()
{
}

/**
 * Draw this item
 * @param dc Device context to draw on
 */
void Item::Draw(wxDC* dc)
{
    double wid = mItemBitmap->GetWidth();
    double hit = mItemBitmap->GetHeight();
    dc->DrawBitmap(*mItemBitmap,
            int(GetX() - wid / 2),
            int(GetY() - hit / 2));
}

/**
 * Test to see if we hit this object with a mouse.
 * @param x X position to test
 * @param y Y position to test
 * @return true if hit.
 */
bool Item::HitTest(int x, int y)
{
    double wid = mItemBitmap->GetWidth();
    double hit = mItemBitmap->GetHeight();

    double testX = x - GetX() + wid / 2;
    double testY = y - GetY() + hit / 2;

    if (testX < 0 || testY < 0 || testX >= wid || testY >= hit)
    {
        return false;
    }

    return !mItemImage->IsTransparent((int)testX, (int)testY);
}

void Item::DoubleClickTest(Aquarium* aquarium)
{
}

/**
 * Save this item to an XML node
 * @param node The parent node we are going to be a child of
 * @return wxXmlNode that we saved the item into
 */
wxXmlNode *Item::XmlSave(wxXmlNode *node)
{
    auto itemNode = new wxXmlNode(wxXML_ELEMENT_NODE, L"item");
    node->AddChild(itemNode);

    itemNode->AddAttribute(L"x", wxString::Format(L"%d", (int)mX));
    itemNode->AddAttribute(L"y", wxString::Format(L"%d", (int)mY));

    return itemNode;
}

/**
 * Load this item from an XML node
 * @param node XML node we are loading from
 */
void Item::XmlLoad(wxXmlNode *node)
{
    auto x = wxAtof(node->GetAttribute(L"x", L"0"));
    auto y = wxAtof(node->GetAttribute(L"y", L"0"));
    SetLocation(x, y);
}

/**
 * Set the mirror status
 * @param m New mirror flag
 */
void Item::SetMirror(bool m)
{
    if (m != mMirror)
    {
        mMirror = m;
        if (mMirror)
        {
            mItemBitmap = std::make_unique<wxBitmap>(mItemImage->Mirror());
        }
        else
        {
            mItemBitmap = std::make_unique<wxBitmap>(*mItemImage);
        }
    }
}
