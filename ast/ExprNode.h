
#ifndef ZIG_COMPILER_EXPRNODE_H
#define ZIG_COMPILER_EXPRNODE_H

#include <string>
#include <vector>

#include "NodeId.h"

class TypeNode;

enum ExprNodeType {
    ENUM_EXPR_INT,
    ENUM_EXPR_FLOAT,
    ENUM_EXPR_BOOL,
    ENUM_EXPR_STRING,
    ENUM_EXPR_CHAR,
    ENUM_EXPR_NULL,

    ENUM_EXPR_NAME,

    ENUM_EXPR_UNARY,
    ENUM_EXPR_BINARY,
    ENUM_EXPR_TERNARY,

    ENUM_EXPR_CALL,
    ENUM_EXPR_FIELD_ACCESS,
    ENUM_EXPR_ARRAY_ACCESS,

    ENUM_EXPR_POSITIONAL_INIT,
    ENUM_EXPR_NAMED_INIT,
    ENUM_EXPR_FIELD_INIT,

    ENUM_EXPR_ARG_LIST,
    ENUM_EXPR_FIELD_INIT_LIST,

    ENUM_EXPR_ERROR,
    ENUM_EXPR_UNDEFINED,

    ENUM_EXPR_TRY,
    ENUM_EXPR_CATCH,

    ENUM_EXPR_BUILTIN_CALL,

    ENUM_EXPR_FIELD_REF,
    ENUM_EXPR_TYPE_EXPR,
    ENUM_EXPR_TYPE_INIT,
};

class ExprNode {
    friend class DotPrinter;

    int id;
    ExprNodeType nodeType;

    long long integerLiteral;
    bool boolLiteral;
    double floatLiteral;
    std::string stringLiteral;

    std::string name;
    std::string operatorName;

    ExprNode* unaryOperand = nullptr;

    ExprNode* leftOperand = nullptr;
    ExprNode* rightOperand = nullptr;

    ExprNode* condition = nullptr;
    ExprNode* trueExpression = nullptr;
    ExprNode* falseExpression = nullptr;

    ExprNode* callee = nullptr;
    std::vector<ExprNode*> arguments;

    ExprNode* object = nullptr;
    std::string fieldName;

    ExprNode* array = nullptr;
    ExprNode* index = nullptr;

    TypeNode* initType = nullptr;
    TypeNode* typeExpression = nullptr;

    std::vector<ExprNode*> positionalArguments;
    std::vector<ExprNode*> namedFields;

    ExprNode* fieldValue = nullptr;

    ExprNode* tryOperand = nullptr;

    ExprNode* catchOperand = nullptr;
    ExprNode* catchHandler = nullptr;
    std::string catchErrorName;

    std::string builtinName;
    std::string fieldReferenceName;

    std::vector<ExprNode*> items;

    ExprNode() { id = NextNodeId(); }

public:
    static ExprNode* CreateIntLiteral(long long value);
    static ExprNode* CreateFloatLiteral(const double value);
    static ExprNode* CreateBoolLiteral(const bool value);
    static ExprNode* CreateStringLiteral(const std::string& value);
    static ExprNode* CreateCharLiteral(const std::string& value);
    static ExprNode* CreateNullLiteral();

    static ExprNode* CreateNameExpr(const std::string& name);

    static ExprNode* CreateUnaryExpr(const std::string& op, ExprNode* operand);
    static ExprNode* CreateBinaryExpr(const std::string& op, ExprNode* left, ExprNode* right);
    static ExprNode* CreateTernaryExpr(ExprNode* condition, ExprNode* trueExpression, ExprNode* falseExpression);

    static ExprNode* CreateCallExpr(ExprNode* callee, ExprNode* arguments);
    static ExprNode* CreateBuiltinCallExpr(const std::string& name, ExprNode* arguments);

    static ExprNode* CreateFieldAccessExpr(ExprNode* object, const std::string& fieldName);
    static ExprNode* CreateFieldRefExpr(const std::string& name);
    static ExprNode* CreateArrayAccessExpr(ExprNode* array, ExprNode* index);

    static ExprNode* CreatePositionalInit(ExprNode* argList);
    static ExprNode* CreateNamedInit(ExprNode* fieldInitList);
    static ExprNode* CreateFieldInit(const std::string& name, ExprNode* value);
    static ExprNode* CreateTypeInitExpr(TypeNode* type, ExprNode* initializer);

    static ExprNode* CreateArgList(ExprNode* first);
    static ExprNode* CreateEmptyArgList();
    static ExprNode* AddToArgList(ExprNode* argList, ExprNode* arg);

    static ExprNode* CreateFieldInitList(ExprNode* first);
    static ExprNode* CreateEmptyFieldInitList();
    static ExprNode* AddToFieldInitList(ExprNode* list, ExprNode* field);

    static ExprNode* CreateErrorExpr();
    static ExprNode* CreateUndefinedExpr();

    static ExprNode* CreateTryExpr(ExprNode* operand);

    static ExprNode* CreateCatchExpr(ExprNode* operand, ExprNode* handler);
    static ExprNode* CreateCatchExpr(ExprNode* operand, const std::string& errorName, ExprNode* handler);

    static ExprNode* CreateTypeExpr(TypeNode* type);

    std::vector<ExprNode*>& getItems() { return items; }
    std::vector<ExprNode*>& getArguments() { return arguments; }
    std::vector<ExprNode*>& getPositionalArguments() { return positionalArguments; }
    std::vector<ExprNode*>& getNamedFields() { return namedFields; }
};

#endif // ZIG_COMPILER_EXPRNODE_H
