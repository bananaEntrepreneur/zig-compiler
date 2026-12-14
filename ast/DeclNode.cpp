#include "DeclNode.h"

DeclNode* DeclNode::CreateList(DeclNode* first) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_LIST;
    result->items.push_back(first);
    return result;
}

DeclNode* DeclNode::CreateEmptyList() {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_LIST;
    return result;
}

DeclNode* DeclNode::CreateConstDecl(const std::string& name, TypeNode* type, ExprNode* initValue) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_CONST;
    result->name = name;
    result->declType = type;
    result->initValue = initValue;
    return result;
}

DeclNode* DeclNode::CreateVarDecl(const std::string& name, TypeNode* type, ExprNode* initValue) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_VAR;
    result->name = name;
    result->declType = type;
    result->initValue = initValue;
    return result;
}

DeclNode* DeclNode::CreateFnDecl(const std::string& name, DeclNode* paramList,
                                 TypeNode* returnType, bool returnsError, StmtNode* body) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_FN;
    result->name = name;
    result->params = paramList->items;
    result->returnType = returnType;
    result->returnsError = returnsError;
    result->body = body;
    return result;
}

DeclNode* DeclNode::CreateParamDecl(const std::string& name, TypeNode* type) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_PARAM;
    result->name = name;
    result->declType = type;
    return result;
}

DeclNode* DeclNode::CreateStructField(const std::string& name, TypeNode* type, ExprNode* defaultValue) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_STRUCT_FIELD;
    result->name = name;
    result->declType = type;
    result->defaultValue = defaultValue;
    return result;
}

DeclNode* DeclNode::CreateEnumField(const std::string& name, ExprNode* value) {
    DeclNode* result = new DeclNode();
    result->nodeType = ENUM_DECL_ENUM_FIELD;
    result->name = name;
    result->initValue = value;
    return result;
}

DeclNode* DeclNode::AddToList(DeclNode* list, DeclNode* newElement) {
    list->items.push_back(newElement);
    return list;
}

DeclNode* DeclNode::AppendList(DeclNode* list, DeclNode* elements) {
    list->items.insert(list->items.end(), elements->items.begin(), elements->items.end());
    delete elements;
    return list;
}
