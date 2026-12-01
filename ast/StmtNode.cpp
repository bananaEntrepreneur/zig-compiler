
#include "StmtNode.h"
#include "DeclNode.h"
#include "ExprNode.h"

StmtNode* StmtNode::CreateStmtList(StmtNode* first) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_LIST;
    if (first) result->items.push_back(first);
    return result;
}

StmtNode* StmtNode::CreateEmptyStmtList() {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_LIST;
    return result;
}

StmtNode* StmtNode::AddToStmtList(StmtNode* list, StmtNode* stmt) {
    if (list && stmt) list->items.push_back(stmt);
    return list;
}

StmtNode* StmtNode::AddDeclToStmtList(StmtNode* list, DeclNode* decl) {
    if (list && decl) list->items.push_back(CreateVarDeclStmt(decl));
    return list;
}

StmtNode* StmtNode::CreateBlock(StmtNode* stmtList) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_BLOCK;
    if (stmtList) result->items = stmtList->items;
    return result;
}

StmtNode* StmtNode::CreateVarDeclStmt(DeclNode* decl) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_VAR_DECL;
    result->declaration = decl;
    return result;
}

StmtNode* StmtNode::CreateExprStmt(ExprNode* expr) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_EXPR;
    result->expression = expr;
    return result;
}

StmtNode* StmtNode::CreateAssignStmt(const std::string& op, ExprNode* left, ExprNode* right) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_ASSIGN;
    result->assignOperator = op;
    result->leftOperand = left;
    result->rightOperand = right;
    return result;
}

StmtNode* StmtNode::CreateReturnStmt(ExprNode* expr) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_RETURN;
    result->expression = expr;
    return result;
}

StmtNode* StmtNode::CreateBreakStmt() {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_BREAK;
    return result;
}

StmtNode* StmtNode::CreateContinueStmt() {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_CONTINUE;
    return result;
}

StmtNode* StmtNode::CreateIfStmt(ExprNode* condition, StmtNode* thenBranch, StmtNode* elseBranch) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_IF;
    result->condition = condition;
    result->thenBranch = thenBranch;
    result->elseBranch = elseBranch;
    return result;
}

StmtNode* StmtNode::CreateIfExprStmt(ExprNode* condition, ExprNode* thenExpression, StmtNode* elseBranch) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_IF;
    result->condition = condition;
    result->thenExpression = thenExpression;
    result->elseBranch = elseBranch;
    return result;
}

StmtNode* StmtNode::CreateWhileStmt(ExprNode* condition, StmtNode* body) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_WHILE;
    result->condition = condition;
    result->body = body;
    return result;
}

StmtNode* StmtNode::CreateWhileStmt(ExprNode* condition, StmtNode* continueAssign, StmtNode* body) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_WHILE;
    result->condition = condition;
    result->continueAssign = continueAssign;
    result->body = body;
    return result;
}

StmtNode* StmtNode::CreateWhileStmt(ExprNode* condition, ExprNode* continueExpression, StmtNode* body) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_WHILE;
    result->condition = condition;
    result->continueExpression = continueExpression;
    result->body = body;
    return result;
}

StmtNode* StmtNode::CreateForStmt(const std::string& variable, ExprNode* input, StmtNode* body) {
    StmtNode* result = new StmtNode();
    result->nodeType = ENUM_STMT_FOR;
    result->loopVariable = variable;
    result->forInput = input;
    result->body = body;
    return result;
}
