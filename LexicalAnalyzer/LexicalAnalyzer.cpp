#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

string removeBOM(const string& input) {
    if (input.length() >= 3 &&
        static_cast<unsigned char>(input[0]) == 0xEF &&
        static_cast<unsigned char>(input[1]) == 0xBB &&
        static_cast<unsigned char>(input[2]) == 0xBF) {
        return input.substr(3);
    }
    return input;
}

// reserved words
const vector<string> keywords = {
    "associatedtype", "class", "deinit", "enum", "extension", "fileprivate", "func", "import",
    "init", "inout", "internal", "let", "open", "operator", "private", "protocol", "public",
    "static", "struct", "subscript", "typealias", "var",
    "break", "case", "continue", "default", "defer", "do", "else", "fallthrough", "for",
    "guard", "if", "in", "repeat", "return", "switch", "where", "while",
    "as", "Any", "catch", "false", "is", "nil", "rethrows", "throw", "true", "try", "_", "associativity",
    "convenience", "dynamic", "didSet", "final", "get", "infix", "indirect", "lazy", "left",
    "mutating", "none", "nonmutating", "optional", "override", "postfix", "precedence", 
    "prefix", "Protocol", "required", "right", "set", "Type", "unowned", "weak", "willSet"
};

bool isKeyword(const string& str) {
    return find(keywords.begin(), keywords.end(), str) != keywords.end();
}

string readFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return content;
}

// whitespace check
bool isWhitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f');
}


int main() {
    string filename;
    cout << "Enter Swift filename: ";
    getline(cin, filename);

    try {
        string input = readFile(filename);
        input = removeBOM(input);

        cout << "File: " << filename << "\n\n";

        // regular expressions
        vector<pair<regex, string>> patterns = {
            // comments
            {regex(R"(/\*[\s\S]*?\*/)"), "comment"},
            {regex(R"(//.*)"), "comment"},

            // preprocessor directives
            {regex(R"(#\w+)"), "preprocessor"},

            // numbers
            {regex(R"(\b0x[0-9a-fA-F](\'?[0-9a-fA-F])*\b)"), "hex_number"},
            {regex(R"(\b0b[01](\'?[01])*\b)"), "binary_number"},
            {regex(R"(\b[0-9](\'?[0-9])*\.([0-9](\'?[0-9])*)?([eE][-+]?[0-9](\'?[0-9])*)?\b)"), "float_number"},
            {regex(R"(\b[0-9](\'?[0-9])*\b)"), "decimal_number"},

            // strings and characters
            {regex(R"("([^"\\]|\\.)*")"), "string_literal"},
            {regex(R"('([^'\\]|\\.)')"), "char_literal"},

            // operators
            {regex(R"(&&|\|\||==|!=|<=|>=|<|>|\.\.\.|\.\.<|->|===|!==)"), "operator"},
            {regex(R"([+\-*/%=!&|~^<>.?])"), "operator"},

            // punctuation
            {regex(R"([(){}\[\];,:])"), "punctuation"},

            // identifiers
            {regex(R"(\b[a-zA-Z_][a-zA-Z0-9_]*\b)"), "identifier"}
        };

        size_t pos = 0;
        const size_t len = input.length();
        int tokenCount = 0;

        while (pos < len) {
            // skip whitespace
            if (isWhitespace(input[pos])) {
                pos++;
                continue;
            }

            bool matched = false;

            // try all patterns in order
            for (const auto& pattern : patterns) {
                smatch match;
                string substr = input.substr(pos);

                if (regex_search(substr, match, pattern.first, regex_constants::match_continuous)) {
                    string token = match.str(0);
                    string type = pattern.second;

                    if (type == "identifier" && isKeyword(token)) {
                        type = "keyword";
                    }

                    cout << "<" << token << ", " << type << ">" << endl;
                    pos += token.length();
                    matched = true;
                    tokenCount++;
                    break;
                }
            }

            if (!matched) {
                // output unrecognized character
                cout << "<" << input[pos] << ", unrecognized>" << endl;
                pos++;
                tokenCount++;
            }
        }

        cout << "Total tokens: " << tokenCount << endl;
    }

    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    cout << "\nPress Enter to exit...";
    cin.get();
    return 0;
}