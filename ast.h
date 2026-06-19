#ifndef AST_H
#define AST_H

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include "id_list.h"
#include "semantic.h"

using namespace std;

extern table_management table;

class Value {
 public:
    int type;
    int integer_value;
    float float_value;
    bool bool_value;
    string string_value;

  Value() {
    type = -1;
    integer_value = 0;
    float_value = 0;
    bool_value = 0; 
    string_value = "";
  }
};

inline symbol_info * variable_search_ast(string name)
{
    symbol_table * t = table.current;
    while(t!=nullptr)
    {
        symbol_info * s = t->find_symbol(name);
        if(s != nullptr)
        {
            return s;
        }
        t=t->parent;
    }
    return nullptr;

}

class nod_ast{
public : 

   virtual Value eval() =0;
   virtual string get_type() = 0;
   
   virtual ~nod_ast() {}
};

class nod_int : public nod_ast {
public :
     int value ;

     nod_int(int v)
     {
        value = v;
     }

     Value eval() override
     {
        Value result;
        result.type=0;
        result.integer_value=value;
        return result;
     }

     string get_type() override { return "int"; }
};

class nod_float : public nod_ast {
public :
     float value ;

     nod_float(float v)
     {
        value = v;
     }

     Value eval() override
     {
        Value result;
        result.type=1;
        result.float_value=value;
        return result;
     }

     string get_type() override { return "float"; }
};

class nod_bool : public nod_ast {
public :
     bool value ;

     nod_bool(bool v)
     {
        value = v;
     }

     Value eval() override
     {
        Value result;
        result.type=2;
        result.bool_value=value;
        return result;
     }

     string get_type() override { return "bool"; }
};

class nod_string : public nod_ast {
public :
     string value;

     nod_string(string v)
     {
        value = v.substr(1, v.length() - 2); 
     }

     Value eval() override
     {
        Value result;
        result.type=3;
        result.string_value=value;
        return result;
     }

     string get_type() override { return "string"; }
};

class nod_id : public nod_ast {
public : 
  string name;

  nod_id(string n)
  {
    name=n;
  }
  
  string get_type() override {
      return Semantic::check_id(name);
  }

  Value eval() override {

    symbol_info * info = variable_search_ast(name);
    Value result;
    if(info == nullptr)
    {
        cout<<"Variabila "<<name<<" nu exista\n";
        return result;
    }
    if(info->type == "int")
    {
        result.type = 0;
        result.integer_value = stoi(info->value);
    }
    if(info->type == "float")
    {
        result.type = 1;
        result.float_value = stof(info->value);
    }
    if(info->type == "bool")
    {
        result.type = 2;
        if(info->value == "true")
           result.bool_value = true;
        else result.bool_value = false;
    }
    if(info->type == "string")
    {
        result.type = 3;
        result.string_value = info->value;
    }

    return result;
  }
};

class nod_func_call : public nod_ast {
public:
    string name;
    string retType;
    
    nod_func_call(string n, string t) {
        name = n;
        retType = t;
    }

    Value eval() override{
     Value v;
     return v;
   }

   string get_type() override { return retType; }
};

class nod_other : public nod_ast {
public :
   Value eval() override{
     Value v;
     return v;
   }
   string get_type() override { return "unknown"; }
};

class nod_unar : public nod_ast{
public : 
   nod_ast * child;
   string op;

   nod_unar(nod_ast * c , string o)
   {
    child=c;
    op=o;
   }

   Value eval() override{
    if(child == nullptr)
    {
        Value v;
        return v;
    }
    Value v = child->eval();
    if(op == "-")
    {
        if(v.type == 0)
        {
            v.integer_value = -v.integer_value;
        }
        else
        {
            v.float_value = -v.float_value;
        }
    }
    else if(op == "!")
    {
        v.bool_value = !v.bool_value;
    }
    return v;
   }

   string get_type() override {
       if(child) return child->get_type();
       return "unknown";
   }
};

class nod_print : public nod_ast {
 public : 
   nod_ast * expresie;
   nod_print(nod_ast * expr)
   {
    expresie=expr;
   }

   Value eval() override {
    Value v;
    if(expresie)
    {
        v=expresie->eval();
        if(v.type == 0)
        {
            cout<<v.integer_value<<endl;
        }
        else if(v.type == 1)
        {
            cout<<v.float_value<<endl;
        }
        else if(v.type == 2)
        {
            if(v.bool_value==true)
            {
                cout<<"true"<<endl;
            }
            else cout<<"false"<<endl;
        }
        else if(v.type == 3)
        {
            cout<<v.string_value<<endl;
        }
    }
    return v;
   }

   string get_type() override { return "void"; }
};

class nod_atribuire : public nod_ast {
public : 
   string variable_name;
   nod_ast * expresie;

   nod_atribuire(string name , nod_ast * expr)
   {
    variable_name=name;
    expresie = expr ;
    
    if(expr != nullptr) {
        string lhs = Semantic::check_id(name);
        string rhs = expr->get_type();
        Semantic::check_assignment(lhs, rhs);
    }
   }

