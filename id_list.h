#ifndef ID_LIST_H
#define ID_LIST_H

#include <iostream> 
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

struct symbol_info{

    string name;
    string type;
    string value;
    string category;
    string more_info;
};

class symbol_table {
   public:
     string scope_name;
     symbol_table * parent;

     vector<symbol_info> symbols;
     symbol_table(string name, symbol_table * parent_scope = nullptr) : scope_name(name),parent(parent_scope) {}

     
     void add_symbol(string name, string type, string value, string category,string extra = "")
     {
        symbol_info informations={ name , type , value , category , extra } ;

        for(auto &s : symbols)
        {
            if(s.name == name)
            {
                s=informations;
                return ;
            }
        }
        symbols.push_back(informations);

     }
      


     symbol_info* find_symbol(string name)
      {
            for(int i=0;i<symbols.size();i++)
            {
                if(symbols[i].name == name)
                {
                    return &symbols[i];
                }
            }
            return nullptr;
            
      }


      void print_table(ofstream & out)
      {
        out << "\n------------------------------------------------"<<endl;
        out << "Symbol table: "<< scope_name<<endl;
        out << "------------------------------------------------"<<endl;

        if(parent)
        {
            out<<"Parent scope: "<<parent->scope_name<<endl;
        }
        else
        {
            out<<"Parent scope: None(Global)"<<endl;
        }

        out << "-----------------------------------------------"<<endl;
        out << left << setw(20)<<"Name"
            << setw(15) << "Type"
            << setw(20) << "Value/Params"
            << setw(20) << "Category" << endl;
        out << "-----------------------------------------------"<<endl;

        for(const auto& s:symbols)
        {
            string information;
            if(s.category=="function")
            {
                information=s.more_info;
            }
            else
            {
                information=s.value;
            }
            out << left << setw(20)<<s.name
            << setw(15) << s.type
            << setw(20) << information
            << setw(20) << s.category << endl;
        

        }
        out << "-----------------------------------------------\n"<<endl;
        
      }


};


class table_management
{

public : 
   symbol_table * current;
   ofstream outFile;

   // Vector pentru a retine toate scopurile (necesar pt verificari in clase)
   vector<symbol_table*> all_scopes;

   table_management()
   {
    outFile.open("tables.txt");
    current = new symbol_table("Global scope");
    all_scopes.push_back(current);
   }

   ~table_management()
   {
    if(current && current->parent==nullptr)
    {
       current->print_table(outFile);
    }
    outFile.close();
   }

   void enter_scope(string name)
   {
    symbol_table* new_scope = new symbol_table(name,current);
    current = new_scope;
    all_scopes.push_back(new_scope);
   }

   void exit_scope()
   {
    if(current)
    {
        current->print_table(outFile);
        current=current->parent;
    }
   }

   void add_variable(string name, string type , string value)
   {
    if(current)
    {
        check_duplicate(name);
        current->add_symbol(name,type,value,"variable");
    }
   }
   
   //ion
   void check_duplicate(string name) {
       if(current) {
           for(const auto& s : current->symbols) {
               if(s.name == name) {
                   cerr << "Semantic Error: Identifier '" << name << "' is already defined in scope " << current->scope_name << endl;
                   exit(1);
               }
           }
       }
   }

   void add_object(string name, string type)
   {
    if(current)
    {  
        check_duplicate(name);
        current->add_symbol(name,type,"istance","object");
    }
   }

   void add_func(string name , string return_type)
   {
    if(current)
    {
        check_duplicate(name);
        current->add_symbol(name,return_type,"-","function","()");
    }
   }

   void update_in_parent(string name , string parameters)
   {
    if(current && current->parent!=nullptr)
    {
        symbol_info * s = current->parent->find_symbol(name);
        if(s!=nullptr)
        {
            s->more_info="(" + parameters + ")";
        }
    }
   }

   void update_func_type(string name, string new_type)
   {
    if(current && current->parent!=nullptr)
    {
        symbol_info * s = current->parent->find_symbol(name);
        if(s!=nullptr)
        {
            s->type=new_type;
        }
    }
   }

   void add_parameters(string name, string type)
   {
    if(current)
    {
        current->add_symbol(name,type,"-","parameter");
    }
   }

    void add_class(string name)
    {
        if(current)
        {
            check_duplicate(name);
            current->add_symbol(name,"class","-","class");
        }
    }

    //ion
    symbol_info* find_in_class_scope(string className, string memberName) {
       string scopeName = "Class" + className;
       for(auto scope : all_scopes) {
           if(scope->scope_name == scopeName) {
               return scope->find_symbol(memberName);
           }
       }
       return nullptr;
   }
};

#endif