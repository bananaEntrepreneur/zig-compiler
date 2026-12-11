#include "DotPrinter.h"

#include "ProgramNode.h"
#include "DeclNode.h"
#include "TypeNode.h"
#include "ExprNode.h"
#include "StmtNode.h"

std::ostream* DotPrinter::out = nullptr;

const char* const DotPrinter::COLOR_WHITE = "white";
const char* const DotPrinter::COLOR_EXPR = "#FFF3B0";
const char* const DotPrinter::COLOR_STMT = "#CFE8FF";
const char* const DotPrinter::COLOR_TYPE = "#D5F0D5";
const char* const DotPrinter::COLOR_DECL = "#FFE0B8";

const char* const DotPrinter::SHAPE_BOX = "box";
const char* const DotPrinter::SHAPE_ELLIPSE = "ellipse";

void DotPrinter::Print(ProgramNode* root, std::ostream& stream) {
    out = &stream;
    *out << "digraph AST {\n";
    *out << "    node [shape=box];\n";
    if (root) PrintNode(root);
    *out << "}\n";
}

void DotPrinter::Node(int id, const std::string& label, const char* shape, const char* fillColor) {
    *out << "    n" << id << " [label=\"" << Escape(label)
         << "\", shape=" << shape << ", style=filled, fillcolor=\"" << fillColor << "\"];\n";
}

void DotPrinter::Edge(int from, int to, const std::string& label) {
    *out << "    n" << from << " -> n" << to;
    if (!label.empty()) *out << " [label=\"" << Escape(label) << "\"]";
    *out << ";\n";
}

std::string DotPrinter::Escape(const std::string& text) {
    std::string result;
    for (char c : text) {
        if (c == '"' || c == '\\') {
            result += '\\';
            result += c;
        } else if (c == '\n') {
            result += "\\n";
        } else if (c != '\r') {
            result += c;
        }
    }
    return result;
}

int DotPrinter::Link(int from, ProgramNode* node, const std::string& label) {
    if (!node) return -1;
    int id = PrintNode(node);
    Edge(from, id, label);
    return id;
}

int DotPrinter::Link(int from, DeclNode* node, const std::string& label) {
    if (!node) return -1;
    int id = PrintNode(node);
    Edge(from, id, label);
    return id;
}

int DotPrinter::Link(int from, TypeNode* node, const std::string& label) {
    if (!node) return -1;
    int id = PrintNode(node);
    Edge(from, id, label);
    return id;
}

int DotPrinter::Link(int from, ExprNode* node, const std::string& label) {
    if (!node) return -1;
    int id = PrintNode(node);
    Edge(from, id, label);
    return id;
}

int DotPrinter::Link(int from, StmtNode* node, const std::string& label) {
    if (!node) return -1;
    int id = PrintNode(node);
    Edge(from, id, label);
    return id;
}

void DotPrinter::LinkList(int from, const std::vector<DeclNode*>& nodes, const std::string& label) {
    for (auto* node : nodes) Link(from, node, label);
}

void DotPrinter::LinkList(int from, const std::vector<ExprNode*>& nodes, const std::string& label) {
    for (auto* node : nodes) Link(from, node, label);
}

void DotPrinter::LinkList(int from, const std::vector<StmtNode*>& nodes, const std::string& label) {
    for (auto* node : nodes) Link(from, node, label);
}

void DotPrinter::LinkArguments(int from, const std::vector<ExprNode*>& arguments) {
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        Link(from, arguments[i], "argument " + std::to_string(i + 1));
    }
}

int DotPrinter::PrintNode(ProgramNode* p) {
    Node(p->id, p->name.empty() ? "program" : "program: " + p->name, SHAPE_BOX, COLOR_DECL);
    Link(p->id, p->decls, "declarations");
    return p->id;
}

