/**
* @file DecorCastle.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"
#include "DecorCastle.h"
#include "Aquarium.h"
#include <string>
#include <memory>

using namespace std;

/// Decor filename
const wstring DecorCastleImageName = L"images/castle.png";

DecorCastle::DecorCastle(Aquarium *aquarium) : Item(aquarium, DecorCastleImageName)
{
}

wxXmlNode *DecorCastle::XmlSave(wxXmlNode *node)
{
 auto itemNode = Item::XmlSave(node);
 itemNode->AddAttribute(L"type", L"castle");
 return itemNode;
}
