#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

// Tree Node
struct Node {
    int data;
    vector<Node*> children;

    Node(int val) {
        data = val;
    }
};

class ParallelBFS {
private:
    Node* root;

public:
    ParallelBFS() {
        root = NULL;
    }

    // Insert nodes level-wise
    void insert(int data) {

        Node* newNode = new Node(data);

        if (root == NULL) {
            root = newNode;
            return;
        }

        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {

            Node* temp = q.front();
            q.pop();

            // Binary Tree (2 children max)
            if (temp->children.size() < 2) {
                temp->children.push_back(newNode);
                return;
            }

            // Old Dev C++ compatible loop
            for (int i = 0; i < temp->children.size(); i++) {
                q.push(temp->children[i]);
            }
        }
    }

    Node* getRoot() {
        return root;
    }

    // Sequential BFS
    void bfsSequential(Node* root) {

        if (root == NULL)
            return;

        queue<Node*> q;
        q.push(root);

        cout << "\nSequential BFS: ";

        while (!q.empty()) {

            Node* curr = q.front();
            q.pop();

            cout << curr->data << " ";

            for (int i = 0; i < curr->children.size(); i++) {
                q.push(curr->children[i]);
            }
        }

        cout << endl;
    }

    // Parallel BFS using OpenMP
    void bfsParallel(Node* root) {

        if (root == NULL)
            return;

        vector<Node*> currentLevel;
        currentLevel.push_back(root);

        cout << "\nParallel BFS: ";

        while (!currentLevel.empty()) {

            vector<Node*> nextLevel;

            #pragma omp parallel for
            for (int i = 0; i < currentLevel.size(); i++) {

                // Print safely
                #pragma omp critical
                {
                    cout << currentLevel[i]->data << " ";
                }

                // Add child nodes safely
                for (int j = 0; j < currentLevel[i]->children.size(); j++) {

                    #pragma omp critical
                    {
                        nextLevel.push_back(currentLevel[i]->children[j]);
                    }
                }
            }

            currentLevel = nextLevel;
        }

        cout << endl;
    }

    // Display Tree
    void displayTree(Node* root, int level) {

        if (root == NULL)
            return;

        for (int i = 0; i < level; i++) {
            cout << "  ";
        }

        cout << root->data << endl;

        for (int i = 0; i < root->children.size(); i++) {
            displayTree(root->children[i], level + 1);
        }
    }
};

int main() {

    ParallelBFS tree;

    int n, value;

    cout << "Enter number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        cout << "Enter node value: ";
        cin >> value;

        tree.insert(value);
    }

    Node* root = tree.getRoot();

    cout << "\nTree Structure:\n";
    tree.displayTree(root, 0);

    tree.bfsSequential(root);

    tree.bfsParallel(root);

    return 0;
}