int DotPrinter::PrintNode(DeclNode* d) {
    switch (d->nodeType) {
        case ENUM_DECL_LIST:
            Node(d->id, "declarations", SHAPE_BOX, COLOR_DECL);
            LinkList(d->id, d->items);
            break;

        case ENUM_DECL_CONST:
            Node(d->id, std::string(d->isPublic ? "pub const: " : "const: ") + d->name, SHAPE_BOX, COLOR_DECL);
            Link(d->id, d->declType, "type");
            Link(d->id, d->initValue, "value");
            break;

        case ENUM_DECL_VAR:
            Node(d->id, std::string(d->isPublic ? "pub var: " : "var: ") + d->name, SHAPE_BOX, COLOR_DECL);
            Link(d->id, d->declType, "type");
            Link(d->id, d->initValue, "value");
            break;

        case ENUM_DECL_FN: {
            std::string label = std::string(d->isPublic ? "pub fn: " : "fn: ") + d->name;
            if (d->returnsError && !d->returnType) label += " -> !void";
            Node(d->id, label, SHAPE_BOX, COLOR_DECL);
            for (std::size_t i = 0; i < d->params.size(); ++i) {
                Link(d->id, d->params[i], "param " + std::to_string(i + 1));
            }
            Link(d->id, d->returnType, d->returnsError ? "return type (!)" : "return type");
            Link(d->id, d->body, "body");
            break;
        }

        case ENUM_DECL_PARAM:
            Node(d->id, "parameter: " + d->name, SHAPE_BOX, COLOR_DECL);
            Link(d->id, d->declType, "type");
            break;

        case ENUM_DECL_STRUCT_FIELD:
            Node(d->id, "struct field: " + d->name, SHAPE_BOX, COLOR_DECL);
            Link(d->id, d->declType, "type");
            Link(d->id, d->defaultValue, "default");
            break;

        case ENUM_DECL_ENUM_FIELD:
            Node(d->id, "enum field: " + d->name, SHAPE_BOX, COLOR_DECL);
            Link(d->id, d->initValue, "value");
            break;
    }

    return d->id;
}

int DotPrinter::PrintNode(TypeNode* t) {
    switch (t->nodeType) {
        case ENUM_TYPE_PRIMITIVE:
            Node(t->id, "primitive type: " + t->name, SHAPE_BOX, COLOR_TYPE);
            break;

        case ENUM_TYPE_NAME:
            Node(t->id, "type: " + t->name, SHAPE_BOX, COLOR_TYPE);
            break;

        case ENUM_TYPE_ARRAY:
            Node(t->id, "array type", SHAPE_BOX, COLOR_TYPE);
            Link(t->id, t->arraySize, "size");
            Link(t->id, t->elementType, "element type");
            break;

        case ENUM_TYPE_STRUCT:
            Node(t->id, "struct", SHAPE_BOX, COLOR_TYPE);
            Link(t->id, t->members, "members");
            break;

        case ENUM_TYPE_ENUM:
            Node(t->id, "enum", SHAPE_BOX, COLOR_TYPE);
            Link(t->id, t->enumBaseType, "base type");
            Link(t->id, t->members, "members");
            break;
    }

    return t->id;
}

