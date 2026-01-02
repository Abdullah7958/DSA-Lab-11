#include <iostream>
using namespace std;

class Node    //construct  node for AVL tree
{
public:
    int data;     //integer to store data
    Node* left;    //for left child
    Node* right;   //for right child
    int height;    //to check height

    Node(int value)    //constructor for initialize
    {
        data = value;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVLTree   //AVL tree class
{
public:
    Node* root;
    AVLTree()   //constructor for initialize root to null
    {
        root = NULL;
    }

    int height(Node* node)   //function to check height of node
    {
        if (node == NULL)  //condition for null
        {
            return 0;
        }
        else 
        {
            return node->height;
        }
    }


    int max(int a, int b) //function to give max one
    {
        if (a > b)
        {
            return a;
        }
        else
            return b;
    }

    Node* rightRotate(Node* y)  //function to rotate right
    {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x)   //function to rotate left 
    {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    int getBalance(Node* node)   //function to check balancwe of node
    {
        if (node == nullptr)
        {
            return 0;
        }
        return height(node->left) - height(node->right);
    }

    Node* insert(Node* node, int value)  // Recursive function to insert a value
    {
        if (node == NULL)
        {
            return new Node(value);
        }
        if (value < node->data)
        {
            node->left = insert(node->left, value);
        }
        else if (value > node->data)
        {
            node->right = insert(node->right, value);
        }
        else 
        {
            cout << "Duplicate values are not allowed!" << endl;
            return node;
        }

        node->height = 1 + max(height(node->left), height(node->right));

        int balance = getBalance(node);

        if (balance > 1 && value < node->left->data)  // LL
        {
            return rightRotate(node);
        }

        if (balance < -1 && value > node->right->data)  //RR
        {
            return leftRotate(node);
        }

        if (balance > 1 && value > node->left->data) //LR
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && value < node->right->data)  //RL
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void insert(int value)  //For insert value
    {
        root = insert(root, value);
    }

    void inorder(Node* node)   //inorder traversal
    {
        if (node != NULL)
        {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

    void displayInorder()  // to display inoreder traversal or AVL tree
    {
        if (root == NULL)
            cout << "Tree is empty!" << endl;
        else 
        {
            cout << "Inorder Traversal: ";
            inorder(root);
            cout << endl;
        }
    }
};

int main() 
{
    AVLTree t;  //create object
    int choice, value;
    do {
        cout << endl;
        cout << "###### Menu ######" << endl;    //Menu to choose
        cout << "1.Insert node" << endl;
        cout << "2.Inorder traversal" << endl;
        cout << "3.Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) 
        {
        case 1:
            cout << "Enter value to insert: ";    //take value from user
            cin >> value;
            t.insert(value);        //call function to insert value
            break;

        case 2:
            t.displayInorder();    //call function to display 
            break;

        case 3:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 3);

    return 0;
}