#include "gtest/gtest.h"
#include "a4p2.h"

using namespace std;

/* ************************************************************** */
/* Tests for Assignment 4 Part 2                                  */
/* ************************************************************** */
// By default this file contains exact copies of all the Marmoset
// public tests in a4p2c.

// Currently these tests achieve 58% coverage on the staff solution.
// To pass a4p2t you will need to augment them to achieve at lest 
// 90% coverage on our solution (though, as usual, 100% coverage is
// possible).

// Note: All the other BST functions in the staff solution (besided
// nuke and remove) were transfered to another file so that they are
// ignored by gcov. a4p2t checks your test coverage on BST_remove
// and BST_nuke ONLY.

TEST(removePub, givenEmptyBSTExpectRemoveDies) {
    BST bst;
    BST_init(bst);
    EXPECT_DEATH(BST_remove(bst, "thisStringIsATest"), "Error, couldn't find \"thisStringIsATest\" in the BST");
}

TEST(removePub, givenOneElementBSTExpectRemovingThatElementLeavesBSTEmpty) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "alpha");
    BST_remove(bst, "alpha");
    EXPECT_TRUE(BST_isEmpty(bst));
}

TEST(nukePub, givenEmptyBSTExpectNukeDoesNothing) {
    BST bst;
    BST_init(bst);
    BST_nuke(bst);
}

TEST(nukePub, givenOneElementBSTExpectNukeCleansUp) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "alpha");
    BST_nuke(bst);
}

//
// Add your tests here  |
//                      V


TEST(myRemoveTests, givenThreeElementBSTRemoveLeafExpectLeafRemoved){
    BST bst;
    BST_init(bst);
    BST_insert(bst, "B");
    BST_insert(bst, "A");
    BST_insert(bst, "C");

    // remove leaf node
    BST_remove(bst, "A");
    EXPECT_FALSE(BST_has(bst, "A"));

    // manual clear
    BST_remove(bst, "B");
    BST_remove(bst, "C");
}

TEST(myRemoveTests, givenRootWithOneChildExpectChildBecomesRoot){
    BST bst;
    BST_init(bst);
    BST_insert(bst, "A");
    BST_insert(bst, "B");
    
    // remove root node
    BST_remove(bst, "A");
    EXPECT_FALSE(BST_has(bst, "A"));
    EXPECT_TRUE(BST_has(bst, "B"));

    // manual clear
    BST_remove(bst, "B");
}

TEST(myRemoveTests, givenParentWithTwoChildrenExpectBothChildrenRemain){
    BST bst;
    BST_init(bst);
    BST_insert(bst, "B");
    BST_insert(bst, "A");
    BST_insert(bst, "C");

    // remove parent node
    BST_remove(bst, "B");
    EXPECT_FALSE(BST_has(bst, "B"));
    EXPECT_TRUE(BST_has(bst, "A"));
    EXPECT_TRUE(BST_has(bst, "C"));

    // manual clear
    BST_remove(bst, "A");
    BST_remove(bst, "C");
}

TEST(myRemoveTests, givenParentWithTwoChildrenExpectSuccessorReplacement) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "M");
    BST_insert(bst, "B");
    BST_insert(bst, "Z");
    BST_insert(bst, "A");
    BST_insert(bst, "C");

    // Remove parent
    BST_remove(bst, "B");
    EXPECT_FALSE(BST_has(bst, "B"));
    EXPECT_TRUE(BST_has(bst, "A"));
    EXPECT_TRUE(BST_has(bst, "C"));

    // manual clear
    BST_remove(bst, "A");
    BST_remove(bst, "C");
    BST_remove(bst, "M");
    BST_remove(bst, "Z");
}

TEST(myRemoveTests, givenParentWithTwoChildrenExpectSuccessorHasRightSubtree) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "M");
    BST_insert(bst, "B");
    BST_insert(bst, "Z");
    BST_insert(bst, "A");
    BST_insert(bst, "D");
    BST_insert(bst, "C");
    BST_insert(bst, "E");

    // Remove parent
    BST_remove(bst, "B");
    EXPECT_FALSE(BST_has(bst, "B"));
    EXPECT_TRUE(BST_has(bst, "A"));
    EXPECT_TRUE(BST_has(bst, "D"));
    EXPECT_TRUE(BST_has(bst, "C"));
    EXPECT_TRUE(BST_has(bst, "E"));

    // manual clear
    BST_remove(bst, "M");
    BST_remove(bst, "Z");
    BST_remove(bst, "A");
    BST_remove(bst, "D");
    BST_remove(bst, "C");
    BST_remove(bst, "E");
}

TEST(myRemoveTests, givenNonExistentNodeExpectTreeUnchanged) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "B");
    BST_insert(bst, "A");
    BST_insert(bst, "C");

    // Attempt to remove a node that doesn’t exist
    EXPECT_DEATH(BST_remove(bst, "X"), "Error, couldn't find \"X\" in the BST");
    EXPECT_TRUE(BST_has(bst, "A"));
    EXPECT_TRUE(BST_has(bst, "B"));
    EXPECT_TRUE(BST_has(bst, "C"));

    // manual clear
    BST_remove(bst, "A");
    BST_remove(bst, "B");
    BST_remove(bst, "C");
}

TEST(myNukeTests, givenLargeTreeExpectNukeCleansUp){
    BST bst;
    BST_init(bst);
    BST_insert(bst, "M");
    BST_insert(bst, "B");
    BST_insert(bst, "Z");
    BST_insert(bst, "A");
    BST_insert(bst, "C");
    BST_insert(bst, "Y");
    BST_insert(bst, "X");

    // nuke clear
    BST_nuke(bst);
    EXPECT_TRUE(BST_isEmpty(bst));
}

TEST(myNukeTests, givenOnlyLeftChildrenExpectNukeCleansUp) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "D");
    BST_insert(bst, "C");
    BST_insert(bst, "B");
    BST_insert(bst, "A");

    // Nuke tree
    BST_nuke(bst);
    EXPECT_TRUE(BST_isEmpty(bst));
}

TEST(myNukeTests, givenOnlyRightChildrenExpectNukeCleansUp) {
    BST bst;
    BST_init(bst);
    BST_insert(bst, "A");
    BST_insert(bst, "B");
    BST_insert(bst, "C");
    BST_insert(bst, "D");

    // Nuke tree
    BST_nuke(bst);
    EXPECT_TRUE(BST_isEmpty(bst));
}