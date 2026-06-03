//ast.hpp
//抽象语法节点定义

#pragma once
#include <memory>
#include <string>
using namespace std;
//访问虚类
class Visitor;

class BaseAST;

class CompUnit;
class FuncDef;
class FuncType;

class Stmt;
class BlockStmt;
class   RetStmt;
class Expr;
class  IdentExpr;
class NumberExpr;

class Visitor{
public:
    virtual void visit(const CompUnit&)=0;
    virtual void visit(const FuncDef&)=0;
    virtual void visit(const FuncType&)=0;
    //Stmt
    virtual void visit(const BlockStmt&)=0;
    virtual void visit(const RetStmt&)=0;
    //Expr
    virtual void visit(const NumberExpr&)=0;
    virtual void visit(const IdentExpr&)=0;
};


// 所有 AST 的基类
class BaseAST {
public:
    virtual void accept(Visitor&) = 0;
    virtual ~BaseAST() = default;
};




class Expr : public BaseAST {
public:
};
class Stmt : public BaseAST {
public:
};


class IdentExpr : public Expr {
public:
    string name;
    void accept(Visitor& v) override {v.visit(*this);}
    ~IdentExpr() override = default;
};

class NumberExpr : public Expr {
public:
    int value;
    void accept(Visitor& v) override {v.visit(*this);}
    ~NumberExpr() override = default;
};


class BlockStmt : public Stmt {
public:
    BlockStmt(){
        static int _ =0;
        count=++_;
    }
    int count;
    unique_ptr<Stmt> stmt;  
    void accept(Visitor& v) override {v.visit(*this);}
    ~BlockStmt() override = default;
};

class RetStmt : public Stmt {
public:
    unique_ptr<Expr> expr;  
    void accept(Visitor& v) override {v.visit(*this);}
    ~RetStmt() override = default;
};

class FuncType : public BaseAST{
public:
    enum TYPE { INT };
    TYPE type;
    void accept(Visitor& v) override {v.visit(*this);}
    string to_string() const {
        switch (type) {
            case INT: return "i32";
        }
        return "";
    }
};

class CompUnit : public BaseAST {
public:
    unique_ptr<FuncDef> func_def;
    void accept(Visitor& v) override{v.visit(*this);}
    ~CompUnit() override = default;
};

class FuncDef : public BaseAST {
    public:
    unique_ptr<FuncType> func_type;
    string ident;
    unique_ptr<BlockStmt> block;
    void accept(Visitor& v) override{v.visit(*this);}
    ~FuncDef() override = default;
};
