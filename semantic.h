#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include "id_list.h"

using namespace std;

extern table_management table;
extern int yylineno; 

class Semantic {
private:
    
    static symbol_info * variable_search(string name)
    {
        symbol_table * t = table.current;
        while(t!=nullptr)
        {
            symbol_info * s = t->find_symbol(name);
            if(s != nullptr) return s;
            t=t->parent;
        }
        return nullptr;
    }

   
    static vector<string> parse_param_types(string info) {
        vector<string> types;
        if(info.length() < 2) return types;
        string content = info.substr(1, info.length()-2); 
        if(content.empty()) return types;

        stringstream ss(content);
        string segment;
        while(getline(ss, segment, ',')) {
            stringstream ss2(segment);
            string type, name;
            ss2 >> type >> name;
            if(!type.empty()) types.push_back(type);
        }
        return types;
    }

public:
    
    static string check_id(string name) {
       
        size_t pos = name.find(".");
        if (pos != string::npos) {
            string objName = name.substr(0, pos);
            string memberName = name.substr(pos + 1);

            symbol_info* obj = variable_search(objName); 
            
            if (!obj) {
                cerr << "Semantic Error (Line " << yylineno << "): Object '" << objName << "' not defined." << endl;
                exit(1);
            }
            if (obj->category != "object" && obj->category != "istance") {
                cerr << "Semantic Error (Line " << yylineno << "): '" << objName << "' is not an object instance." << endl;
                exit(1);
            }

            symbol_info* member = table.find_in_class_scope(obj->type, memberName);
            if (!member) {
                cerr << "Semantic Error (Line " << yylineno << "): Class '" << obj->type << "' has no member named '" << memberName << "'." << endl;
                exit(1);
            }
            return member->type;
        }

        
        symbol_info* info = variable_search(name);
        if (!info) {
            cerr << "Semantic Error (Line " << yylineno << "): Identifier '" << name << "' is not defined." << endl;
            exit(1);
        }
        return info->type;
    }

    
    static string check_binary_op(string type1, string type2, string op) {
        if (type1 != type2) {
            cerr << "Semantic Error (Line " << yylineno << "): Type mismatch in expression '" << op 
                 << "'. Cannot operate between '" << type1 << "' and '" << type2 << "'." << endl;
            exit(1);
        }
        
        if (op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=" || op == "&&" || op == "||")
            return "bool";
        
        return type1; 
    }

    
    static void check_assignment(string lhsType, string rhsType) {
        if (lhsType != rhsType) {
            cerr << "Semantic Error (Line " << yylineno << "): Assignment mismatch. Cannot assign '" 
                 << rhsType << "' to '" << lhsType << "'." << endl;
            exit(1);
        }
    }

    
    static string check_function_call(string name, vector<string> argTypes) {
        symbol_info* func = nullptr;
        
        size_t pos = name.find(".");
        if(pos != string::npos) {
            string objName = name.substr(0, pos);
            string funcName = name.substr(pos + 1);
            symbol_info* obj = variable_search(objName);
            if(obj) func = table.find_in_class_scope(obj->type, funcName);
        } else {
            func = variable_search(name);
        }

        if (!func || func->category != "function") {
            cerr << "Semantic Error (Line " << yylineno << "): Function '" << name << "' is not defined." << endl;
            exit(1);
        }

        vector<string> expectedTypes = parse_param_types(func->more_info);
        
        if (expectedTypes.size() != argTypes.size()) {
            cerr << "Semantic Error (Line " << yylineno << "): Function '" << func->name << "' expects " 
                 << expectedTypes.size() << " arguments, but got " << argTypes.size() << "." << endl;
            exit(1);
        }

        for(size_t i=0; i<expectedTypes.size(); ++i) {
            if(expectedTypes[i] != argTypes[i]) {
                cerr << "Semantic Error (Line " << yylineno << "): Argument " << (i+1) << " type mismatch in call to '" 
                     << func->name << "'. Expected '" << expectedTypes[i] << "', got '" << argTypes[i] << "'." << endl;
                exit(1);
            }
        }

        return func->type;
    }
};

#endif