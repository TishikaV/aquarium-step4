project(AquariumLib)

set(SOURCE_FILES
        MainFrame.cpp
        Aquarium.cpp
        Aquarium.h
)

set(HEADER_FILES
        pch.h
        MainFrame.h
        ControlPanelView.cpp
        ControlPanelView.h
        LeftView.cpp
        LeftView.h
        RightView.cpp
        RightView.h
        AquariumView.cpp
        AquariumView.h
        Item.cpp
        Item.h
        FishBeta.cpp
        FishBeta.h
        ids.h
        FishNemo.cpp
        FishNemo.h
        FishBubbles.cpp
        FishBubbles.h
        DecorCastle.cpp
        DecorCastle.h
        DecorCastle.cpp
        DecorCastle.h
        Fish.cpp
        Fish.h
)

set(wxBUILD_PRECOMP OFF)
find_package(wxWidgets COMPONENTS core base xrc html xml REQUIRED)

include(${wxWidgets_USE_FILE})

add_library(${PROJECT_NAME} STATIC
        ${SOURCE_FILES}
        ${HEADER_FILES}
)

target_link_libraries(${PROJECT_NAME} ${wxWidgets_LIBRARIES})

target_precompile_headers(${PROJECT_NAME} PRIVATE pch.h)
