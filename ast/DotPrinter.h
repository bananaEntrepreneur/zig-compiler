#ifndef ZIG_COMPILER_DOTPRINTER_H
#define ZIG_COMPILER_DOTPRINTER_H

#include <iostream>
#include <string>
#include <vector>

class ProgramNode;
class DeclNode;
class TypeNode;
class ExprNode;
class StmtNode;

class DotPrinter {
    static std::ostream* out;

    static const char* const COLOR_WHITE;
    static const char* const COLOR_EXPR;
    static const char* const COLOR_STMT;
    static const char* const COLOR_TYPE;
    static const char* const COLOR_DECL;

    static const char* const SHAPE_BOX;
    static const char* const SHAPE_ELLIPSE;

    static void Node(int id, const std::string& label, const char* shape = SHAPE_BOX, const char* fillColor = COLOR_WHITE);
    static void Edge(int from, int to, const std::string& label = "");
    static std::string Escape(const std::string& text);

    static int PrintNode(ProgramNode* p);
    static int PrintNode(DeclNode* d);
    static int PrintNode(TypeNode* t);
    static int PrintNode(ExprNode* e);
    static int PrintNode(StmtNode* s);

    static int Link(int from, ProgramNode* node, const std::string& label = "");
    static int Link(int from, DeclNode* node, const std::string& label = "");
    static int Link(int from, TypeNode* node, const std::string& label = "");
    static int Link(int from, ExprNode* node, const std::string& label = "");
    static int Link(int from, StmtNode* node, const std::string& label = "");

    static void LinkList(int from, const std::vector<DeclNode*>& nodes, const std::string& label = "");
    static void LinkList(int from, const std::vector<ExprNode*>& nodes, const std::string& label = "");
    static void LinkList(int from, const std::vector<StmtNode*>& nodes, const std::string& label = "");
    static void LinkArguments(int from, const std::vector<ExprNode*>& arguments);

public:
    static void Print(ProgramNode* root, std::ostream& stream);
};

#endif