#include <string>
#include <vector>

#include "a2p2.h"
#include "gtest/gtest.h"

using namespace std;

/* ************************************************************** */
/* Tests for making a simple list                                 */
/* ************************************************************** */
TEST(TestMakeList, SimpleList) {
    vector<string> input = {"alice", "bob"};
    Node *out = makeList(input);
    EXPECT_EQ("alice", out->val);
    EXPECT_EQ("bob", out->next->val);
    EXPECT_TRUE(out->next->next == nullptr);
}

/* ************************************************************** */
/* Tests for converting a simple list to a string                 */
/* ************************************************************** */
TEST(TestList2String, SimpleList) {
    vector<string> input = {"alice", "bob"};
    Node *out = makeList(input);
    EXPECT_EQ("alice bob", list2string (out));
}

TEST(TestList2String, EmptyList) {
    vector<string> input = {};
    Node *out = makeList(input);
    EXPECT_EQ("", list2string (out));
}

/* ************************************************************** */
/* Tests for converting a simple pair to a string                 */
/* ************************************************************** */
TEST(TestPair2String, SimpleList) {
    Node *p1 = new Node;
    p1->val = "alpha";
    Node *p2 = new Node;
    p2->val = "omega";

    EXPECT_EQ("alpha omega", pair2sortedString (p1, p2));
    EXPECT_EQ("alpha omega", pair2sortedString (p2, p1));
}

TEST(TestPair2String, DeathTest) {
    Node *p = new Node;
    p->val = "test";
    EXPECT_DEATH(pair2sortedString(p, nullptr), "Assertion");
}

/* ************************************************************** */
/* Tests for sorting two nodes or two string                      */
/* ************************************************************** */
TEST(TestSorting, SimpleList1) {
    Node *p1 = new Node;
    p1->val = "alpha";
    Node *p2 = new Node;
    p2->val = "omega";

    EXPECT_EQ("alpha omega", list2string (makeSortedPairList("omega", "alpha")));
    EXPECT_EQ("alpha omega", list2string (sortPair(p1, p2)));
}

TEST(TestSorting, SimpleList2) {
    Node *p1 = new Node;
    p1->val = "omega";
    Node *p2 = new Node;
    p2->val = "alpha";

    EXPECT_EQ("alpha omega", list2string (makeSortedPairList("omega", "alpha")));
    EXPECT_EQ("alpha omega", list2string (sortPair(p1, p2)));
}

/* ************************************************************** */
/* Tests for appending                                            */
/* ************************************************************** */
TEST(TestAppending, SimpleList) {
    vector<string> list1 = {"alpha", "baker", "charlie"};
    vector<string> list2 = {"delta", "echo"};

    EXPECT_EQ("alpha baker charlie delta echo",
              list2string (append(makeList(list1),
                               makeList(list2))));
}

TEST(TestAppending, Empty1) {
    vector<string> list1 = {};
    vector<string> list2 = {"delta", "echo"};

    EXPECT_EQ("delta echo",
              list2string (append(makeList(list1),
                               makeList(list2))));
}

/* ************************************************************** */
/* Tests for recursively printing                                 */
/* ************************************************************** */

TEST(TestRecursive, SimpleList) {
    streambuf *in_backup, *out_backup;
    istringstream list("alpha baker charlie");
    ostringstream output;

    in_backup = cin.rdbuf();
    out_backup = cout.rdbuf();

    cin.rdbuf(list.rdbuf());
    cout.rdbuf(output.rdbuf());

    printReverseRecursive();

    EXPECT_EQ("charlie\nbaker\nalpha\n", output.str());

    cin.rdbuf(in_backup);
    cout.rdbuf(out_backup);
}

TEST(TestRecursive, Empty) {
    streambuf *in_backup, *out_backup;
    istringstream list;
    ostringstream output;

    in_backup = cin.rdbuf();
    out_backup = cout.rdbuf();

    cin.rdbuf(list.rdbuf());
    cout.rdbuf(output.rdbuf());

    printReverseRecursive();

    EXPECT_EQ("", output.str());

    cin.rdbuf(in_backup);
    cout.rdbuf(out_backup);
}