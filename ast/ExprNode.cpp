
#include "ExprNode.h"

ExprNode* ExprNode::CreateIntLiteral(const std::string& value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_INT;
    result->literalValue = value;
    return result;
}

ExprNode* ExprNode::CreateFloatLiteral(const std::string& value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FLOAT;
    result->literalValue = value;
    return result;
}

ExprNode* ExprNode::CreateBoolLiteral(const std::string& value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_BOOL;
    result->literalValue = value;
    return result;
}

ExprNode* ExprNode::CreateStringLiteral(const std::string& value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_STRING;
    result->literalValue = value;
    return result;
}

ExprNode* ExprNode::CreateCharLiteral(const std::string& value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_CHAR;
    result->literalValue = value;
    return result;
}

ExprNode* ExprNode::CreateNullLiteral() {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_NULL;
    return result;
}

ExprNode* ExprNode::CreateNameExpr(const std::string& name) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_NAME;
    result->name = name;
    return result;
}

ExprNode* ExprNode::CreateUnaryExpr(const std::string& op, ExprNode* operand) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_UNARY;
    result->operatorName = op;
    result->unaryOperand = operand;
    return result;
}

ExprNode* ExprNode::CreateBinaryExpr(const std::string& op, ExprNode* left, ExprNode* right) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_BINARY;
    result->operatorName = op;
    result->leftOperand = left;
    result->rightOperand = right;
    return result;
}

ExprNode* ExprNode::CreateTernaryExpr(ExprNode* condition, ExprNode* trueExpression, ExprNode* falseExpression) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_TERNARY;
    result->condition = condition;
    result->trueExpression = trueExpression;
    result->falseExpression = falseExpression;
    return result;
}

ExprNode* ExprNode::CreateCallExpr(ExprNode* callee, ExprNode* arguments) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_CALL;
    result->callee = callee;

    if (arguments != nullptr)
        result->arguments = arguments->items;

    return result;
}

ExprNode* ExprNode::CreateBuiltinCallExpr(const std::string& name, ExprNode* arguments) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_BUILTIN_CALL;
    result->builtinName = name;

    if (arguments != nullptr)
        result->arguments = arguments->items;

    return result;
}

ExprNode* ExprNode::CreateFieldAccessExpr(ExprNode* object, const std::string& fieldName) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FIELD_ACCESS;
    result->object = object;
    result->fieldName = fieldName;
    return result;
}

ExprNode* ExprNode::CreateFieldRefExpr(const std::string& name) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FIELD_REF;
    result->fieldReferenceName = name;
    return result;
}

ExprNode* ExprNode::CreateArrayAccessExpr(ExprNode* array, ExprNode* index) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_ARRAY_ACCESS;
    result->array = array;
    result->index = index;
    return result;
}

ExprNode* ExprNode::CreatePositionalInit(ExprNode* argList) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_POSITIONAL_INIT;

    if (argList != nullptr)
        result->positionalArguments = argList->items;

    return result;
}

ExprNode* ExprNode::CreateNamedInit(ExprNode* fieldInitList) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_NAMED_INIT;

    if (fieldInitList != nullptr)
        result->namedFields = fieldInitList->items;

    return result;
}

ExprNode* ExprNode::CreateFieldInit(const std::string& name, ExprNode* value) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FIELD_INIT;
    result->fieldName = name;
    result->fieldValue = value;
    return result;
}

ExprNode* ExprNode::CreateTypeInitExpr(TypeNode* type, ExprNode* initializer) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_TYPE_INIT;
    result->initType = type;

    if (initializer != nullptr) {
        result->positionalArguments = initializer->positionalArguments;
        result->namedFields = initializer->namedFields;
    }

    return result;
}

ExprNode* ExprNode::CreateArgList(ExprNode* first) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_ARG_LIST;

    if (first != nullptr)
        result->items.push_back(first);

    return result;
}

ExprNode* ExprNode::CreateEmptyArgList() {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_ARG_LIST;
    return result;
}

ExprNode* ExprNode::AddToArgList(ExprNode* argList, ExprNode* arg) {
    argList->items.push_back(arg);
    return argList;
}

ExprNode* ExprNode::CreateFieldInitList(ExprNode* first) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FIELD_INIT_LIST;

    if (first != nullptr)
        result->items.push_back(first);

    return result;
}

ExprNode* ExprNode::CreateEmptyFieldInitList() {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_FIELD_INIT_LIST;
    return result;
}

ExprNode* ExprNode::AddToFieldInitList(ExprNode* list, ExprNode* field) {
    list->items.push_back(field);
    return list;
}

ExprNode* ExprNode::CreateErrorExpr() {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_ERROR;
    return result;
}

ExprNode* ExprNode::CreateUndefinedExpr() {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_UNDEFINED;
    return result;
}

ExprNode* ExprNode::CreateTryExpr(ExprNode* operand) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_TRY;
    result->tryOperand = operand;
    return result;
}

ExprNode* ExprNode::CreateCatchExpr(ExprNode* operand, ExprNode* handler) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_CATCH;
    result->catchOperand = operand;
    result->catchHandler = handler;
    return result;
}

ExprNode* ExprNode::CreateCatchExpr(ExprNode* operand, const std::string& errorName, ExprNode* handler) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_CATCH;
    result->catchOperand = operand;
    result->catchErrorName = errorName;
    result->catchHandler = handler;
    return result;
}

ExprNode* ExprNode::CreateTypeExpr(TypeNode* type) {
    ExprNode* result = new ExprNode();
    result->nodeType = ENUM_EXPR_TYPE_EXPR;
    result->typeExpression = type;
    return result;
}
