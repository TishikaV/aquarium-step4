/**
* @file FishBetaTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Aquarium.h>
#include <FishBeta.h>

TEST(FishBetaTest, Construct) {
    Aquarium aquarium;
    FishBeta fishBeta(&aquarium);
}
