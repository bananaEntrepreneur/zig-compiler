%code requires {
    #include <string>
    #include <cstdio>

    #include "ast/ProgramNode.h"
    #include "ast/DeclNode.h"
    #include "ast/TypeNode.h"
    #include "ast/ExprNode.h"
    #include "ast/StmtNode.h"
}

%printer { if ($$) fprintf(yyo, "\"%s\"", $$->c_str()); } <StrVal>
%printer { fprintf(yyo, "%s", $$ ? "true" : "false"); } <BoolVal>
%printer { fprintf(yyo, "%lld", $$); } <IntVal>

%code {
    extern int yylex(void);
    extern int yylineno;
    void yyerror(const char* msg);

    ProgramNode* programRoot = nullptr;
}

%locations

%define parse.error verbose
%define parse.trace

%union {
    bool                BoolVal;
    long long           IntVal;
    std::string*        StrVal;
    ProgramNode*        Program;
    DeclNode*           Decl;
    TypeNode*           Type;
    ExprNode*           Expr;
    StmtNode*           Stmt;
}

%token PUB CONST VAR FN VOID STRUCT ENUM
%token IF ELSE WHILE FOR RETURN BREAK CONTINUE
%token TRY CATCH
%token OR AND EQUAL NOT_EQUAL LESS_EQUAL GREAT_EQUAL
%token ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%token DOT_DOT
%token UNDEFINED ERROR

%token <StrVal> ID FLOAT CHAR STRING PRIMITIVE_TYPE BUILTIN
%token <IntVal> INT
%token <BoolVal> BOOL

%type <Program> program

%type <Decl> decl_list decl var_decl fn_decl
%type <Decl> param_list param_list_opt param
%type <Decl> enum_members enum_field_list enum_field
%type <Decl> struct_members struct_member_list struct_field

%type <Type> type array_type container_type

%type <Expr> expr
%type <Expr> positional_init_body named_init_body
%type <Expr> field_init_list field_init
%type <Expr> arg_list_opt arg_list for_input

%type <Stmt> block stmt_list stmt assign
%type <Stmt> while_stmt for_stmt if_stmt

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

program: decl_list { $$ = programRoot = ProgramNode::Create("main", $1); }
       ;

decl_list: %empty           { $$ = DeclNode::CreateEmptyList(); }
         | decl_list decl   { $$ = DeclNode::AddToList($1, $2); }
         ;
        
decl: var_decl ';'          { $$ = $1; }
    | fn_decl               { $$ = $1; }
    | PUB var_decl ';'      { $2->setPublic(true); $$ = $2; }
    | PUB fn_decl           { $2->setPublic(true); $$ = $2; }
    ;

var_decl: CONST ID '=' expr            { $$ = DeclNode::CreateConstDecl(*$2, nullptr, $4); }
        | CONST ID ':' type '=' expr   { $$ = DeclNode::CreateConstDecl(*$2, $4, $6); }
        | VAR ID '=' expr              { $$ = DeclNode::CreateVarDecl(*$2, nullptr, $4); }
        | VAR ID ':' type '=' expr     { $$ = DeclNode::CreateVarDecl(*$2, $4, $6); }
        ;

type: PRIMITIVE_TYPE     { $$ = TypeNode::CreatePrimitiveType(*$1); }
    | ID                 { $$ = TypeNode::CreateNameType(*$1); }
    | array_type         { $$ = $1; }
    | container_type     { $$ = $1; }
    ;

array_type: '[' expr ']' PRIMITIVE_TYPE { $$ = TypeNode::CreateArrayType($2, TypeNode::CreatePrimitiveType(*$4)); }
          | '[' expr ']' ID             { $$ = TypeNode::CreateArrayType($2, TypeNode::CreateNameType(*$4)); }
          | '[' expr ']' array_type     { $$ = TypeNode::CreateArrayType($2, $4); }
          ;

