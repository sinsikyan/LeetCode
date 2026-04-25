#include <stack>
#include "nodes.hpp"
#include "assert.hpp"
using namespace std;

class BSTIterator;

int main() {
    TreeNode *root = TreeNode::fromStr("7, 3, 15, null, null, 9, 20");

    BSTIterator bSTIterator = BSTIterator(root);
    ASSERT_EQ(bSTIterator.next(), 3);
    ASSERT_TRUE(bSTIterator.hasNext());
    ASSERT_EQ(bSTIterator.next(), 7);
    ASSERT_TRUE(bSTIterator.hasNext());
    ASSERT_EQ(bSTIterator.next(), 9);
    ASSERT_TRUE(bSTIterator.hasNext());
    ASSERT_EQ(bSTIterator.next(), 15);
    ASSERT_TRUE(bSTIterator.hasNext());
    ASSERT_EQ(bSTIterator.next(), 20);
    ASSERT_FALSE(bSTIterator.hasNext());
}