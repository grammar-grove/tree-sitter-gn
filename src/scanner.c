#include "tree_sitter/parser.h"


enum TokenType { STRING_CONTENT };

// ASCII only, matching the grammar's identifier pattern; `isalpha` is undefined for code points above 255.
static inline bool is_identifier_start(int32_t c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static inline void advance(TSLexer *lexer) { lexer->advance(lexer, false); }

void *tree_sitter_gn_external_scanner_create() { return NULL; }

bool tree_sitter_gn_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    if (valid_symbols[STRING_CONTENT]) {
        bool did_advance = false;
        bool did_content = false;
        for (;;) {
            if (lexer->eof(lexer)) {
                return false;
            }
            switch (lexer->lookahead) {
                case '\0':
                    return false;
                case '\\':
                    lexer->mark_end(lexer);
                    advance(lexer);
                    if (lexer->lookahead == '\"' || lexer->lookahead == '$' || lexer->lookahead == '\\') {
                        lexer->result_symbol = STRING_CONTENT;
                        return did_advance;
                    }
                    // A lone backslash is literal; the next character is examined on its own.
                    did_advance = true;
                    break;
                case '$':
                    lexer->mark_end(lexer);
                    did_content = did_advance;
                    advance(lexer);
                    if (lexer->lookahead == '{' || is_identifier_start(lexer->lookahead)) {
                        lexer->result_symbol = STRING_CONTENT;
                        return did_advance;
                    }
                    did_advance = true;
                    if (lexer->lookahead == '0') {
                        advance(lexer);
                        if (lexer->lookahead == 'x') {
                            lexer->result_symbol = STRING_CONTENT;
                            // `mark_end` still points before the `$0x` byte expansion.
                            return did_content;
                        }
                    }
                    break;
                case '\"':
                    lexer->mark_end(lexer);
                    lexer->result_symbol = STRING_CONTENT;
                    return did_advance;
                default:
                    did_advance = true;
                    advance(lexer);
            }
        }
    }
    return false;
}

unsigned tree_sitter_gn_external_scanner_serialize(void *payload, char *buffer) { return 0; }

void tree_sitter_gn_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

void tree_sitter_gn_external_scanner_destroy(void *payload) {}
