/**
* @file ItemTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <Item.h>
#include <Aquarium.h>

/// Fish filename
const std::wstring FishBetaImageName = L"images/beta.png";

/**
 * Mock class for testing Item
 *
 * Since Item is an abstract base class with a protected constructor,
 * we must derive from it in order to test it.
 */
class ItemMock : public Item {
public:
    ItemMock(Aquarium *aquarium) : Item(aquarium, FishBetaImageName) {}

    void Draw(wxDC *dc) override {}
};

/**
 * Test that we can successfully construct an Item-derived object
 */
TEST(ItemTest, Construct)
{
    Aquarium aquarium;
    ItemMock item(&aquarium);
}

TEST(ItemTest, GettersSetters)
{
    Aquarium aquarium;
    ItemMock item(&aquarium);

    // Test initial values
    ASSERT_NEAR(0, item.GetX(), 0.0001);
    ASSERT_NEAR(0, item.GetY(), 0.0001);

    // Test SetLocation, GetX, and GetY
    item.SetLocation(10.5, 17.2);
    ASSERT_NEAR(10.5, item.GetX(), 0.0001);
    ASSERT_NEAR(17.2, item.GetY(), 0.0001);

    // Test a second time with different values
    item.SetLocation(-72, -107);
    ASSERT_NEAR(-72, item.GetX(), 0.0001);
    ASSERT_NEAR(-107, item.GetY(), 0.0001);
}

TEST(ItemTest, HitTest) {
    // Create a fish to test
    Aquarium aquarium;
    ItemMock fish(&aquarium);

    // Give it a location
    // Always make the numbers different, in case they are mixed up
    fish.SetLocation(100, 200);

    // Center of the fish should be a true
    ASSERT_TRUE(fish.HitTest(100, 200));

    // Left of the fish
    ASSERT_FALSE(fish.HitTest(10, 200));

    // Right of the fish
    ASSERT_FALSE(fish.HitTest(200, 200));

    // Above the fish
    ASSERT_FALSE(fish.HitTest(100, 0));

    // Below the fish
    ASSERT_FALSE(fish.HitTest(100, 300));

    // On a fish transparent pixel
    ASSERT_FALSE(fish.HitTest(100 - 125/2 + 17, 200 - 117/2 + 16));
}
