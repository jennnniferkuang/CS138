#include "a5p1.h"
#include "gtest/gtest.h"

using namespace std;

/* ************************************************************** */
/* Tests for Assignment 5 Part 1                                  */
/* ************************************************************** */
// By default this file contains exact copies of all the Marmoset
// public tests in a5p1c.

// Currently these tests achieve 78% coverage on the staff solution.
// To pass a5p1t you will need to augment them to achieve 100%
// coverage.

TEST(DogPub, ExpectDogToSpeakItsName) {
	Dog bolt{"Bolt"};
	EXPECT_EQ(bolt.speak(), "    Dog Bolt says \"woof\".");
}

TEST(SheepPub, ExpectSheepToSpeakItsName) {
	Sheep shaun{"Shaun"};
	EXPECT_EQ(shaun.speak(), "    Sheep Shaun says \"baaa\".");
}

TEST(FlockPub, FlockWithNoSheep) {
    Flock spot{"Spot"};
    string expected_output = "The flock of 0 sheep speaks!\n"
                             "    Dog Spot says \"woof\".\n";
    EXPECT_EQ(spot.soundOff(), expected_output);
}

TEST(FlockPub, FlockWithOneSheep) {
    Flock flock{"Rex"};
    flock.addSheep("Dolly");
    
    string expected_output = "The flock of 1 sheep speaks!\n"
                             "    Dog Rex says \"woof\".\n"
                             "    Sheep Dolly says \"baaa\".\n";
    EXPECT_EQ(flock.soundOff(), expected_output);
}

TEST(FlockPub, FlockWithMultipleSheep) {
    Flock flock{"Max"};
    flock.addSheep("Shaun");
    flock.addSheep("Sam");
    
    string expected_output = "The flock of 2 sheep speaks!\n"
                             "    Dog Max says \"woof\".\n"
                             "    Sheep Shaun says \"baaa\".\n"
                             "    Sheep Sam says \"baaa\".\n";
    EXPECT_EQ(flock.soundOff(), expected_output);
}

TEST(AnimalPub, DogWithEmptyName) {
    Dog unnamed_dog{""};
    EXPECT_EQ(unnamed_dog.speak(), "    Dog  says \"woof\".");
}

TEST(AnimalPub, SheepWithEmptyName) {
    Sheep unnamed_sheep{""};
    EXPECT_EQ(unnamed_sheep.speak(), "    Sheep  says \"baaa\".");
}

TEST(FlockPub, SheepOrderPreserved) {
    Flock flock{"Charlie"};
    flock.addSheep("Zoe");
    flock.addSheep("Abby");
    flock.addSheep("Molly");

    string expected_output = "The flock of 3 sheep speaks!\n"
                             "    Dog Charlie says \"woof\".\n"
                             "    Sheep Zoe says \"baaa\".\n"
                             "    Sheep Abby says \"baaa\".\n"
                             "    Sheep Molly says \"baaa\".\n";
    EXPECT_EQ(flock.soundOff(), expected_output);
}
