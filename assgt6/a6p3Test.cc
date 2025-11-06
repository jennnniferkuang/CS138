#include <string>
#include "gtest/gtest.h"
#include "a6p3.h"

using namespace std;

// By default this file contains copies of the Marmoset tests in a6p3c.
// Currently they get 70% coverage on our solution. To pass the a6p3t coverage
// test you will need to augment them so that they get full coverage (100%
// lines executed).

// Note: The provided powerset and addChar functions were moved to another file
// in the solution on Marmoset, so you don't have to worry about covering them
// in a6p3t. Just focus on the two scabbleValue overloads and bestScrabbleWord

TEST(scrabbleValueCharPub, testAFewChars) {
    EXPECT_EQ(scrabbleValue('a'), 1);
    EXPECT_EQ(scrabbleValue('b'), 3);
    EXPECT_EQ(scrabbleValue('c'), 3);
}

TEST(scrabbleValueCharPub, testNonLetterCharacterGivesCorrectDeath) {
    EXPECT_DEATH(scrabbleValue('1'), "Error: Received non-alphabetical character \'1\'");
}

TEST(scrabbleValueStringPub, testEmptyStringHasValueZero) {
    EXPECT_EQ(scrabbleValue(""), 0);
}

TEST(scrabbleValueStringPub, testNonLetterCharacterGivesCorrectDeath) {
    EXPECT_DEATH(scrabbleValue("2"), "Error: Received non-alphabetical character \'2\'");
}

TEST(bestScrabbleWordPub, bestWordThatCanBeMadeFromNothingIsNothing) {
    EXPECT_EQ(bestScrabbleWord(""), "");
}

TEST(bestScrabbleWordPub, testNonLetterCharacterGivesCorrectDeath) {
    EXPECT_DEATH(bestScrabbleWord("3"), "Error: Received non-alphabetical character \'3\'");
}

TEST(bestScrabbleWordPub, testBestWordFromUniqueLowercaseLetters){
    EXPECT_EQ(bestScrabbleWord("a"), "");
    EXPECT_EQ(bestScrabbleWord("ab"), "ab");
    EXPECT_EQ(bestScrabbleWord("abc"), "cab");
    EXPECT_EQ(bestScrabbleWord("abcd"), "cab");
    EXPECT_EQ(bestScrabbleWord("abcde"), "cab");
    EXPECT_EQ(bestScrabbleWord("abcdef"), "decaf");
}

TEST(bestScrabbleWordPub, testNonLetterChracterInMiddle){
    EXPECT_DEATH(bestScrabbleWord("ab2cd"), "Error: Received non-alphabetical character \'2\'");
}

TEST(bestScrabbleWordPub, testNonLetterCharacterAtEnd) {
    EXPECT_DEATH(bestScrabbleWord("abc3"), "Error: Received non-alphabetical character \'3\'");
}

TEST(bestScrabbleWordPub, testDuplicateLetters){
    EXPECT_EQ(bestScrabbleWord("aab"), "aba");
    EXPECT_EQ(bestScrabbleWord("aabb"), "abba");
    EXPECT_EQ(bestScrabbleWord("abbccc"), "cab");
}

TEST(bestScrabbleWordPub, testMixedCapitalizationLetters){
    EXPECT_EQ(bestScrabbleWord("AbCde"), "CAb");
    EXPECT_EQ(bestScrabbleWord("abcdeF"), "Faced");

    EXPECT_EQ(bestScrabbleWord("aaB"), "Baa");
    EXPECT_EQ(bestScrabbleWord("abBCcc"), "Cab");
    EXPECT_EQ(bestScrabbleWord("abBcCc"), "cab");
}

TEST(scrabbleValueCharPub, testAllValueGroups) {
    EXPECT_EQ(scrabbleValue('d'), 2);
    EXPECT_EQ(scrabbleValue('f'), 4);
    EXPECT_EQ(scrabbleValue('k'), 5);
    EXPECT_EQ(scrabbleValue('j'), 8);
    EXPECT_EQ(scrabbleValue('q'), 10);
}