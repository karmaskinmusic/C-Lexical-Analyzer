#include <iostream>
#include <vector>
#include <cstring>
#include <string>
#include <fstream>
#include <unordered_set> // Hash table of keywords for readability
#include <cstddef>

using namespace std;

// Token class
enum class stateName {
    ST_NOTHING,
    ST_KEYWORD,
    ST_IDENTIFIER,
    ST_INTEGER_LITERAL,
    ST_FLOAT_LITERAL,
    OPERATOR,
    PUNCTUATOR,
    UNKNOWN
};

// Struct representing tokens with type and value;
struct Token {
    stateName name;
    string value;

    Token(stateName n, const string& v) {
        name = n;
        value = v;
    }
};

const unordered_set<char> delimiters = {
    '(', ')', '{', '}', '[', ']', ',', ';', ':', '.'
};

const unordered_set<string> operators = {
    "+", "-", "*", "/", "%", "**", "//", "=", "==", "!=", "<", ">",
    "<=", ">=", "++", "--", "++", "--", "&&", "||", "!"
};

// Hash map of keywords taken from Google
const unordered_set<string> keywords = {
    // control flow
    "if", "else", "switch", "case", "default", "for", "do", "break",
    "continue", "while", "goto", "return",

    // data types
    "bool", "char", "char8_t", "char16_t", "wchar_t", "short", "int",
    "long", "unsigned", "float", "double", "void",

    // qualifiers
    "const", "volatile", "mutable",

    // storage / specifiers
    "static", "extern", "register", "thread_local", "inline",
    "constexpr", "consteval", "constinit",

    // casts
    "dynamic_cast", "static_cast", "reinterpret_cast", "const_cast",

    // memory
    "new", "delete",

    // exceptions
    "try", "catch", "throw", "noexcept",

    // namespaces
    "namespace", "using",

    // object related
    "class", "struct", "union", "enum", "private", "protected", "public",
    "friend", "virtual", "explicit", "operator", "template", "typename", "this",

    // miscellaneous
    "sizeof", "typeid", "alignof", "alignas", "decltype", "concept",
    "requires", "export", "import", "module", "co_await", "co_return", "co_yield"
};

// Open source code and read
string openFile() {
    ifstream inputFile("test.txt");
    string line;
    string text;

    if (!inputFile) {
        cout << "ERROR: File could not be opened. Terminating. . . \n";
    }

    while (getline(inputFile, line)) {
        text += line;
        text += "\n";
    }

    inputFile.close(); // Close file
    return text;       // Return context of file
}

// Helper function to check if in alphabet
bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

// Helper function to check if number
bool isNum(char c) {
    return (c >= '0' && c <= '9');
}

// Helper to check if white space
bool isWhitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

// Determine if alphabetical or numerical
bool isAlphaNumeric(char c) {
    return isAlpha(c) || isNum(c);
}

void printTokens(const vector<Token>& tokens) {
    for (const auto& token : tokens) {
        cout << "Type: " << endl;
        cout << ", Value: " << endl;
    }
}

// Validate keywords
bool isKeyword(const string& word) {
    return keywords.count(word); // Count keywords
}

bool isComment(const string& word) {
    return word == "\\" || word == "\*";
}

// Read state type
string getTokenName(stateName type) {
    switch (type) {
        case stateName::ST_NOTHING: return "START";
        case stateName::ST_KEYWORD: return "KEYWORD";
        case stateName::ST_IDENTIFIER: return "IDENTIFIER";
        case stateName::ST_INTEGER_LITERAL: return "INTEGER LITERAL";
        case stateName::ST_FLOAT_LITERAL: return "FLOAT LITERAL";
        case stateName::OPERATOR: return "OPERATOR";
        case stateName::PUNCTUATOR: return "PUNCTUATOR";
        case stateName::UNKNOWN: return "UNKNOWN";
        default: return "UNDEFINED";
    }
}

