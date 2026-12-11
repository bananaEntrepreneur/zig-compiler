%token CONST VAR FN PUB ID PRIMITIVE_TYPE BUILTIN
%token IF ELSE WHILE FOR CONTINUE BREAK RETURN STRUCT ENUM
%token INT FLOAT CHAR STRING BOOL UNDEFINED VOID
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%token DOT_DOT
%token ERROR TRY CATCH

%nonassoc ELSE
%precedence IF_EXPR

%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN

%left OR
%left AND
%nonassoc '<' '>' LESS_EQUAL GREAT_EQUAL EQUAL NOT_EQUAL
%left CATCH
%left '+' '-'
%left '*' '/' '%'
%right UMINUS NOT TRY
%left '.' '(' '[' '{'

%precedence ';'
%%

program: decl_list
       ;

decl_list: %empty
         | decl_list decl
         ;
        
decl: var_decl ';'
    | fn_decl
    | PUB var_decl ';'
    | PUB fn_decl
    ;

var_decl: CONST ID '=' expr
        | CONST ID ':' type '=' expr
        | VAR ID '=' expr
        | VAR ID ':' type '=' expr
        ;

type: PRIMITIVE_TYPE
    | ID
    | array_type
    | container_type
    ;

array_type: '[' expr ']' PRIMITIVE_TYPE
          | '[' expr ']' ID
          | '[' expr ']' array_type
          ;

container_type: STRUCT '{' struct_members '}'
              | ENUM '{' enum_members '}'
              | ENUM '(' type ')' '{' enum_members '}'
              ;

enum_members: enum_field_list decl_list
            | enum_field_list enum_field
            ;

enum_field_list: %empty
               | enum_field_list enum_field ','
               ;

struct_members: struct_member_list
              | struct_member_list struct_field
              ;

struct_member_list: %empty
                  | struct_member_list struct_field ','
                  | struct_member_list decl
                  ;

enum_field: ID
          | ID '=' expr
          ;

struct_field: ID ':' type
            | ID ':' type '=' expr
            ;

fn_decl: FN ID '(' param_list_opt ')' type block
       | FN ID '(' param_list_opt ')' '!' type block
       | FN ID '(' param_list_opt ')' VOID block
       | FN ID '(' param_list_opt ')' '!' VOID block
       ;

param_list_opt: %empty
              | param_list
              ;

param_list: param
          | param_list ',' param
          ;

param: ID ':' type
     ;

expr: container_type
    | expr '.' ID
    | '.' ID
    | ERROR

    | expr OR expr
    | expr AND expr
    | expr EQUAL expr
    | expr NOT_EQUAL expr
    | expr '<' expr
    | expr '>' expr
    | expr LESS_EQUAL expr
    | expr GREAT_EQUAL expr
    | expr '+' expr
    | expr '-' expr
    | expr '*' expr
    | expr '/' expr
    | expr '%' expr
    | '-' expr %prec UMINUS
    | '!' expr %prec NOT
    | TRY expr

    | '(' expr ')'
    | ID
    | INT
    | FLOAT
    | CHAR
    | STRING
    | BOOL
    | UNDEFINED

    | expr '[' expr ']'
    | array_type positional_init_body
    | '.' positional_init_body
    
    | '.' named_init_body
    | ID named_init_body
    | ID '{' '}'

    | ID '(' arg_list_opt ')'
    | expr '.' ID '(' arg_list_opt ')'
    | BUILTIN '(' arg_list_opt ')'

    | IF '(' expr ')' expr ELSE expr %prec IF_EXPR

    | expr CATCH expr
    | expr CATCH '|' ID '|' expr %prec CATCH
    ;

positional_init_body: '{' '}'
         | '{' arg_list '}'
         | '{' arg_list ',' '}'
         ;

named_init_body: '{' field_init_list '}'
         | '{' field_init_list ',' '}'
         ;

field_init_list: field_init
               | field_init_list ',' field_init
               ;

field_init: '.' ID '=' expr
          ;

arg_list_opt: %empty
            | arg_list
            ;

arg_list: expr
        | arg_list ',' expr
        ;

block: '{' stmt_list '}'
     ;

stmt_list: %empty
         | stmt_list stmt
         | stmt_list var_decl ';'
         ;

stmt: expr ';'
    | assign ';'
    | RETURN ';'
    | RETURN expr ';'
    | BREAK ';'
    | CONTINUE ';'
    | block
    | if_stmt
    | while_stmt
    | for_stmt
    ;

assign: expr '=' expr
      | expr ADD_ASSIGN expr
      | expr SUB_ASSIGN expr
      | expr MUL_ASSIGN expr
      | expr DIV_ASSIGN expr
      | expr MOD_ASSIGN expr
      ;

while_stmt: WHILE '(' expr ')' stmt
          | WHILE '(' expr ')' ':' '(' assign ')' stmt
          | WHILE '(' expr ')' ':' '(' expr ')' stmt
          ;

for_stmt: FOR '(' for_input ')' '|' ID '|' stmt
        ;

for_input: expr
         | expr DOT_DOT expr
         ;

if_stmt: IF '(' expr ')' stmt
       | IF '(' expr ')' block ELSE stmt
       | IF '(' expr ')' assign ELSE stmt
       | IF '(' expr ')' expr ELSE stmt
       | IF '(' expr ')' RETURN expr ELSE stmt
       ;