container_type: STRUCT '{' struct_members '}'             { $$ = TypeNode::CreateStructType($3); }
              | ENUM '{' enum_members '}'                 { $$ = TypeNode::CreateEnumType(nullptr, $3); }
              | ENUM '(' type ')' '{' enum_members '}'    { $$ = TypeNode::CreateEnumType($3, $6); }
              ;

enum_members: enum_field_list decl_list    { $$ = DeclNode::CreateMembers(DeclNode::AddToList($1, $2)); }
            | enum_field_list enum_field   { $$ = DeclNode::CreateMembers(DeclNode::AddToList($1, $2)); }
            ;

enum_field_list: %empty                          { $$ = DeclNode::CreateEmptyList(); }
               | enum_field_list enum_field ','  { $$ = DeclNode::AddToList($1, $2); }
               ;

struct_members: struct_member_list              { $$ = $1; }            
              | struct_member_list struct_field { $$ = DeclNode::AddToList($1, $2); }
              ;

struct_member_list: %empty                              { $$ = DeclNode::CreateEmptyList(); }
                  | struct_member_list struct_field ',' { $$ = DeclNode::AddToList($1, $2); }
                  | struct_member_list decl             { $$ = DeclNode::AddToList($1, $2); }
                  ;

enum_field: ID          { $$ = DeclNode::CreateEnumField(*$1, nullptr); }
          | ID '=' expr { $$ = DeclNode::CreateEnumField(*$1, $3); }
          ;

struct_field: ID ':' type           { $$ = DeclNode::CreateStructField(*$1, $3, nullptr); }
            | ID ':' type '=' expr  { $$ = DeclNode::CreateStructField(*$1, $3, $5); }
            ;

fn_decl: FN ID '(' param_list_opt ')' type block        { $$ = DeclNode::CreateFnDecl(*$2, $4, $6, false, $7); }
       | FN ID '(' param_list_opt ')' '!' type block    { $$ = DeclNode::CreateFnDecl(*$2, $4, $7, true,  $8); }
       | FN ID '(' param_list_opt ')' VOID block        { $$ = DeclNode::CreateFnDecl(*$2, $4, nullptr, false, $7); }
       | FN ID '(' param_list_opt ')' '!' VOID block    { $$ = DeclNode::CreateFnDecl(*$2, $4, nullptr, true,  $8); }
       ;

param_list_opt: %empty      { $$ = DeclNode::CreateEmptyList(); }
              | param_list  { $$ = $1; }
              ;

param_list: param                   { $$ = DeclNode::CreateList($1); }
          | param_list ',' param    { $$ = DeclNode::AddToList($1, $3); }
          ;

param: ID ':' type  { $$ = DeclNode::CreateParamDecl(*$1, $3); }
     ;

