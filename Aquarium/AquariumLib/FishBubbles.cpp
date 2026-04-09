/**
* @file FishBubbles.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "FishBubbles.h"
#include "Aquarium.h"
#include <string>
#include <memory>

using namespace std;

/// Fish filename
const wstring FishBubblesImageName = L"images/bubbles.png";

FishBubbles::FishBubbles(Aquarium *aquarium) : Fish(aquarium, FishBubblesImageName)
{
 // Faster range
 RandomizeSpeed(35, 70, -20, 20);
}

wxXmlNode *FishBubbles::XmlSave(wxXmlNode *node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"bubbles");
 return itemNode;
}