vector<Token> tokenize(const string& str) {
    vector<Token> tokens;
    stateName state = stateName::ST_NOTHING;
    string lexeme = "";

    int str_size = str.size();
    int i = 0;

    while (i < str_size) {
        char ch = str[i];

        switch (state) {
            case stateName::ST_NOTHING: {
                if (isWhitespace(ch)) {
                    i++;
                }
                else if (isdigit(ch)) {
                    state = stateName::ST_INTEGER_LITERAL;
                }
                else if (isalpha(ch) || ch == '_') {
                    state = stateName::ST_IDENTIFIER;
                }
                else if (str[i] == '=') {
                    if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "=="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "="));
                        i++;
                    }
                }
                else if (str[i] == '<') {
                    if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "<="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "<"));
                        i++;
                    }
                }
                else if (str[i] == '>') {
                    if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, ">="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, ">"));
                        i++;
                    }
                }
                else if (str[i] == '!') {
                    if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "!="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "!"));
                        i++;
                    }
                }
                else if (str[i] == '+') {
                    if (i + 1 < str_size && str[i + 1] == '+') {
                        tokens.push_back(Token(stateName::OPERATOR, "++"));
                        i += 2;
                    }
                    else if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "+="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "+"));
                        i++;
                    }
                }
                else if (str[i] == '-') {
                    if (i + 1 < str_size && str[i + 1] == '-') {
                        tokens.push_back(Token(stateName::OPERATOR, "--"));
                        i += 2;
                    }
                    else if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "-="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "-"));
                        i++;
                    }
                }
                else if (str[i] == '*') {
                    if (i + 1 < str_size && str[i + 1] == '*') {
                        tokens.push_back(Token(stateName::OPERATOR, "**"));
                        i += 2;
                    }
                    else if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "*="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "*"));
                        i++;
                    }
                }
                else if (str[i] == '/') {
                    if (i + 1 < str_size && str[i + 1] == '/') {
                        tokens.push_back(Token(stateName::OPERATOR, "//"));
                        i += 2;
                    }
                    else if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "/="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "/"));
                        i++;
                    }
                }
                else if (str[i] == '%') {
                    if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "%="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "%"));
                        i++;
                    }
                }
                else if (str[i] == '&') {
                    if (i + 1 < str_size && str[i + 1] == '&') {
                        tokens.push_back(Token(stateName::OPERATOR, "&&"));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "&"));
                        i++;
                    }
                }
                else if (str[i] == '|') {
                    if (i + 1 < str_size && str[i + 1] == '|') {
                        tokens.push_back(Token(stateName::OPERATOR, "||"));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "|"));
                        i++;
                    }
                }
                else if (str[i] == '/') {
                    if (i + 1 < str_size && str[i + 1] == '/') {
                        i += 2;
                        while (i < str_size && str[i] != '\n') {
                            i++;
                        }
                    }
                    else if (i + 1 < str_size && str[i + 1] == '*') {
                        i += 2;
                        while (i + 1 < str_size && !(str[i] == '*' && str[i + 1] == '/')) {
                            i++;
                        }
                        if (i + 1 < str_size) i += 2;
                    }
                    else if (i + 1 < str_size && str[i + 1] == '=') {
                        tokens.push_back(Token(stateName::OPERATOR, "/="));
                        i += 2;
                    }
                    else {
                        tokens.push_back(Token(stateName::OPERATOR, "/"));
                        i++;
                    }
                }
                else if (delimiters.count(ch)) {
                    string lexeme(1, ch);
                    tokens.push_back(Token(stateName::PUNCTUATOR, lexeme));
                    i++;
                }
                else {
                    string bad(1, ch);
                    tokens.push_back(Token(stateName::UNKNOWN, bad));
                    i++;
                }
                break;
            }

            case stateName::ST_INTEGER_LITERAL: {
                lexeme.clear();

                while (i < str_size && isdigit(str[i])) {
                    lexeme += str[i];
                    i++;
                }

                if (i < str_size && str[i] == '.' &&
                    i + 1 < str_size && isdigit(str[i + 1])) {
                    lexeme += str[i];
                    i++;

                    while (i < str_size && isdigit(str[i])) {
                        lexeme += str[i];
                        i++;
                    }

                    tokens.push_back(Token(stateName::ST_FLOAT_LITERAL, lexeme));
                }
                else {
                    tokens.push_back(Token(stateName::ST_INTEGER_LITERAL, lexeme));
                }

                state = stateName::ST_NOTHING;
                break;
            }
        }
    }

    return tokens;
}

int main() {
    string sourceCode = openFile();

    cout << "File contents:\n" << sourceCode << endl;

    vector<Token> tokens = tokenize(sourceCode);

    for (const Token& tok : tokens) {
        cout << getTokenName(tok.name) << " -> " << tok.value << endl;
    }

    return 0;
}
