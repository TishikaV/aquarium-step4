/**
* @file AquariumApp.h
 * @author Tishika Vashisth
 *
 * Declaration of the Aquarium application class.
 */

#ifndef AQUARIUM_AQUARIUMAPP_H
#define AQUARIUM_AQUARIUMAPP_H
#include <wx/app.h>

/**
 * Main application class.
 *
 * This class initializes the wxWidgets application.
 */
class AquariumApp : public wxApp {
public:
    /**
     * Initialize the application.
     *
     * @return true if initialization is successful
     */
    bool OnInit() override;
};

#endif // AQUARIUM_AQUARIUMAPP_H
