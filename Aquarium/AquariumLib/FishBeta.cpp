/**
* @file FishBeta.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "FishBeta.h"
#include "Aquarium.h"
#include <string>
#include <memory>

using namespace std;

/// Fish filename
const wstring FishBetaImageName = L"images/beta.png";

FishBeta::FishBeta(Aquarium *aquarium) : Fish(aquarium, FishBetaImageName)
{
 // Slightly faster than default
 RandomizeSpeed(30, 60, -15, 15);
}

wxXmlNode *FishBeta::XmlSave(wxXmlNode *node)
{
 auto itemNode = Fish::XmlSave(node);
 itemNode->AddAttribute(L"type", L"beta");
 return itemNode;
}
