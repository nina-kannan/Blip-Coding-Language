#include <iostream>
#include <stack>
#include <string>
#include <map>
#include "Parse.h"

using namespace std;

extern map <string, int> vars;
class Node {
    public:
        string data;
        Node* left;
        Node* right;
 
        Node(string in) {
            data = in;
            left == NULL;
            right == NULL;
        }
        ~Node() {
            //delete left;
            //delete right;
        }
 };
 
 class ExpressionTree {
    public:
        Node* root;
        std::stack<Node*> nodeStack;
 
        ExpressionTree() {
            root == NULL;
        }
        ~ExpressionTree() {
            delete root;
        }
        Node* make();
        int evaluate(Node* node);
        int evaluate();
    private:
        bool isOperator(string c);
};