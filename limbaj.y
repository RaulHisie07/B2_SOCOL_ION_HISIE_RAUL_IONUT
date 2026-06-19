%{

#include <iostream>
#include <string>
#include <string.h>
#include "id_list.h"
#include "ast.h"
#include "semantic.h"
using namespace std;

extern int yylex();
extern int yylineno;
void yyerror(const char *s);


table_management table;
string curr_type;
string curr_func_name;
string curr_func_params;

%}

%code requires {
    #include <string> 
    #include "ast.h"
    #include <vector>
}

%union{
    int intVal;
    float floatVal;
    std::string* strVal;
    nod_ast * node;
    std::vector<nod_ast*> *node_list;
    std::vector<std::string>* typeList; //ion
}

%token CLASS MAIN CHECK LOOP PRINT FUNCTION ASSIGN BGIN END ARROW SND
%token EQ NEQ LE GE AND OR FALSE TRUE
%token <strVal> ID TYPE STR_VAL
%token <intVal> NR
%token <floatVal> NR_REAL

%type <node> expr expr_bool statement assignment function_call 
%type <strVal> lval
%type <node_list> standard_list 
%type <typeList> arguments_list

%left OR
%left AND
%left EQ NEQ
%left '<' '>' LE GE 
%left '+' '-'
%left '*' '/'
%right '!'
%nonassoc UMINUS

%start program

%%

program : global_declarations main_block 
        ;

global_declarations : global_declarations global_decl
                    |
                    ;
name_type : TYPE { curr_type = *$1; }
          | ID   { curr_type = *$1; }
          ;


global_decl : class_declaration
            | function_declaration
            | variable_declaration
            ;
        



class_declaration : CLASS ID 
                    {
                        table.add_class(*$2);
                        table.enter_scope("Class" + *$2);
                    }
                    BGIN class_body END 
                    {
                        table.exit_scope();
                    }
                    ;

class_body : members_list
           |
           ;

members_list : members_list member
             | member
             ;

member : variable_declaration
       | function_declaration
       ;

variable_declaration : TYPE ID ';'
                     { table.add_variable(*$2,*$1,"Unintitialized"); }

                     | TYPE ID ASSIGN expr ';'
                     { 
                        Semantic::check_assignment(*$1, $4->get_type()); 
                        Value v = $4->eval();
                        string valStr = "";

                         if(v.type == 0) 
                         {
                             valStr = to_string(v.integer_value);
                          }
                         else if(v.type == 1) 
                         {
                             valStr = to_string(v.float_value);
                         }
                        else if(v.type == 2) 
                        {
                          if(v.bool_value)
                          {
                           valStr = "true";
                          }
                           else
                          {
                           valStr = "false";
                          }
                        }
                         else if(v.type == 3) 
                        {
                           valStr = v.string_value;
                        }
    
                      table.add_variable(*$2, *$1, valStr);
                     }

                     | ID ID ';'
                     { table.add_object(*$2,*$1); }

                     | ID ID ASSIGN expr ';'
                     { table.add_object(*$2,*$1); }
                     ;
                    
function_declaration : FUNCTION ID
                       {
                          curr_func_name = *$2;
                          curr_func_params= "";
                          table.add_func(*$2,"unknown");
                          table.enter_scope("Function " + *$2);
                       }
                       '(' list_parameters ')' ARROW name_type 
                       {
                        table.update_in_parent(curr_func_name,curr_func_params);
                        table.update_func_type(curr_func_name,curr_type);
                       }
                        
                        BGIN function_body END
                        {
                         table.exit_scope();
                        } 
                        ;

list_parameters : list_param
                |
                ;
list_param : list_param ',' param
           | param
           ;

param : name_type ID
      {
        table.add_parameters(*$2,curr_type);
        if(curr_func_params!="")
           curr_func_params+=", ";
        curr_func_params+=curr_type + " " + *$2;
      } 
      ;



function_body : function_list ;

function_list : function_list statement
              | function_list variable_declaration
              |
              ;

