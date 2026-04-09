/**
* @file FishNemo.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "FishNemo.h"
#include "Aquarium.h"
#include <string>
#include <memory>

using namespace std;

/// Fish filename
const wstring FishNemoImageName = L"images/nemo.png";

FishNemo::FishNemo(Aquarium *aquarium) : Fish(aquarium, FishNemoImageName)
{
 // Slower range
 RandomizeSpeed(20, 40, -10, 10);
}

wxXmlNode *FishNemo::XmlSave(wxXmlNode *node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"nemo");
 return itemNode;
}
