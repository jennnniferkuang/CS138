#include "a3p2.h"
#include "gtest/gtest.h"

using namespace std;

/* ************************************************************** */
/* Chunky Stack Validity                                          */
/* ************************************************************** */

TEST(StackForm, ChunkSizeAboveZero) {
    Stack s;
    s.chunkSize = -1;
    EXPECT_DEATH(isValidStack(s), "");
}

TEST(StackForm, ChunkSizeCannotBeZero) {
    Stack s;
    EXPECT_DEATH(initStack(0, s), "");
}

TEST(StackForm, TopEltGreaterThanChunkSize) {
    Stack s;
    s.chunkSize = 1;
    s.topElt = 2;
    EXPECT_DEATH(isValidStack(s), "");
}

TEST(StackForm, EmptyStackWithBadTopElt) {
    Stack s;
    s.firstChunk = nullptr;
    s.topElt = 1; // this should be -1 for an empty stack
    EXPECT_TRUE(isEmpty(s)); 
    EXPECT_DEATH(isValidStack(s), "");
}

TEST(StackForm, StackCannotStoreSpecialUnusedSlotValue) {
    Stack s;
    initStack(1, s);
    s.firstChunk = createNewNodeChunk(1);
    s.topElt = 0;
    s.firstChunk->val[0] = "alpha";
    EXPECT_FALSE(isEmpty(s)); 
    EXPECT_TRUE(isValidStack(s));
    // wellformed so far, now mess it up
    s.firstChunk->val[0] = UNUSED_SLOT;
    EXPECT_DEATH(isValidStack(s), "");
    delete[] s.firstChunk->val;
    delete s.firstChunk;
}

TEST(StackForm, UnusedStackSlotsShouldNotHaveGhostValues) {
    Stack s;
    initStack(5, s);
    s.firstChunk = createNewNodeChunk(5);
    s.topElt = 2;
    s.firstChunk->val[0] = "0";
    s.firstChunk->val[1] = "1";
    s.firstChunk->val[2] = "2";
    s.firstChunk->val[s.topElt+1] = "ghost value should not be here";
    EXPECT_FALSE(isEmpty(s)); 
    EXPECT_DEATH(isValidStack(s), "");
    delete[] s.firstChunk->val;
    delete s.firstChunk;
}

TEST(StackForm, SubsequentChunkShouldNotHaveUnusedSlots) {
    Stack s;
    initStack(1, s);
    s.topElt = 0;
    s.firstChunk = createNewNodeChunk(1);
    s.firstChunk->val[0] = "beta";
    s.firstChunk->next = createNewNodeChunk(1);
    s.firstChunk->next->val[0] = "alpha";
    EXPECT_FALSE(isEmpty(s)); 
    EXPECT_TRUE(isValidStack(s));
    // wellformed so far
    // now we break it
    s.firstChunk->next->val[0] = UNUSED_SLOT;
    EXPECT_DEATH(isValidStack(s), "");
    delete[] s.firstChunk->next->val;
    delete s.firstChunk->next;
    delete[] s.firstChunk->val;
    delete s.firstChunk;
}

/* ************************************************************** */
/* Chunk Cycling Checks.                                          */
/* ************************************************************** */


TEST(ChunkTest, ChunkLoop1_SelfLoop) {
    Stack s {};
    initStack(1, s);
    NodeChunk* newNode = createNewNodeChunk (1);
    s.firstChunk = newNode;
    newNode->val[0] = "1";
    s.topElt = 0;
    
    EXPECT_TRUE(isValidStack(s));
    s.firstChunk->next = s.firstChunk;
    ASSERT_DEATH(isValidStack(s), "");

    delete[] s.firstChunk->val;
    delete s.firstChunk;
    s.firstChunk = nullptr;
}

TEST(ChunkTest, ChunkLoop2_BackToFirstChunk) {
    Stack s {};
    initStack(1, s);
    NodeChunk* newNode = createNewNodeChunk (1);
    NodeChunk* newNode2 = createNewNodeChunk (1);
    s.firstChunk = newNode2;
    newNode2->next = newNode;
    newNode->val[0] = "1";
    newNode2->val[0] = "2";
    s.topElt = 0;

    EXPECT_TRUE(isValidStack(s));
    EXPECT_TRUE(nullptr != s.firstChunk->next);
    
    s.firstChunk->next->next = s.firstChunk;
    ASSERT_DEATH(isValidStack(s), "");
    
 
    delete[] s.firstChunk->next->val;
    delete[] s.firstChunk->val;
    delete s.firstChunk->next;
    delete s.firstChunk;
    s.firstChunk = nullptr;
}


