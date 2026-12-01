
#ifndef ZIG_COMPILER_STMTNODE_H
#define ZIG_COMPILER_STMTNODE_H

#include <string>
#include <vector>

#include "NodeId.h"

class ExprNode;
class DeclNode;
class DotPrinter;

enum StmtNodeType {
    ENUM_STMT_LIST,
    ENUM_STMT_BLOCK,
    ENUM_STMT_VAR_DECL,
    ENUM_STMT_EXPR,
    ENUM_STMT_ASSIGN,
    ENUM_STMT_RETURN,
    ENUM_STMT_BREAK,
    ENUM_STMT_CONTINUE,
    ENUM_STMT_IF,
    ENUM_STMT_WHILE,
    ENUM_STMT_FOR
};

class StmtNode {
    friend class DotPrinter;

    int id;
    StmtNodeType nodeType;

    std::vector<StmtNode*> items;
    DeclNode* declaration = nullptr;

    ExprNode* expression = nullptr;

    ExprNode* leftOperand = nullptr;
    ExprNode* rightOperand = nullptr;
    std::string assignOperator;

    ExprNode* condition = nullptr;
    StmtNode* thenBranch = nullptr;
    ExprNode* thenExpression = nullptr;
    StmtNode* elseBranch = nullptr;

    StmtNode* body = nullptr;
    StmtNode* continueAssign = nullptr;
    ExprNode* continueExpression = nullptr;

    std::string loopVariable;
    ExprNode* forInput = nullptr;

    StmtNode() { id = NextNodeId(); }

public:
    static StmtNode* CreateStmtList(StmtNode* first);
    static StmtNode* CreateEmptyStmtList();
    static StmtNode* AddToStmtList(StmtNode* list, StmtNode* stmt);
    static StmtNode* AddDeclToStmtList(StmtNode* list, DeclNode* decl);

    static StmtNode* CreateBlock(StmtNode* stmtList);
    static StmtNode* CreateVarDeclStmt(DeclNode* decl);

    static StmtNode* CreateExprStmt(ExprNode* expr);
    static StmtNode* CreateAssignStmt(const std::string& op, ExprNode* left, ExprNode* right);
    static StmtNode* CreateReturnStmt(ExprNode* expr);
    static StmtNode* CreateBreakStmt();
    static StmtNode* CreateContinueStmt();

    static StmtNode* CreateIfStmt(ExprNode* condition, StmtNode* thenBranch, StmtNode* elseBranch);
    static StmtNode* CreateIfExprStmt(ExprNode* condition, ExprNode* thenExpression, StmtNode* elseBranch);

    static StmtNode* CreateWhileStmt(ExprNode* condition, StmtNode* body);
    static StmtNode* CreateWhileStmt(ExprNode* condition, StmtNode* continueAssign, StmtNode* body);
    static StmtNode* CreateWhileStmt(ExprNode* condition, ExprNode* continueExpression, StmtNode* body);

    static StmtNode* CreateForStmt(const std::string& variable, ExprNode* input, StmtNode* body);

    std::vector<StmtNode*>& getItems() { return items; }
};

#endif // ZIG_COMPILER_STMTNODE_H
