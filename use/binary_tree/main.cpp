#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <utility>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

// 1
int countNodes(TreeNode* root)
{
    if (root == nullptr)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

// 2
int treeHeight(TreeNode* root)
{
    if (root == nullptr)
        return 0;

    return 1 + std::max(treeHeight(root->left), treeHeight(root->right));
}

// 3
int countLeaves(TreeNode* root)
{
    if (root == nullptr)
        return 0;
    if (root->left == nullptr && root->right == nullptr)
        return 1;

    return countLeaves(root->left) + countLeaves(root->right);
}

// 4
void preorder(TreeNode* root)
{
    if (root == nullptr)
        return;

    std::cout << root->data << ' ';
    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode* root)
{
    if (root == nullptr)
        return;

    inorder(root->left);
    std::cout << root->data << ' ';
    inorder(root->right);
}

void postorder(TreeNode* root)
{
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    std::cout << root->data << ' ';
}

// 5
void levelOrder(TreeNode* root)
{
    if (root == nullptr)
        return;

    std::queue<TreeNode*> nodes;
    nodes.push(root);

    while (!nodes.empty()) {
        TreeNode* node = nodes.front();
        nodes.pop();

        std::cout << node->data << ' ';
        if (node->left != nullptr)
            nodes.push(node->left);
        if (node->right != nullptr)
            nodes.push(node->right);
    }
}

// 6
long long sumNodes(TreeNode* root)
{
    if (root == nullptr)
        return 0;

    return root->data + sumNodes(root->left) + sumNodes(root->right);
}

// 7
int findMax(TreeNode* root)
{
    if (root == nullptr)
        throw std::invalid_argument("findMax requires a non-empty tree");

    int result = root->data;
    if (root->left != nullptr)
        result = std::max(result, findMax(root->left));
    if (root->right != nullptr)
        result = std::max(result, findMax(root->right));

    return result;
}

int findMin(TreeNode* root)
{
    if (root == nullptr)
        throw std::invalid_argument("findMin requires a non-empty tree");

    int result = root->data;
    if (root->left != nullptr)
        result = std::min(result, findMin(root->left));
    if (root->right != nullptr)
        result = std::min(result, findMin(root->right));

    return result;
}

// 8
bool areIdentical(TreeNode* first, TreeNode* second)
{
    if (first == nullptr || second == nullptr)
        return first == second;

    return first->data == second->data
        && areIdentical(first->left, second->left)
        && areIdentical(first->right, second->right);
}

// 9
int countNodesAtDepth(TreeNode* root, int k)
{
    if (root == nullptr || k < 1)
        return 0;
    if (k == 1)
        return 1;

    return countNodesAtDepth(root->left, k - 1)
        + countNodesAtDepth(root->right, k - 1);
}

// 10
void mirrorTree(TreeNode* root)
{
    if (root == nullptr)
        return;

    std::swap(root->left, root->right);
    mirrorTree(root->left);
    mirrorTree(root->right);
}

void assertTraversal(void (*traversal)(TreeNode*), TreeNode* root,
                     const char* expected)
{
    std::ostringstream output;
    auto* originalBuffer = std::cout.rdbuf(output.rdbuf());
    traversal(root);
    std::cout.rdbuf(originalBuffer);
    assert(output.str() == expected);
    (void)expected;
}

int main()
{
    assert(countNodes(nullptr) == 0);
    assert(treeHeight(nullptr) == 0);
    assert(countLeaves(nullptr) == 0);
    assert(sumNodes(nullptr) == 0);
    assert(countNodesAtDepth(nullptr, 1) == 0);
    assert(areIdentical(nullptr, nullptr));
    assertTraversal(levelOrder, nullptr, "");
    mirrorTree(nullptr);

    TreeNode leaf(-5);
    assert(countNodes(&leaf) == 1);
    assert(treeHeight(&leaf) == 1);
    assert(countLeaves(&leaf) == 1);
    assert(sumNodes(&leaf) == -5);
    assert(findMin(&leaf) == -5);
    assert(findMax(&leaf) == -5);
    assert(!areIdentical(&leaf, nullptr));

    TreeNode root(1);
    TreeNode left(2);
    TreeNode right(3);
    TreeNode leftLeft(4);
    TreeNode leftRight(5);
    root.left = &left;
    root.right = &right;
    left.left = &leftLeft;
    left.right = &leftRight;

    assert(countNodes(&root) == 5);
    assert(treeHeight(&root) == 3);
    assert(countLeaves(&root) == 3);
    assert(sumNodes(&root) == 15);
    assert(findMin(&root) == 1);
    assert(findMax(&root) == 5);
    assert(countNodesAtDepth(&root, 0) == 0);
    assert(countNodesAtDepth(&root, 1) == 1);
    assert(countNodesAtDepth(&root, 3) == 2);
    assert(countNodesAtDepth(&root, 4) == 0);

    assertTraversal(preorder, &root, "1 2 4 5 3 ");
    assertTraversal(inorder, &root, "4 2 5 1 3 ");
    assertTraversal(postorder, &root, "4 5 2 3 1 ");
    assertTraversal(levelOrder, &root, "1 2 3 4 5 ");

    TreeNode otherRoot(1);
    TreeNode otherLeft(2);
    TreeNode otherRight(3);
    TreeNode otherLeftLeft(4);
    TreeNode otherLeftRight(5);
    otherRoot.left = &otherLeft;
    otherRoot.right = &otherRight;
    otherLeft.left = &otherLeftLeft;
    otherLeft.right = &otherLeftRight;
    assert(areIdentical(&root, &otherRoot));
    otherLeft.left = &otherLeftRight;
    assert(!areIdentical(&root, &otherRoot));
    otherLeft.left = &otherLeftLeft;

    mirrorTree(&root);
    assert(root.left == &right && root.right == &left);
    assert(left.left == &leftRight && left.right == &leftLeft);
    assert(!areIdentical(&root, &otherRoot));
    assertTraversal(levelOrder, &root, "1 3 2 5 4 ");
    mirrorTree(&root);
    assert(areIdentical(&root, &otherRoot));

    std::cout << "Binary tree checks passed.\n";
}
