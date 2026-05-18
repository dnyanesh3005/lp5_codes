#include <iostream>
#include <vector>
#include <stack>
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

class ParallelDFS {

private:
    Node* root;

public:

    ParallelDFS() {
        root = NULL;
    }

    // Insert nodes level-wise
    void insert(int data) {

        Node* newNode = new Node(data);

        if (root == NULL) {
            root = newNode;
            return;
        }

        vector<Node*> q;
        q.push_back(root);

        while (!q.empty()) {

            Node* temp = q[0];
            q.erase(q.begin());

            // Binary Tree (max 2 children)
            if (temp->children.size() < 2) {
                temp->children.push_back(newNode);
                return;
            }

            // Old Dev C++ compatible loop
            for (int i = 0; i < temp->children.size(); i++) {
                q.push_back(temp->children[i]);
            }
        }
    }

    Node* getRoot() {
        return root;
    }

    // Sequential DFS
    void dfsSequential(Node* root) {

        if (root == NULL)
            return;

        stack<Node*> st;
        st.push(root);

        cout << "\nSequential DFS: ";

        while (!st.empty()) {

            Node* curr = st.top();
            st.pop();

            cout << curr->data << " ";

            // Push children in reverse order
            for (int i = curr->children.size() - 1; i >= 0; i--) {
                st.push(curr->children[i]);
            }
        }

        cout << endl;
    }

    // Parallel DFS using OpenMP
    void dfsParallel(Node* root) {

        if (root == NULL)
            return;

        cout << "\nParallel DFS: ";

        parallelDFS(root);

        cout << endl;
    }

    // Recursive Parallel DFS
    void parallelDFS(Node* node) {

        if (node == NULL)
            return;

        // Safe printing
        #pragma omp critical
        {
            cout << node->data << " ";
        }

        // Parallelize child traversal
        #pragma omp parallel for
        for (int i = 0; i < node->children.size(); i++) {

            parallelDFS(node->children[i]);
        }
    }

    // Display Tree
    void printTree(Node* root, int level) {

        if (root == NULL)
            return;

        for (int i = 0; i < level; i++) {
            cout << "  ";
        }

        cout << root->data << endl;

        for (int i = 0; i < root->children.size(); i++) {
            printTree(root->children[i], level + 1);
        }
    }
};

int main() {

    ParallelDFS tree;

    int n, value;

    cout << "===== Parallel DFS using OpenMP =====" << endl;

    cout << "\nEnter number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        cout << "Enter node value: ";
        cin >> value;

        tree.insert(value);
    }

    Node* root = tree.getRoot();

    cout << "\nTree Structure:\n";
    tree.printTree(root, 0);

    tree.dfsSequential(root);

    tree.dfsParallel(root);

    return 0;
}
