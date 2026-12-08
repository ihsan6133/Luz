#include "token.h"
#include <string>

std::string to_string(token_type type) {
	switch (type) {
	case token_type::identifier:     return "identifier";
	case token_type::string:         return "string";
	case token_type::equals:         return "equals";
	case token_type::lparen:         return "lparen";
	case token_type::rparen:         return "rparen";
	case token_type::lbrackets:      return "lbrackets";
	case token_type::rbrackets:      return "rbrackets";
	case token_type::lbraces:        return "lbraces";
	case token_type::rbraces:        return "rbraces";
	case token_type::comma:          return "comma";
	case token_type::dot:            return "dot";
	case token_type::equals_equals:  return "equals_equals";
	case token_type::eof:            return "eof";
	case token_type::integer:        return "integer";
	case token_type::decimal:        return "decimal";
	default:                         return "unknown";
	}
}