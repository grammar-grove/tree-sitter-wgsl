#include "tree_sitter/parser.h"

#include <wctype.h>

enum TokenType { BLOCK_COMMENT, TEMPLATE_START, TEMPLATE_END, ERROR_SENTINEL };

// Bounds the lookahead of one `<`, so that a long run of `<` cannot make parsing quadratic in the file size.
#define TEMPLATE_LOOKAHEAD 2048
// Unclosed `<` tracked at once. Deeper template nesting is read as comparisons.
#define TEMPLATE_DEPTH 64

void *tree_sitter_wgsl_external_scanner_create(void) { return NULL; }
void tree_sitter_wgsl_external_scanner_destroy(void *payload) {}
unsigned tree_sitter_wgsl_external_scanner_serialize(void *payload, char *buffer) { return 0; }
void tree_sitter_wgsl_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

static void advance(TSLexer *lexer) { lexer->advance(lexer, false); }

// Block comments nest. Called after the leading `/`, with `*` next. False if the comment is not closed.
static bool scan_block_comment(TSLexer *lexer) {
    advance(lexer);
    unsigned depth = 1;
    while (!lexer->eof(lexer)) {
        if (lexer->lookahead == '/') {
            advance(lexer);
            if (lexer->lookahead == '*') {
                advance(lexer);
                depth++;
            }
        } else if (lexer->lookahead == '*') {
            advance(lexer);
            if (lexer->lookahead == '/') {
                advance(lexer);
                if (--depth == 0) {
                    return true;
                }
            }
        } else {
            advance(lexer);
        }
    }
    return false;
}

static bool is_word(int32_t c) { return c == '_' || iswalnum(c); }

// Template list discovery (WGSL specification, "Template Lists"), for the single `<` just consumed: find whether a
// `>` closes it before anything that cannot occur inside a template argument. `open` holds the bracket depth of
// each unclosed `<`.
static bool closes_template(TSLexer *lexer) {
    unsigned open[TEMPLATE_DEPTH] = {0};
    unsigned pending = 1;
    unsigned depth = 0;
    bool after_word = false;

    for (unsigned count = 0; count < TEMPLATE_LOOKAHEAD && !lexer->eof(lexer); count++) {
        int32_t c = lexer->lookahead;
        if (iswspace(c)) {
            advance(lexer);
            continue;
        }
        advance(lexer);
        bool word = false;
        switch (c) {
        case '/':
            if (lexer->lookahead == '/') {
                while (!lexer->eof(lexer) && lexer->lookahead != '\n') {
                    advance(lexer);
                }
                continue;
            }
            if (lexer->lookahead == '*') {
                if (!scan_block_comment(lexer)) {
                    return false;
                }
                continue;
            }
            break;
        case '(':
        case '[':
            depth++;
            break;
        case ')':
        case ']':
            while (pending > 0 && open[pending - 1] >= depth) {
                pending--;
            }
            if (pending == 0 || depth == 0) {
                return false;
            }
            depth--;
            break;
        case '!':
            if (lexer->lookahead == '=') {
                advance(lexer);
            }
            break;
        case '=':
            if (lexer->lookahead != '=') {
                return false;
            }
            advance(lexer);
            break;
        case ';':
        case '{':
        case '}':
        case ':':
            return false;
        case '&':
        case '|':
            if (lexer->lookahead == c) {
                advance(lexer);
                while (pending > 0 && open[pending - 1] >= depth) {
                    pending--;
                }
                if (pending == 0) {
                    return false;
                }
            }
            break;
        case '<':
            if (lexer->lookahead == '<' || lexer->lookahead == '=') {
                advance(lexer);
            } else if (after_word) {
                if (pending == TEMPLATE_DEPTH) {
                    return false;
                }
                open[pending++] = depth;
            }
            break;
        case '>':
            if (pending > 0 && open[pending - 1] == depth) {
                if (--pending == 0) {
                    return true;
                }
            } else if (lexer->lookahead == '=' || lexer->lookahead == '>') {
                advance(lexer);
            }
            break;
        default:
            word = is_word(c);
        }
        after_word = word;
    }
    return false;
}

bool tree_sitter_wgsl_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    bool recovering = valid_symbols[ERROR_SENTINEL];

    while (iswspace(lexer->lookahead)) {
        lexer->advance(lexer, true);
    }

    if (lexer->lookahead == '/') {
        advance(lexer);
        if (lexer->lookahead != '*' || !scan_block_comment(lexer)) {
            return false;
        }
        lexer->result_symbol = BLOCK_COMMENT;
        return true;
    }

    if (recovering) {
        return false;
    }

    // Inside a template list the first `>` closes it, even when it starts `>=` or `>>`.
    if (lexer->lookahead == '>' && valid_symbols[TEMPLATE_END]) {
        advance(lexer);
        lexer->result_symbol = TEMPLATE_END;
        return true;
    }

    if (lexer->lookahead == '<' && valid_symbols[TEMPLATE_START]) {
        advance(lexer);
        lexer->mark_end(lexer);
        if (lexer->lookahead == '<' || lexer->lookahead == '=' || !closes_template(lexer)) {
            return false;
        }
        lexer->result_symbol = TEMPLATE_START;
        return true;
    }

    return false;
}
