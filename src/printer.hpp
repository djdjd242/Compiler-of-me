//printer

#pragma once
#include "ast.hpp"
#include <iostream>
class Printer: public Visitor{
    int indent;
    string Tabbing(){
        return string(indent,'\t');
    }
public:
    Printer(int indent=0):indent(indent){}
    void visit(const CompUnit& comp_unit)override{
        comp_unit.func_def->accept(*this);
    }
    void visit(const FuncDef& func_def)override{
        cout<<"fun @" + func_def.ident+"():";
        func_def.func_type->accept(*this);
        func_def.block->accept(*this);
    }
    void visit(const FuncType& type )override{
        cout<<type.to_string();
    }
    //Stmt
    void visit(const BlockStmt& block)override{
        cout<<Tabbing()+"{\n";
        cout<<Tabbing()+"%"+to_string(block.count)+"\n";
        block.stmt->accept(*this);
        cout<<Tabbing()+"}\n";
    }
    void visit(const RetStmt& ret)override{
        cout<<Tabbing()+"ret "; 
        ret.expr->accept(*this);
        cout<<'\n';
    }
    
    //Expr
    void visit(const NumberExpr& n)override{
        cout<<n.value;
    }
    void visit(const IdentExpr& id)override{
        cout<<id.name;
    }
};