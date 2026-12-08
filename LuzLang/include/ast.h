#pragma once

#include <vector>
#include "token.h"

struct ast_node {
	virtual ~ast_node() = default;
};

struct stmt : ast_node {
	virtual ~stmt() = default;
};

struct program : ast_node {
	std::vector<stmt*> statements;

	explicit program(std::vector<stmt*> stmts) : statements(std::move(stmts)) {}
};

struct expr : ast_node {};

struct identifier_expr : expr {
	std::string id;

	explicit identifier_expr(const std::string& i) : id(i) {}
};

struct member_expr : expr {
	expr* object;
	std::string name;

	explicit member_expr(expr* obj, std::string _name) : object(obj), name(_name) {}
};

struct index_expr : expr {
	expr* object;
	expr* index;

	explicit index_expr(expr* obj, expr* ind) : object(obj), index(ind) {}

};

struct call_expr : expr {
	expr* callee;
	std::vector<expr*> args;

	explicit call_expr(expr* _callee, std::vector<expr*> _args) : callee(_callee), args(_args) {}
};

struct integer_expr : expr {
	uint64_t val;

	explicit integer_expr(uint64_t v) : val(v) {}
};

struct float_expr : expr {
	double_t val;

	explicit float_expr(double_t v) : val(v) {}
};

struct list_expr : expr {
	std::vector<expr*> elements;

	explicit list_expr(const std::vector<expr*>& elems) : elements(elems) {}
};

struct string_expr : expr {
	std::string str;

	explicit string_expr(const std::string& _str) : str(_str) {}
};


struct block_stmt : stmt {};

struct func_decl_stmt : stmt {
	std::string name;
	std::vector<std::string> params;
	block_stmt* body;
};

struct if_stmt : stmt {
	expr* condition;
	block_stmt* then_branch;
	block_stmt* else_branch;
};

struct return_stmt : stmt {
	expr* value;
};

struct assign_stmt : stmt {
	expr* left;
	expr* right;

	explicit assign_stmt(expr* l, expr* r) : left(l), right(r) {}
};

struct expr_stmt : stmt {
	expr* expression;

	explicit expr_stmt(expr* exp) : expression(exp) {}
};

struct binary_expr : expr {
	expr* left;
	std::string op;
	expr* right;
};
