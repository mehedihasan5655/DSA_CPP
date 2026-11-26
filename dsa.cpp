#include <iostream>
using namespace std;

// TreeNode structure
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// QueueNode structure for our custom Queue
struct QueueNode {
    TreeNode* treeNode;
    QueueNode* next; 
    QueueNode(TreeNode* node) : treeNode(node), next(nullptr) {}
};

// Queue structure
struct Queue {
    QueueNode* front;
    QueueNode* rear;

    Queue() : front(nullptr), rear(nullptr) {}

    // Function to add node to the queue
    void enqueue(TreeNode* node) {
        QueueNode* newNode = new QueueNode(node);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Function to remove node from the queue
    TreeNode* dequeue() {
        if (front == nullptr) {
            return nullptr;
        }
        QueueNode* temp = front;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        TreeNode* result = temp->treeNode;
        delete temp;
        return result;
    }

    // Function to check if the queue is empty
    bool isEmpty() {
        return front == nullptr;
    }

    // Destructor to delete all nodes in the queue
    ~Queue() {
        while (front != nullptr) {
            dequeue();
        }
    }
};

// Function to calculate the average of levels in a binary tree
void averageOfLevels(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    Queue q;  // Queue for level order traversal
    q.enqueue(root);  // Start with the root node

    while (!q.isEmpty()) {
        int levelSize = 0;      // Number of nodes at current level
        int sum = 0;           // Sum of node values at current level

        // Process all nodes at current level
        levelSize = 0;
        Queue tempQueue;  // To store the next level nodes
        while (!q.isEmpty()) {
            TreeNode* currentNode = q.dequeue();
            sum += currentNode->val;  // Add value to sum
            levelSize++;

            // Add left child to the queue if it exists
            if (currentNode->left != nullptr) {
                tempQueue.enqueue(currentNode->left);
            }

            // Add right child to the queue if it exists
            if (currentNode->right != nullptr) {
                tempQueue.enqueue(currentNode->right);
            }
        }

        // Calculate and print the average for the current level
        double average = double(sum) / levelSize;
        cout << average << " ";

        // Transfer all nodes of the next level to the main queue
        while (!tempQueue.isEmpty()) {
            q.enqueue(tempQueue.dequeue());
        }
    }
}

// Helper function to create a new TreeNode
TreeNode* createNode(int value) {
    return new TreeNode(value);
}

int main() {
    // Creating a binary tree
    TreeNode* root = createNode(3);
    root->left = createNode(9);
    root->right = createNode(20);
    root->right->left = createNode(15);
    root->right->right = createNode(7);

    // Get the average values of each level
    cout << "Average values of each level: ";
    averageOfLevels(root);

    return 0;
}