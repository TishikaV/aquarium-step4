/**
 * @file Fish.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "Fish.h"
#include "Aquarium.h"
#include <random>

/// Maximum speed in the X direction in pixels per second
const double MaxSpeedX = 50;

/// Minimum speed in the X direction in pixels per second
const double MinSpeedX = 20;

/// Maximum speed in the Y direction in pixels per second
const double MaxSpeedY = 20;

/// Minimum speed in the Y direction in pixels per second
const double MinSpeedY = -20;

/// Buffer from edge in pixels
const double EdgeBuffer = 10.0;

Fish::Fish(Aquarium *aquarium, const std::wstring &filename) :
    Item(aquarium, filename)
{
    RandomizeSpeed(MinSpeedX, MaxSpeedX, MinSpeedY, MaxSpeedY);
}

void Fish::SetSpeed(double x, double y)
{
    mSpeedX = x;
    mSpeedY = y;
}

void Fish::RandomizeSpeed(double minX, double maxX, double minY, double maxY)
{
    std::uniform_real_distribution<> distX(minX, maxX);
    std::uniform_real_distribution<> distY(minY, maxY);

    mSpeedX = distX(GetAquarium()->GetRandom());
    mSpeedY = distY(GetAquarium()->GetRandom());
}

void Fish::Update(double elapsed)
{
    SetLocation(GetX() + mSpeedX * elapsed,
            GetY() + mSpeedY * elapsed);

    // Compute boundaries based on bitmap size and buffer
    double halfW = GetItemWidth() / 2.0;
    double halfH = GetItemHeight() / 2.0;

    double minX = EdgeBuffer + halfW;
    double maxX = GetAquarium()->GetWidth() - EdgeBuffer - halfW;

    double minY = EdgeBuffer + halfH;
    double maxY = GetAquarium()->GetHeight() - EdgeBuffer - halfH;

    if (mSpeedX > 0 && GetX() >= maxX)
    {
        mSpeedX = -mSpeedX;
        SetMirror(true);
    }
    else if (mSpeedX < 0 && GetX() <= minX)
    {
        mSpeedX = -mSpeedX;
        SetMirror(false);
    }

    if (mSpeedY > 0 && GetY() >= maxY)
    {
        mSpeedY = -mSpeedY;
    }
    else if (mSpeedY < 0 && GetY() <= minY)
    {
        mSpeedY = -mSpeedY;
    }
}

wxXmlNode *Fish::XmlSave(wxXmlNode *node)
{
    auto itemNode = Item::XmlSave(node);
    itemNode->AddAttribute(L"speedx", wxString::FromDouble(mSpeedX));
    itemNode->AddAttribute(L"speedy", wxString::FromDouble(mSpeedY));
    return itemNode;
}

void Fish::XmlLoad(wxXmlNode *node)
{
    Item::XmlLoad(node);

    node->GetAttribute(L"speedx", L"0").ToDouble(&mSpeedX);
    node->GetAttribute(L"speedy", L"0").ToDouble(&mSpeedY);

    SetMirror(mSpeedX < 0);
}
