#ifndef ZIG_COMPILER_DECLNODE_H
#define ZIG_COMPILER_DECLNODE_H
#include <string>
#include <vector>

#include "NodeId.h"

class TypeNode;
class ExprNode;
class StmtNode;

enum DeclNodeType {
    ENUM_DECL_LIST,
    ENUM_DECL_CONST,
    ENUM_DECL_VAR,
    ENUM_DECL_FN,
    ENUM_DECL_PARAM,
    ENUM_DECL_STRUCT_FIELD,
    ENUM_DECL_ENUM_FIELD,
};

class DeclNode {
    friend class DotPrinter;
    
    int id;
    DeclNodeType nodeType;

    bool isPublic = false;
    std::string name;
    TypeNode* declType = nullptr;
    ExprNode* initValue = nullptr;
    ExprNode* defaultValue = nullptr;

    std::vector<DeclNode*> params;
    TypeNode* returnType = nullptr;
    bool returnsError = false;
    StmtNode* body = nullptr;

    std::vector<DeclNode*> items;

    DeclNode() { id = NextNodeId(); }

public:
    static DeclNode* CreateList(DeclNode* first);
    static DeclNode* CreateEmptyList();

    static DeclNode* CreateConstDecl(const std::string& name, TypeNode* type, ExprNode* initValue);
    static DeclNode* CreateVarDecl(const std::string& name, TypeNode* type, ExprNode* initValue);

    static DeclNode* CreateFnDecl(const std::string& name, DeclNode* paramList,
                                  TypeNode* returnType, bool returnsError, StmtNode* body);

    static DeclNode* CreateParamDecl(const std::string& name, TypeNode* type);

    static DeclNode* CreateStructField(const std::string& name, TypeNode* type, ExprNode* defaultValue);
    static DeclNode* CreateEnumField(const std::string& name, ExprNode* value);

    static DeclNode* CreateMembers(DeclNode* memberList);

    static DeclNode* AddToList(DeclNode* list, DeclNode* newElement);

    std::vector<DeclNode*>& getItems()  { return items; }
    std::vector<DeclNode*>& getParams() { return params; }
    void setPublic(bool v)              { isPublic = v; }
};

#endif // ZIG_COMPILER_DECLNODE_H
