#ifndef TOKENIZE_H
#define TOKENIZE_H

#include <istream>
#include <deque>

typedef std::deque<std::string> TokenSequenceType;

const char OPEN = '(';
const char CLOSE = ')';
const char COMMENT = ';';

TokenSequenceType tokenize(std::istream &input);
bool isWhitespace(char c);
bool isComment(char c);
bool isParen(char c);
bool isOperator(char c);
bool isStartOfNumber(const std::string &program, std::size_t i);
std::size_t parseNumber(const std::string &program, std::size_t i, TokenSequenceType &tokens, bool signedNumber = false);
std::size_t parseSymbol(const std::string &program, std::size_t i, TokenSequenceType &tokens);

#endif