expr: container_type        { $$ = ExprNode::CreateTypeExpr($1); }
    | expr '.' ID           { $$ = ExprNode::CreateFieldAccessExpr($1, *$3); }
    | '.' ID                { $$ = ExprNode::CreateFieldRefExpr(*$2); }
    | ERROR                 { $$ = ExprNode::CreateErrorExpr(); }

    | expr OR expr          { $$ = ExprNode::CreateBinaryExpr("or", $1, $3); }
    | expr AND expr         { $$ = ExprNode::CreateBinaryExpr("and", $1, $3); }
    | expr EQUAL expr       { $$ = ExprNode::CreateBinaryExpr("==", $1, $3); }
    | expr NOT_EQUAL expr   { $$ = ExprNode::CreateBinaryExpr("!=", $1, $3); }
    | expr '<' expr         { $$ = ExprNode::CreateBinaryExpr("<", $1, $3); }
    | expr '>' expr         { $$ = ExprNode::CreateBinaryExpr(">", $1, $3); }
    | expr LESS_EQUAL expr  { $$ = ExprNode::CreateBinaryExpr("<=", $1, $3); }
    | expr GREAT_EQUAL expr { $$ = ExprNode::CreateBinaryExpr(">=", $1, $3); }
    | expr '+' expr         { $$ = ExprNode::CreateBinaryExpr("+", $1, $3); }
    | expr '-' expr         { $$ = ExprNode::CreateBinaryExpr("-", $1, $3); }
    | expr '*' expr         { $$ = ExprNode::CreateBinaryExpr("*", $1, $3); }
    | expr '/' expr         { $$ = ExprNode::CreateBinaryExpr("/", $1, $3); }
    | expr '%' expr         { $$ = ExprNode::CreateBinaryExpr("%", $1, $3); }
    | '-' expr %prec UMINUS { $$ = ExprNode::CreateUnaryExpr("-", $2); }
    | '!' expr %prec NOT    { $$ = ExprNode::CreateUnaryExpr("!", $2); }
    | TRY expr              { $$ = ExprNode::CreateTryExpr($2); }


    | '(' expr ')'          { $$ = $2; }
    | ID                    { $$ = ExprNode::CreateNameExpr(*$1); }
    | INT                   { $$ = ExprNode::CreateIntLiteral($1); }
    | FLOAT                 { $$ = ExprNode::CreateFloatLiteral(std::stod(*$1)); }
    | CHAR                  { $$ = ExprNode::CreateCharLiteral(*$1); }
    | STRING                { $$ = ExprNode::CreateStringLiteral(*$1); }
    | BOOL                  { $$ = ExprNode::CreateBoolLiteral($1); }
    | UNDEFINED             { $$ = ExprNode::CreateUndefinedExpr(); }

    | expr '[' expr ']'     {$$ = ExprNode::CreateArrayAccessExpr($1, $3); }
    | array_type positional_init_body { $$ = ExprNode::CreateTypeInitExpr($1, $2); }
    | '.' positional_init_body { $$ = $2; }

    | '.' named_init_body   { $$ = $2; }
    | ID named_init_body    { $$ = ExprNode::CreateTypeInitExpr(TypeNode::CreateNameType(*$1), $2); }
    | ID '{' '}'            { $$ = ExprNode::CreateTypeInitExpr(TypeNode::CreateNameType(*$1), ExprNode::CreateNamedInit(nullptr)); }

    | ID '(' arg_list_opt ')'           { $$ = ExprNode::CreateCallExpr(ExprNode::CreateNameExpr(*$1), $3); }
    | expr '.' ID '(' arg_list_opt ')'  { $$ = ExprNode::CreateCallExpr(ExprNode::CreateFieldAccessExpr($1, *$3), $5); }
    | BUILTIN '(' arg_list_opt ')'      { $$ = ExprNode::CreateBuiltinCallExpr(*$1, $3); }

    | IF '(' expr ')' expr ELSE expr %prec IF_EXPR { $$ = ExprNode::CreateTernaryExpr($3, $5, $7); }

    | expr CATCH expr { $$ = ExprNode::CreateCatchExpr($1, $3); }
    | expr CATCH '|' ID '|' expr %prec CATCH { $$ = ExprNode::CreateCatchExpr($1, *$4, $6); }
    ;

positional_init_body: '{' '}'              { $$ = ExprNode::CreatePositionalInit(nullptr); }
                    | '{' arg_list '}'     { $$ = ExprNode::CreatePositionalInit($2); }
                    | '{' arg_list ',' '}' { $$ = ExprNode::CreatePositionalInit($2); }
                    ;

named_init_body: '{' field_init_list '}'    { $$ = ExprNode::CreateNamedInit($2); }
               | '{' field_init_list ',' '}'{ $$ = ExprNode::CreateNamedInit($2); }
               ;

field_init_list: field_init                      { $$ = ExprNode::CreateFieldInitList($1); }
               | field_init_list ',' field_init  { $$ = ExprNode::AddToFieldInitList($1, $3); }
               ;

