#include <string>
#include <vector>
#include <stdexcept>
#include "token.h"
#include "ast.h"

using std::vector;
using std::string;


struct parser_state {
	const vector<token>& tokens;
	size_t pos;
};

token peek(parser_state* ps) {
	return (ps->tokens)[ps->pos];
}

token advance(parser_state* ps) {
	return (ps->tokens)[ps->pos++];
}

bool match(parser_state* ps, token_type t) {
	if (peek(ps).type == t) {
		advance(ps);
		return true;
	}
	return false;
}

token consume(parser_state* ps, token_type t, const char* msg) {
	if (peek(ps).type != t)
		throw std::runtime_error(msg);
	return advance(ps);
}

expr* parse_primary_expr(parser_state* ps);

expr* parse_list_expr(parser_state* ps) {
	consume(ps, token_type::lbrackets, "Expected '['");

	if (match(ps, token_type::rbrackets))
		return new list_expr(vector<expr*>());
	
	vector<expr*> elements;

	do {
		elements.push_back(parse_primary_expr(ps));
	} while (match(ps, token_type::comma));

	consume(ps, token_type::rbrackets, "Expected ']'");

	return new list_expr(elements);
}

expr* parse_expression(parser_state* ps);

expr* parse_primary_expr(parser_state* ps) {
	token tk = peek(ps);
	expr* exp = nullptr;
	switch (tk.type) {
	case token_type::integer:
		advance(ps);
		return new integer_expr(std::stoull(tk.value));

	case token_type::identifier:
		advance(ps);
		return new identifier_expr(tk.value);

	case token_type::string:
		advance(ps);
		return new string_expr(tk.value);

	case token_type::lbrackets:
		return parse_list_expr(ps);

	default:
		throw std::runtime_error("Invalid primary expression");
	}
}



expr* parse_postfix_expr(parser_state* ps) {
	expr* exp = parse_primary_expr(ps);

	while (true) {
		if (match(ps, token_type::dot)) {
			token name = consume(ps, token_type::identifier, "Expected name after .");

			exp = new member_expr(exp, name.value);
		}
		else if (match(ps, token_type::lbrackets)) {
			expr* index = parse_expression(ps);
			consume(ps, token_type::rbrackets, "Expected ']'");
			exp = new index_expr(exp, index);
		}
		else if (match(ps, token_type::lparen)) {
			std::vector<expr*> args;
			if (!match(ps, token_type::rparen)) {
				do {
					args.push_back(parse_expression(ps));
				} while (match(ps, token_type::comma));
				consume(ps, token_type::rparen, "Expected ')'");
			}

			exp = new call_expr(exp, args);
		}
		else {
			break;
		}
	}
	return exp;
}

expr* parse_expression(parser_state* ps) {
	return parse_postfix_expr(ps);
}

stmt* parse_assignment(parser_state * ps) {
	expr* lval = parse_expression(ps);

	if (match(ps, token_type::equals)) {
		expr* rval = parse_expression(ps);

		return new assign_stmt(lval, rval);
	}

	return new expr_stmt(lval);
}


stmt* parse_statement(parser_state* ps) {
	token tk = peek(ps);

	switch (tk.type)
	{
	default:
		return parse_assignment(ps);
		break;
	}
}

ast_node* parse_tokens(const vector<token>& tokens) {
	parser_state ps{ tokens, 0 };

	vector<stmt*> statements;

	while (peek(&ps).type != token_type::eof) {
		statements.push_back(parse_statement(&ps));
	}

	return new program(statements);
}

