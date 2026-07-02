#include "webserv.hpp"

ConfigTokenizer::ConfigTokenizer(const std::string& source)
    : _src(source), _pos(0), _line(1), _column(1)
{}

bool ConfigTokenizer::isAtEnd() const
{
    return _pos >= _src.size();
}

char ConfigTokenizer::peek() const
{
    return _src[_pos];
}

char ConfigTokenizer::advance()
{
    
    char c = peek();
    if (c == '\n')
    {
        _line++;
        _column = 1;
    }
    else
        _column++;
    _pos++;
    return c;
}

void ConfigTokenizer::skipWhitespaceAndComments()
{
    while(!isAtEnd())
    {
        if (peek() == ' ' || peek() == '\t' || peek() == '\n' || peek() == '\r')
            advance();
        else if (peek() == '#')
        {
            while (!isAtEnd() && peek() != '\n')
            {
                advance();
            }
            
        }
        else
            return ;
    }
}

Token ConfigTokenizer::readWord()
{
    
    std::size_t startLine = _line;
    std::size_t startColumn = _column;
    std::string word;
    while (!isAtEnd())
    {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\n' ||
            c == '\r' || c == '{' || c == '}' || c == ';' || c == '#')
            break;
        word+= advance();
    }

    return Token(TOK_WORD, word, startLine, startColumn);
}

std::vector<Token> ConfigTokenizer::tokenize()
{
    std::vector<Token> tokens;

    while (1)
    {
        skipWhitespaceAndComments();
        if (isAtEnd())
        {
            tokens.push_back(Token(TOK_EOF, "", _line, _column));
            break;
        }
        std::size_t startLine = _line;
        std::size_t startColumn = _column;
        char c = peek();
        if (c == '{')
        {
            advance();
            tokens.push_back(Token(TOK_LBRACE, "{", startLine, startColumn));
        }
        else if (c == '}')
        {
            advance();
            tokens.push_back(Token(TOK_RBRACE, "}", startLine, startColumn));
        }
        else if (c == ';')
        {
            advance();
            tokens.push_back(Token(TOK_SEMICOLON, ";", startLine, startColumn));
        }
        else
            tokens.push_back(readWord());
    }
    
    return tokens;
}
