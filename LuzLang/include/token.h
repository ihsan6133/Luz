#pragma once
#include <string>
#include <vector>

enum class token_type {
	identifier,
	string,
	equals,
	lparen,
	rparen,
	lbrackets,
	rbrackets,
	lbraces,
	rbraces,
	comma,
	equals_equals,
	eof,
	integer,
	decimal,
	dot,
	
	// keywords
	kw_func,
	kw_if,
	kw_else,
	kw_else_if,
	kw_get,
	
};

std::string to_string(token_type type);

struct token {
	token_type type;
	std::string value;
};
