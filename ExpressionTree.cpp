#include <iostream>
#include <stack>
#include <string>
#include <map>
#include "Parse.h"
#include "ExpressionTree.h"

using namespace std;
   
Node* ExpressionTree::make(){
    string peek = peek_next_token();
    if (peek == "//"){
        return NULL;
    }
    read_next_token();
    Node* newNode = new Node(next_token());
    if (next_token_type == NAME) {
        newNode->data = to_string(vars.at(next_token()));
    }
    if (next_token_type == NUMBER){
        return newNode;
    }
    if (next_token_type == SYMBOL) {
        string tok = next_token();
        if (tok == "~" || tok == "!") {
            newNode->left = make();
            newNode->right = NULL;
        } else {
            newNode->left = make();
            newNode->right = make();
        }
    } 
    return newNode;
}
   
// Evaluate the expression tree
int ExpressionTree::evaluate(Node* node) {
    if (!node) {
        return 0;
    }
    if (!isOperator(node->data)) {
        return stoi(node->data);
    }
    if (node->data == "~"){
        return ((-1) * evaluate(node->left));
    } else if (node->data == "!"){
        return (! evaluate(node->left));
    }
    int leftValue = evaluate(node->left);
    int rightValue = evaluate(node->right);

    if (node->data == "+") return leftValue + rightValue;
    else if (node->data == "-") return leftValue - rightValue;
    else if (node->data == "*") return leftValue * rightValue;
    else if (node->data == "/") return leftValue / rightValue;
    else if (node->data == "%") return (leftValue % rightValue);
    else if (node->data == "&&") return (leftValue && rightValue);
    else if (node->data == "||") return (leftValue || rightValue);
    else if (node->data == "<") return (leftValue < rightValue);
    else if (node->data == ">") return (leftValue > rightValue);
    else if (node->data == "==") return (leftValue == rightValue);
    else if (node->data == "!=") return (leftValue != rightValue);
    else if (node->data == "<=") return (leftValue <= rightValue);
    else if (node->data == ">=") return (leftValue >= rightValue);
    return 0;
}
int ExpressionTree::evaluate() {
    return evaluate(root);
}

bool ExpressionTree::isOperator(string c){
    if (c == "+" || c == "-" || c == "*"|| c == "/" || c == "%" || c == "&&" || c == "||" || c == "<"
    || c == ">" || c == "==" || c == "!=" || c == "<=" || c == ">=" || c == "~" || c == "!") return 1;
    else return 0;
}