TEST(ChunkTest, ChunkLoop3_InMiddle) {
    Stack s {};
    initStack(1, s);
    NodeChunk* newNode = createNewNodeChunk (1);
    NodeChunk* newNode2 = createNewNodeChunk (1);
    NodeChunk* newNode3 = createNewNodeChunk(1);
    s.firstChunk = newNode3;
    newNode3->next = newNode2;
    newNode2->next = newNode;
    newNode->val[0] = "1";
    newNode2->val[0] = "2";
    newNode3->val[0] = "3";
    s.topElt = 0;
  
    EXPECT_TRUE(isValidStack(s));
   
    EXPECT_TRUE(nullptr != s.firstChunk->next);
  
    EXPECT_TRUE(nullptr != s.firstChunk->next->next);

    s.firstChunk->next->next->next = s.firstChunk->next;
    ASSERT_DEATH(isValidStack(s), "");
    

    delete[] s.firstChunk->next->next->val;
    delete[] s.firstChunk->next->val;
    delete[] s.firstChunk->val;
    delete s.firstChunk->next->next;
    delete s.firstChunk->next;
    delete s.firstChunk;
    s.firstChunk = nullptr;
}

/* ************************************************************** */
/* End-to-end testing                                             */
/* ************************************************************** */

TEST(EndToEnd, GivenOneItemIsPushedTheSameItemExpectedAtTop) {
    Stack s;
    initStack (3,s);
    
    string expected = "alpha";
    push(expected, s);
    EXPECT_EQ(expected, top(s));

    nuke(s);
}

TEST(EndToEnd, NewChunkCreatedOnOverflow) {
    Stack s;
    initStack(2, s);

    push("alpha", s);
    push("beta", s);
    push("gamma", s); // Should create a new chunk

    EXPECT_EQ(3, size(s));
    EXPECT_EQ("gamma", top(s));

    nuke(s);
}

TEST(EndToEnd, GivenTwoPushedElementsTheSecondItemExpectedAtTop) {
    Stack s;
    initStack (3,s);
    push("alpha", s);

    string expected = "beta";
    push(expected, s);

    EXPECT_EQ(expected, top(s));

    nuke(s);
}

TEST(EndToEnd, GivenTwoPushedElementsCombinationOfTheseTwoIsExpectedFromToString) {
    Stack s;
    initStack (3,s);
    push("alpha", s);
    push("beta", s);

    string expected = "[beta, alpha]";
    EXPECT_EQ(expected, toString(s));

    nuke(s);
}

TEST(EndToEnd, GivenTwoPushedElementsWhenPopIsInvokedSecondOneExpectedToRemain) {
    Stack s;
    initStack (3,s);
    push("alpha", s);
    push("beta", s);
    pop(s);

    string expected = "alpha";
    EXPECT_EQ(expected, top(s));

    nuke(s);
}

TEST(EndToEnd, GivenTwoPushedElementsTheSizeOfTwoIsExpected) {
    Stack s;
    initStack (3,s);

    push("alpha", s);
    push("beta", s);

    EXPECT_EQ(2, size(s));

    nuke(s);
}

TEST(EndToEnd, GivenTwoPushedElementsWhenSwapIsInvokedSwappedItemsExpectedFromToString) {
    Stack s;
    initStack (3,s);

    push("alpha", s);
    push("beta", s);

    swap(s);

    string expected = "[alpha, beta]";
    EXPECT_EQ(expected, toString(s));

    nuke(s);
}

TEST(EndToEnd, PopUntilEmpty) {
    Stack s;
    initStack(3, s);

    push("alpha", s);
    push("beta", s);
    pop(s);
    pop(s);
    
    EXPECT_TRUE(isEmpty(s));
    EXPECT_DEATH(top(s), "");

    nuke(s);
}

TEST(EndToEnd, PopFromEmptyStack) {
    Stack s;
    initStack(3, s);
    EXPECT_DEATH(pop(s), "");

    nuke(s);
}

TEST(EndToEnd, SwapOnEmptyStack) {
    Stack s;
    initStack(3, s);
    EXPECT_DEATH(swap(s), "");

    nuke(s);
}

TEST(EndToEnd, SwapOnSingleElement) {
    Stack s;
    initStack(3, s);

    push("alpha", s);
    EXPECT_DEATH(swap(s), "");

    nuke(s);
}

TEST(EndToEnd, SwapBetweenChunks) {
    Stack s;
    initStack(2, s);

    push("alpha", s);
    push("beta", s);
    push("gamma", s); // Should create a new chunk

    // cout << toString(s) << endl;
    // cout << s.firstChunk->val[s.topElt] << endl;
    // cout << s.firstChunk->next->val[s.chunkSize - 1] << endl;
    swap(s);
    string expected = "[beta, gamma, alpha]";
    EXPECT_EQ(expected, toString(s));
    // cout << s.firstChunk->val[s.topElt] << endl;
    // cout << s.firstChunk->next->val[s.chunkSize - 1] << endl;

    nuke(s);
}

/* ************************************************************** */
/* Nuke testing                                                   */
/* ************************************************************** */

TEST(NukeTests, NukeOnEmptyStack) {
    Stack s;
    initStack(3, s);
    EXPECT_NO_FATAL_FAILURE(nuke(s));
}

TEST(NukeTests, NukeWithMultipleChunks) {
    Stack s;
    initStack(2, s);

    push("alpha", s);
    push("beta", s);
    push("gamma", s);

    EXPECT_EQ(3, size(s));
    EXPECT_NO_FATAL_FAILURE(nuke(s));
}