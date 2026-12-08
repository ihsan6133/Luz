#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "token.h"
#include "ast.h"
#include "parser.h"
#include "lexer.h"


int main() {

	std::ifstream file("./script.luz");
	std::stringstream strStream;
	strStream << file.rdbuf();

	auto tokens = tokenize_luz_source(strStream.str());
	
	ast_node* program = parse_tokens(tokens);

}