main_block : MAIN
             {
                table.enter_scope("Main function");
             } 
             BGIN standard_list END
             {
                cout<<"Sintaxa este corecta."<<endl;
                cout<<"--------------------------------"<<endl;
                cout<<"Evaluare AST : "<<endl;

                for(nod_ast* n : *$4)
                {
                    if(n!=nullptr)
                      n->eval();
                }

                cout<<"--------------------------------"<<endl;
                delete $4;
                table.exit_scope();
             }
             ;

standard_list : standard_list statement
              {
                $$ = $1;
                if($2 != nullptr)
                {
                    $$->push_back($2);
                }
              }
              | 
              {
                $$ = new vector <nod_ast*> ();
              }
              ;

statement : assignment ';' { $$ = $1; }
          | function_call ';' { $$ = nullptr; }
          | CHECK '(' expr_bool ')' BGIN standard_list END
          {
            delete $6;
            $$ = nullptr;
          }
          | LOOP '(' expr_bool ')' BGIN standard_list END
          {
            delete $6;
            $$ = nullptr;
          }
          | PRINT '(' expr ')' ';' { $$ = new nod_print($3); }
          | SND expr ';' { $$ = nullptr; }
          ;

assignment : lval ASSIGN expr { $$ = new nod_atribuire(*$1, $3); }
           | lval ASSIGN expr_bool { $$ = new nod_atribuire(*$1, $3); }
           ;

lval : ID { $$ = $1; }
     | ID '.' ID { $$ = new string(*$1 + "." + *$3); }
     ;

function_call : ID '(' arguments_list ')' 
              { 
               
                string retType = Semantic::check_function_call(*$1, *$3);
                $$ = new nod_func_call(*$1, retType);
                delete $3;
               } 
              | ID '.' ID '(' arguments_list ')' 
              { 
               
                  string fullName = *$1 + "." + *$3;
                  string retType = Semantic::check_function_call(fullName, *$5);
                  
                  $$ = new nod_func_call(fullName, retType);
                  delete $5;
              }
              ;

arguments_list : arguments_list ',' expr
               {
                $$ = $1;
                   
                   $$->push_back($3->get_type());
               }
               | expr
               {
                $$ = new vector<string>();
                  
                   $$->push_back($1->get_type());
               }
               |
               {
                   $$ = new vector<string>();
               }
               ;

expr : expr '+' expr { $$ = new binary_node($1,$3,"+"); }
     | expr '-' expr { $$ = new binary_node($1,$3,"-"); }
     | expr '*' expr { $$ = new binary_node($1,$3,"*"); }
     | expr '/' expr { $$ = new binary_node($1,$3,"/"); }
     | '(' expr ')'  { $$ = $2;}
     | NR            { $$ = new nod_int($1); }
     | NR_REAL       { $$ = new nod_float($1); }
     | STR_VAL       { $$ = new nod_string(*$1); }
     | lval          { $$ = new nod_id(*$1); }
     | function_call { $$ = $1; } 
     | '-' expr %prec UMINUS { $$ = new nod_unar($2,"-"); }
     ;

expr_bool : '(' expr_bool ')' { $$ = $2; }
          | expr '<' expr { $$ = new binary_node($1,$3,"<"); }
          | expr '>' expr { $$ = new binary_node($1,$3,">"); }
          | expr LE expr  { $$ = new binary_node($1,$3,"<="); }
          | expr GE expr  { $$ = new binary_node($1,$3,">="); }
          | expr EQ expr  { $$ = new binary_node($1,$3,"=="); }
          | expr NEQ expr { $$ = new binary_node($1,$3,"!="); }
          | expr_bool AND expr_bool { $$ = new binary_node($1,$3,"&&"); }
          | expr_bool OR expr_bool  { $$ = new binary_node($1,$3,"||"); }
          | '!' expr_bool { $$ = new nod_unar($2,"!"); }
          | TRUE { $$ = new nod_bool(true); }
          | FALSE { $$ = new nod_bool(false); }
          ;
%% 

void yyerror(const char *s)
{
    cout<<"Eroare de sintaxa la linia " <<yylineno<<": "<<s<<endl;

}

int main(int argc,char ** argv)
{
    extern FILE* yyin;
    if(argc>1)
    {
        yyin=fopen(argv[1],"r");
        if(!yyin)
        {
            cerr<<"Nu se poate deschide fisierul "<<argv[1]<<endl;
            return 1;
        }
    }
    yyparse();
    return 0;
}
