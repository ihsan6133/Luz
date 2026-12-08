#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include "lexer.h"

struct lexer_state {
	int pos;
	int line;
	int col;
	std::string str;
};

std::unordered_map<std::string, token_type> kw_map = {
	{"func", token_type::kw_func},
	{"if", token_type::kw_if},
	{"else", token_type::kw_else},
	{"else_if", token_type::kw_else_if},
	{"get", token_type::kw_get}
};


bool skip_whitespace(lexer_state* state) {
	auto& s  = state->str;
	while (state->pos < s.size()
		&& (s[state->pos] == ' ' || s[state->pos] == '\n' || s[state->pos] == '\t'))
	{
		if (s[state->pos] == '\n') {
			state->line++;
			state->col = 0;
		}
		state->pos++;
		state->col++;
	}

	return state->pos == s.size();
}

std::string parse_identifier(lexer_state* state) {
	auto& s = state->str;
	std::string val;

	while (state->pos < s.size()
		&& (isalnum(s[state->pos]) || s[state->pos] == '_'))
	{
		val += s[state->pos];
		state->col++;
		state->pos++;
	}

	return val;
}


token parse_next_token(lexer_state* state) {
	auto& s = state->str;

	bool end = skip_whitespace(state);
	
	if (end) return {token_type::eof, ""};

	char c = s[state->pos];

	// identifier
	if (isalpha(c) || c == '_') {
		std::string id = parse_identifier(state);
		
		if (kw_map.count(id)) 
			return { kw_map[id], id }; 
		return { token_type::identifier, id };

	}

	// string literal
	if (c == '\'') {
		state->pos++;
		state->col++;

		std::string val;

		while (state->pos < s.size() && s[state->pos] != '\n') {
			
			char c = s[state->pos];
			state->pos++;
			state->col++;
			
			if (c == '\'') {
				return { token_type::string, val };
			}

			val += c;
		}

		
		throw std::runtime_error(std::string("Unterminated string literal at line ") + std::to_string(state->line));
	}

	// integer
	if (isdigit(c)) {
		std::string val;
		while (state->pos < s.size() && isdigit(s[state->pos])) {
			val += s[state->pos];
			state->pos++;
			state->col++;
		}

		if (state->pos < s.size() && s[state->pos] == '.') {
			state->pos++;
			state->col++;
			val += '.';
			while (state->pos < s.size() && isdigit(s[state->pos])) {
				val += s[state->pos];
				state->pos++;
				state->col++;
			}

			return { token_type::decimal, val };
		}

		return { token_type::integer, val };
	}

	state->pos++;
	state->col++;

	switch (c) {
	case '=':
		if (state->pos < s.size() && s[state->pos] == '=') {
			state->pos++;
			state->col++;
			return { token_type::equals_equals, "==" };
		}
		return { token_type::equals, "=" };
	case '(':
		return { token_type::lparen, "(" };
	case ')':
		return { token_type::rparen, ")" };
	case '{':
		return { token_type::lbraces, "{" };
	case '}':
		return { token_type::rbraces, "}" };
	case '[':
		return { token_type::lbrackets, "[" };
	case ']':
		return { token_type::rbrackets, "]" };
   	case ',':
		return { token_type::comma, "," };
	case '.':
		return { token_type::dot, "." };
	}

	throw std::runtime_error("Unexpected character");

}


std::vector<token> tokenize_luz_source(const std::string& src)
{
	std::vector<token> tokens;
	lexer_state state;
	state.col = 0;
	state.line = 0;
	state.pos = 0;
	state.str = std::string(src);

	while(true) {
		token t = parse_next_token(&state);
		tokens.push_back(t);

		if (t.type == token_type::eof) break;
		
	}

	return tokens;
}
