/**
* @file DecorCastle.h
 * @author Tishika Vashisth
 *
 * Class for a castle decor item
 */

#ifndef AQUARIUMLIB_DECORCASTLE_H
#define AQUARIUMLIB_DECORCASTLE_H

#include "Item.h"

/**
 * Class for a castle decor item
 */
class DecorCastle : public Item {
private:

public:
    /// Default constructor (disabled)
    DecorCastle() = delete;

    /// Copy constructor (disabled)
    DecorCastle(const DecorCastle &) = delete;

    /// Assignment operator
    void operator=(const DecorCastle &) = delete;

    DecorCastle(Aquarium* aquarium);

    wxXmlNode *XmlSave(wxXmlNode *node) override;
};

#endif //AQUARIUMLIB_DECORCASTLE_H
