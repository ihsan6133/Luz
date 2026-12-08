#pragma once

#include "ast.h"
#include "token.h"
#include <vector>

ast_node* parse_tokens(const std::vector<token>& tokens);