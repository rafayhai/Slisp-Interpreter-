#include "tokenize.hpp"
#include "interpreter_semantic_error.hpp"
#include <iostream> 
#include <cctype>
#include <sstream>
#include <limits>

bool isWhitespace(char c) {
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

bool isComment(char c) {
    return c == ';';
}

bool isParen(char c) {
    return c == '(' || c == ')';
}

bool isOperator(char c) {
    return c == '<' || c == '>' || c == '=' || c == '*' || c == '/' || c == '+' || c == '-';
}

/*
 * AI assistance and AI-generated code utilized for bool isStartOfNumber()
 * This function checks whether a character at a given position in the input string could be the start of a valid number.
 * AI helped build the logic to detect normal digits and also handle signed numbers like "+3.14" or "-0.5" by checking the character after a plus or minus.
 * The structure also uses safe bounds checking to avoid reading past the end of the string.
 * By using this helper, the tokenizer can correctly distinguish between arithmetic operators and number literals.
 * AI’s design helped keep the logic short, readable, and easy to integrate into the main tokenizer function.
 */

bool isStartOfNumber(const std::string &program, std::size_t i) {
    if (i >= program.size()) {
        return false;
    }
    char c = program[i];
    if ((std::isdigit(static_cast<unsigned char>(c)) != 0) || c == '.') { return true; }

    if ((c == '+' || c == '-') && (i + 1 < program.size())) {
        char next = program[i + 1];
        return (std::isdigit(static_cast<unsigned char>(next)) != 0) || next == '.';

    }
    return false;
}
/*
 * AI assistance and AI-generated code utilized for std::size_t parseNumber()
 * This function reads characters starting from a given index and parses a complete number token, including support for decimals and scientific notation.
 * AI helped design the state tracking for decimal points and exponents, and suggested handling optional signs after 'e' or 'E'.
 * It also introduced logic to keep reading alphanumeric characters if the number is malformed so it can be handled later by validation.
 * AI's use of a stringstream for collecting characters and clean loop conditions made the code more efficient and easier to test.
 * This helper returns the updated index and appends the collected token to the tokens list.
 */

std::size_t parseNumber(const std::string &program, std::size_t i, TokenSequenceType &tokens, bool signedNumber) {
    std::ostringstream number;
    std::size_t n = program.size();
    if (signedNumber) {
        number << program[i];
        ++i;
    }

    bool hasDecimal = false;
    bool hasExponent = false;

    while (i < n) {
        char d = program[i];
        if ((std::isdigit(static_cast<unsigned char>(d)) != 0)) {

            number << d;
            ++i;
        } else if (d == '.' && !hasDecimal) {
            hasDecimal = true;
            number << d;
            ++i;
        } else if ((d == 'e' || d == 'E') && !hasExponent) {
            hasExponent = true;
            number << d;
            ++i;
            if (i < n && (program[i] == '+' || program[i] == '-')) {
                number << program[i];
                ++i;
            }
        } else {
            break;
        }
    }

    if (i < n && ((std::isalpha(static_cast<unsigned char>(program[i])) != 0) || program[i] == '_')) {
        while (i < n && ((std::isalnum(static_cast<unsigned char>(program[i])) != 0) || program[i] == '_')) {
            number << program[i++];
        }
    }

    tokens.push_back(number.str());
    return i;
}
/*
 * AI assistance and AI-generated code utilized for std::size_t parseSymbol()
 * This function parses a symbol starting from the given index by collecting valid characters.
 * AI recommended using a stringstream to efficiently build the symbol token and simplified the loop with character class checks.
 * The function stops parsing as soon as it hits a character that isn't valid in a symbol, helping separate tokens correctly.
 * It adds the resulting symbol to the token list and returns the next index to continue parsing.
 * AI’s approach made this helper compact and easy to reuse when parsing variable names or procedure identifiers.
 */

std::size_t parseSymbol(const std::string &program, std::size_t i, TokenSequenceType &tokens) {
    std::ostringstream symbol;
    symbol << program[i++];
    while (i < program.size()) {
        char d = program[i];
        if ((std::isalnum(static_cast<unsigned char>(d)) != 0) || d == '_') {
            symbol << d;
            ++i;
        } else {
            break;
        }
    }
    tokens.push_back(symbol.str());
    return i;
}

/*
 * AI assistance and AI-generated code utilized for TokenSequenceType tokenize()
 * This function reads an input stream and converts it into a sequence of tokens, including numbers, symbols, parentheses, and operators.
 * AI helped organize the tokenization process by designing a character by character loop that cleanly separates different token types.
 * It also contributed to special handling for edge cases, like using + or - as either standalone operators or part of a number, depending on context.
 * AI improved the parsing of numeric literals, especially for scientific notation and signs, by suggesting the use of isStartOfNumber() and parseNumber().
 * Additionally, AI introduced structured error handling for invalid characters and helped simplify how comments, whitespace, and operator groups are processed.
 * Overall, this function was refined with AI to make the logic easier to follow, more accurate, and aligned with the interpreter's parsing expectations.
 */

TokenSequenceType tokenize(std::istream &input) {
    std::ostringstream buf;
    buf << input.rdbuf();
    std::string program = buf.str();
    TokenSequenceType tokens;
    std::size_t i = 0;
    std::size_t n = program.size();

    while (i < n) {
        char c = program[i];

        if (isWhitespace(c)) {
            ++i;
        } else if (isComment(c)) {
            while (i < n && program[i] != '\n') {
                ++i;
            }
        } else if (isParen(c)) {
            tokens.push_back(std::string(1, c));
            ++i;
        } else if (isOperator(c)) {
            // handle + or - as part of a number if appropriate
            if ((c == '+' || c == '-') && isStartOfNumber(program, i)) {
                i = parseNumber(program, i, tokens, true);
            } else {
                // group any contiguous operator characters into one token
                std::ostringstream op;
                op << c;
                ++i;
                while (i < n && isOperator(program[i])) {
                    op << program[i++];
                }
                tokens.push_back(op.str());
            }
        } else if (isStartOfNumber(program, i)) {
            i = parseNumber(program, i, tokens, false);
        } else if ((std::isalpha(static_cast<unsigned char>(c)) != 0) || c == '_') {
            i = parseSymbol(program, i, tokens);
        } else {
            std::string err = "Error: Invalid character '";
            err.push_back(c);
            err.push_back('\'');
            throw InterpreterSemanticError(err);
        }
    }

    return tokens;
}