   Value eval() override {

    if(!expresie)
    {
        Value v;
        return v;
    }

    Value result = expresie->eval();
    symbol_info * info = variable_search_ast(variable_name);
    
    if(info == nullptr)
    {
        int pos = -1;
        for(int i=0; i<variable_name.length(); i++)
        {
            if(variable_name[i] == '.')
            {
                pos = i;
                break;
            }
        }

        if(pos != -1)
        {
            string objName = variable_name.substr(0, pos);
            if(variable_search_ast(objName) != nullptr)
            {
                string deducedType = "int";
                if(result.type == 1) deducedType = "float";
                if(result.type == 2) deducedType = "bool";
                if(result.type == 3) deducedType = "string";
                
                table.add_variable(variable_name, deducedType, "0");
                info = variable_search_ast(variable_name);
            }
        }
    }

    if(info == nullptr)
    {
        cout<<"Nu s-a gasit variabila specificata: "<<variable_name<<"\n";
        return result;
    }

    if(info->type == "int") 
    {
       info->value = to_string(result.integer_value);
     }
    else if(info->type == "float")
     {
      info->value = to_string(result.float_value);
     }
    else if(info->type == "bool") 
    {
    info->value = result.bool_value ? "true" : "false";
    }
    else if(info->type == "string") 
    {
    info->value = result.string_value;
    }

    return result;
    
   }

   string get_type() override { return "void"; }

};

class binary_node : public nod_ast {
public : 

   nod_ast * left_child;
   nod_ast * right_child;
   string op;

   binary_node(nod_ast * left, nod_ast * right, string o)
   {
    left_child = left;
    right_child = right;
    op = o;
    
    if(left && right) {
        Semantic::check_binary_op(left->get_type(), right->get_type(), op);
    }
   }

   Value eval() override {
    if(left_child == nullptr || right_child == nullptr) {
        Value v; 
        return v;
    }

    Value left_value = left_child->eval();
    Value right_value = right_child->eval();
    Value result;

    if(op == "+") {
        if(left_value.type == 0) {
            result.type = 0;
            result.integer_value = left_value.integer_value + right_value.integer_value;
        }
        else if(left_value.type == 1) {
            result.type = 1;
            result.float_value = left_value.float_value + right_value.float_value;
        }
        else if(left_value.type == 3) {
            result.type = 3;
            result.string_value = left_value.string_value + right_value.string_value;
        }
    }
    
    else if(op == "-") {
        if(left_value.type == 0) {
            result.type = 0;
            result.integer_value = left_value.integer_value - right_value.integer_value;
        }
        else {
            result.type = 1;
            result.float_value = left_value.float_value - right_value.float_value;
        }
    }
    
    else if(op == "*") {
        if(left_value.type == 0) {
            result.type = 0;
            result.integer_value = left_value.integer_value * right_value.integer_value;
        }
        else {
            result.type = 1;
            result.float_value = left_value.float_value * right_value.float_value;
        }
    }
    
    else if(op == "/") {
        if(left_value.type == 0) {
            if(right_value.integer_value == 0) {
                cout << "Nu se poate face impartire la 0.\n";
                result.type = 0;
                result.integer_value = 0;
                return result;
            }
            result.type = 0;
            result.integer_value = left_value.integer_value / right_value.integer_value;
        }
        else {
            if(right_value.float_value == 0.0f) {
                cout << "Nu se poate face impartire la 0.\n";
                result.type = 1;
                result.float_value = 0.0f;
                return result;
            }
            result.type = 1;
            result.float_value = left_value.float_value / right_value.float_value;
        }
    }
    
    else if(op == "&&" || op == "||") {
        result.type = 2;
        if(op == "&&")
            result.bool_value = left_value.bool_value && right_value.bool_value;
        else
            result.bool_value = left_value.bool_value || right_value.bool_value;
    }
    
    else {
        result.type = 2;
        
        if(left_value.type == 0) {
            int l = left_value.integer_value;
            int r = right_value.integer_value;
            
            if(op == "<")  result.bool_value = (l < r);
            else if(op == "<=") result.bool_value = (l <= r);
            else if(op == ">")  result.bool_value = (l > r);
            else if(op == ">=") result.bool_value = (l >= r);
            else if(op == "==") result.bool_value = (l == r);
            else if(op == "!=") result.bool_value = (l != r);
        }
        else if(left_value.type == 1) {
            float l = left_value.float_value;
            float r = right_value.float_value;
            
            if(op == "<")  result.bool_value = (l < r);
            else if(op == "<=") result.bool_value = (l <= r);
            else if(op == ">")  result.bool_value = (l > r);
            else if(op == ">=") result.bool_value = (l >= r);
            else if(op == "==") result.bool_value = (l == r);
            else if(op == "!=") result.bool_value = (l != r);
        }
        else if(left_value.type == 2) {
            bool l = left_value.bool_value;
            bool r = right_value.bool_value;
            
            if(op == "==") result.bool_value = (l == r);
            else if(op == "!=") result.bool_value = (l != r);
        }
    }
    
    return result;
   }

   string get_type() override {
       if(left_child && right_child)
            return Semantic::check_binary_op(left_child->get_type(), right_child->get_type(), op);
       return "unknown";
   }
};


#endif