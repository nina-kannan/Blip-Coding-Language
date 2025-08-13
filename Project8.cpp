#include "Parse.h"
#include <iostream>
#include <stdio.h>
#include <string>
#include "Project8.h"
#include "ExpressionTree.h"
#include <map>

using namespace std;

map <string, int> vars;

void run(){
    read_next_token();
    string tok = "";
    while (next_token_type != END){
        tok  = next_token();
        if (next_token_type == SYMBOL){
            if (tok == "//"){
                skip_line();
            }
        } else if (next_token_type == NAME){
            if (tok == "text"){
                read_next_token();
                cout << next_token();

            } else if (tok == "output"){
                ExpressionTree tree;
                tree.root = tree.make();
                int ans = tree.evaluate();
                cout << ans;
            } else if (tok == "var"){
                read_next_token();
                string name = next_token();
                if (vars.find(name) != vars.end()){
                    cout<< "variable " << name << " incorrectly re-initialized" << endl;
                }
                ExpressionTree tree;
                tree.root = tree.make();
                int ans = tree.evaluate();
                vars.insert({name, ans});
            } else if (tok == "set"){
                read_next_token();
                string name = next_token();
                ExpressionTree tree;
                tree.root = tree.make();
                int ans = tree.evaluate();
                if (vars.find(name) == vars.end()){
                    cout<< "variable " << name << " not declared" << endl;
                    vars.insert({name, ans});
                }
                vars.at(name) = ans;
            }
        }
        read_next_token();
    }
}