field_init: '.' ID '=' expr { $$ = ExprNode::CreateFieldInit(*$2, $4); }
          ;

arg_list_opt: %empty    { $$ = ExprNode::CreateEmptyArgList(); }
            | arg_list  { $$ = $1; }
            ;

arg_list: expr              { $$ = ExprNode::CreateArgList($1); }
        | arg_list ',' expr { $$ = ExprNode::AddToArgList($1, $3); }
        ;

block: '{' stmt_list '}' { $$ = StmtNode::CreateBlock($2); }
     ;

stmt_list: %empty                 { $$ = StmtNode::CreateEmptyStmtList(); }
         | stmt_list stmt         { $$ = StmtNode::AddToStmtList($1, $2); }
         | stmt_list var_decl ';' { $$ = StmtNode::AddDeclToStmtList($1, $2); }
         ;

stmt: expr ';'          { $$ = StmtNode::CreateExprStmt($1); }
    | assign ';'        { $$ = $1; }
    | RETURN ';'        { $$ = StmtNode::CreateReturnStmt(nullptr); }
    | RETURN expr ';'   { $$ = StmtNode::CreateReturnStmt($2); }
    | BREAK ';'         { $$ = StmtNode::CreateBreakStmt(); }
    | CONTINUE ';'      { $$ = StmtNode::CreateContinueStmt(); }
    | block             { $$ = $1; }
    | if_stmt           { $$ = $1; }
    | while_stmt        { $$ = $1; }
    | for_stmt          { $$ = $1; }
    ;

assign: expr '=' expr         { $$ = StmtNode::CreateAssignStmt("=", $1, $3); }
      | expr ADD_ASSIGN expr  { $$ = StmtNode::CreateAssignStmt("+=", $1, $3); }
      | expr SUB_ASSIGN expr  { $$ = StmtNode::CreateAssignStmt("-=", $1, $3); }
      | expr MUL_ASSIGN expr  { $$ = StmtNode::CreateAssignStmt("*=", $1, $3); }
      | expr DIV_ASSIGN expr  { $$ = StmtNode::CreateAssignStmt("/=", $1, $3); }
      | expr MOD_ASSIGN expr  { $$ = StmtNode::CreateAssignStmt("%=", $1, $3); }
      ;

while_stmt: WHILE '(' expr ')' stmt                     { $$ = StmtNode::CreateWhileStmt($3, $5); }
          | WHILE '(' expr ')' ':' '(' assign ')' stmt  { $$ = StmtNode::CreateWhileStmt($3, $7, $9); }
          | WHILE '(' expr ')' ':' '(' expr ')' stmt    { $$ = StmtNode::CreateWhileStmt($3, $7, $9); }
          ;

for_stmt: FOR '(' for_input ')' '|' ID '|' stmt  { $$ = StmtNode::CreateForStmt(*$6, $3, $8); }
        ;

for_input: expr                { $$ = $1; }
         | expr DOT_DOT expr   { $$ = ExprNode::CreateBinaryExpr("..", $1, $3); }
         ;

if_stmt: IF '(' expr ')' stmt             { $$ = StmtNode::CreateIfStmt($3, $5, nullptr); }
       | IF '(' expr ')' block ELSE stmt  { $$ = StmtNode::CreateIfStmt($3, $5, $7); }
       | IF '(' expr ')' assign ELSE stmt { $$ = StmtNode::CreateIfStmt($3, $5, $7); }
       | IF '(' expr ')' expr ELSE stmt   { $$ = StmtNode::CreateIfExprStmt($3, $5, $7); }
       | IF '(' expr ')' RETURN expr ELSE stmt { $$ = StmtNode::CreateIfStmt($3, StmtNode::CreateReturnStmt($6), $8); }
       ;

%%

void yyerror(const char *msg) {
    std::fprintf(stderr, "%d: %s\n", yylineno, msg);
}