int DotPrinter::PrintNode(ExprNode* e) {
    switch (e->nodeType) {
        case ENUM_EXPR_INT:
            Node(e->id, "int: " + std::to_string(e->integerLiteral), SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_FLOAT:
            Node(e->id, "float: " + std::to_string(e->floatLiteral), SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_BOOL:
            Node(e->id, std::string("bool: ") + (e->boolLiteral ? "true" : "false"), SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_STRING:
            Node(e->id, "string: \"" + e->stringLiteral + "\"", SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_CHAR:
            Node(e->id, "char: '" + e->stringLiteral + "'", SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_NULL:
            Node(e->id, "null", SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_NAME:
            Node(e->id, "name: " + e->name, SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_UNARY:
            Node(e->id, "unary: " + e->operatorName, SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->unaryOperand, "operand");
            break;

        case ENUM_EXPR_BINARY:
            Node(e->id, "binary: " + e->operatorName, SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->leftOperand, "left");
            Link(e->id, e->rightOperand, "right");
            break;

        case ENUM_EXPR_TERNARY:
            Node(e->id, "ternary", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->condition, "condition");
            Link(e->id, e->trueExpression, "true");
            Link(e->id, e->falseExpression, "false");
            break;

        case ENUM_EXPR_CALL:
            Node(e->id, "call", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->callee, "callee");
            LinkArguments(e->id, e->arguments);
            break;

        case ENUM_EXPR_FIELD_ACCESS:
            Node(e->id, "field access: " + e->fieldName, SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->object, "object");
            break;

        case ENUM_EXPR_ARRAY_ACCESS:
            Node(e->id, "array access", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->array, "array");
            Link(e->id, e->index, "index");
            break;

        case ENUM_EXPR_POSITIONAL_INIT:
            Node(e->id, "positional initializer", SHAPE_BOX, COLOR_EXPR);
            LinkArguments(e->id, e->positionalArguments);
            break;

        case ENUM_EXPR_NAMED_INIT:
            Node(e->id, "named initializer", SHAPE_BOX, COLOR_EXPR);
            LinkList(e->id, e->namedFields, "field");
            break;

        case ENUM_EXPR_FIELD_INIT:
            Node(e->id, "field initializer: " + e->fieldName, SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->fieldValue, "value");
            break;

        case ENUM_EXPR_ARG_LIST:
            Node(e->id, "argument list", SHAPE_BOX, COLOR_EXPR);
            LinkList(e->id, e->items, "item");
            break;

        case ENUM_EXPR_FIELD_INIT_LIST:
            Node(e->id, "field initializer list", SHAPE_BOX, COLOR_EXPR);
            LinkList(e->id, e->items, "item");
            break;

        case ENUM_EXPR_ERROR:
            Node(e->id, "error", SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_UNDEFINED:
            Node(e->id, "undefined", SHAPE_ELLIPSE, COLOR_WHITE);
            break;

        case ENUM_EXPR_TRY:
            Node(e->id, "try", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->tryOperand, "operand");
            break;

        case ENUM_EXPR_CATCH:
            Node(e->id, e->catchErrorName.empty() ? "catch" : "catch: " + e->catchErrorName, SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->catchOperand, "operand");
            Link(e->id, e->catchHandler, "handler");
            break;

        case ENUM_EXPR_BUILTIN_CALL:
            Node(e->id, "builtin: " + e->builtinName, SHAPE_BOX, COLOR_EXPR);
            LinkArguments(e->id, e->arguments);
            break;

        case ENUM_EXPR_FIELD_REF:
            Node(e->id, "field reference: " + e->fieldReferenceName, SHAPE_BOX, COLOR_EXPR);
            break;

        case ENUM_EXPR_TYPE_EXPR:
            Node(e->id, "type expression", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->typeExpression, "type");
            break;

        case ENUM_EXPR_TYPE_INIT:
            Node(e->id, "type initializer", SHAPE_BOX, COLOR_EXPR);
            Link(e->id, e->initType, "type");
            LinkArguments(e->id, e->positionalArguments);
            LinkList(e->id, e->namedFields, "field");
            break;
    }

    return e->id;
}

int DotPrinter::PrintNode(StmtNode* s) {
    switch (s->nodeType) {
        case ENUM_STMT_LIST:
            Node(s->id, "statement list", SHAPE_BOX, COLOR_STMT);
            LinkList(s->id, s->items, "statement");
            break;

        case ENUM_STMT_BLOCK:
            Node(s->id, "block", SHAPE_BOX, COLOR_STMT);
            LinkList(s->id, s->items, "statement");
            break;

        case ENUM_STMT_VAR_DECL:
            Node(s->id, "variable declaration", SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->declaration, "declaration");
            break;

        case ENUM_STMT_EXPR:
            Node(s->id, "expression statement", SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->expression, "expression");
            break;

        case ENUM_STMT_ASSIGN:
            Node(s->id, "assignment: " + s->assignOperator, SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->leftOperand, "left");
            Link(s->id, s->rightOperand, "right");
            break;

        case ENUM_STMT_RETURN:
            Node(s->id, "return", SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->expression, "value");
            break;

        case ENUM_STMT_BREAK:
            Node(s->id, "break", SHAPE_BOX, COLOR_STMT);
            break;

        case ENUM_STMT_CONTINUE:
            Node(s->id, "continue", SHAPE_BOX, COLOR_STMT);
            break;

        case ENUM_STMT_IF:
            Node(s->id, "if", SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->condition, "condition");
            Link(s->id, s->thenBranch, "then");
            Link(s->id, s->thenExpression, "then expression");
            Link(s->id, s->elseBranch, "else");
            break;

        case ENUM_STMT_WHILE:
            Node(s->id, "while", SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->condition, "condition");
            Link(s->id, s->continueAssign, "continue assignment");
            Link(s->id, s->continueExpression, "continue expression");
            Link(s->id, s->body, "body");
            break;

        case ENUM_STMT_FOR:
            Node(s->id, "for: " + s->loopVariable, SHAPE_BOX, COLOR_STMT);
            Link(s->id, s->forInput, "input");
            Link(s->id, s->body, "body");
            break;
    }

    return s->id;
}
