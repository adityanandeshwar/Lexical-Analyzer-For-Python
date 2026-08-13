#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <fstream>
#include <cctype>
#include <chrono>

using namespace std;

// 1. SYMBOL TABLE
unordered_map<string, int> symbolTable;

void updateSymbolTable(const string& identifier)
{
    symbolTable[identifier]++;
}

void displaySymbolTable()
{
    cout << "\n========== SYMBOL TABLE ==========\n";
    cout << "Identifier\tOccurrences\n";
    cout << "---------------------------------\n";

    for (const auto& entry : symbolTable)
    {
        cout << entry.first << "\t\t"
             << entry.second << "\n";
    }
}

// 2. LONGEST-MATCH OPERATOR RECOGNITION
string getLongestOperator(const string& str, int pos)
{
    static const vector<string> operators =
    {
        ">>=", "<<=", "//=",
        "==", "!=", "<=", ">=",
        "+=", "-=", "*=", "/=",
        "%=", "&=", "|=", "^=",
        ">>", "<<", "//",
        "+", "-", "*", "/", "%",
        "&", "|", "~", "^",
        "<", ">", "="
    };

    for (const string& op : operators)
    {
        if (str.compare(pos, op.length(), op) == 0)
            return op;
    }

    return "";
}

// 3. COMMENT REMOVAL
string removeComments(const string& source)
{
    string result;
    bool inString = false;
    char quote = '\0';

    for (size_t i = 0; i < source.length(); i++)
    {
        char ch = source[i];

        if ((ch == '\'' || ch == '"') && !inString)
        {
            inString = true;
            quote = ch;
            result += ch;
        }
        else if (ch == quote && inString)
        {
            inString = false;
            result += ch;
        }
        else if (ch == '#' && !inString)
        {
            while (i < source.length() && source[i] != '\n')
                i++;

            result += '\n';
        }
        else
        {
            result += ch;
        }
    }

    return result;
}

// 4. STRING LITERAL SCANNER
string scanString(const string& source, int& pos)
{
    char quote = source[pos];
    int start = pos;

    pos++;

    while (pos < static_cast<int>(source.length()))
    {
        if (source[pos] == '\\')
        {
            // Skip escaped character
            pos += 2;
        }
        else if (source[pos] == quote)
        {
            pos++;
            break;
        }
        else
        {
            pos++;
        }
    }

    return source.substr(start, pos - start);
}

// 5. LINE AND COLUMN TRACKING
struct SourcePosition
{
    int line = 1;
    int column = 1;
};

void updatePosition(char ch, SourcePosition& position)
{
    if (ch == '\n')
    {
        position.line++;
        position.column = 1;
    }
    else
    {
        position.column++;
    }
}

// Advanced token structure for source-position tracking
struct AdvancedToken
{
    string lexeme;
    string type;
    int line;
    int column;
};

// 6. TOKEN FREQUENCY ANALYSIS
void tokenFrequency(const vector<AdvancedToken>& tokens)
{
    unordered_map<string, int> frequency;

    for (const AdvancedToken& token : tokens)
        frequency[token.type]++;

    cout << "\n========== TOKEN FREQUENCY ==========\n";

    for (const auto& item : frequency)
    {
        cout << item.first
             << " : "
             << item.second
             << "\n";
    }
}

// 7. DUPLICATE IDENTIFIER DETECTION
void detectDuplicateIdentifiers(
    const vector<AdvancedToken>& tokens)
{
    unordered_map<string, int> count;

    for (const AdvancedToken& token : tokens)
    {
        if (token.type == "IDENTIFIER")
            count[token.lexeme]++;
    }

    cout << "\n========== IDENTIFIER ANALYSIS ==========\n";

    for (const auto& item : count)
    {
        if (item.second > 1)
        {
            cout << "Identifier '"
                 << item.first
                 << "' appears "
                 << item.second
                 << " times.\n";
        }
    }
}

// 8. LEXICAL ERROR REPORTING
vector<string> lexicalErrors;

void reportLexicalError(
    const string& lexeme,
    int line,
    int column)
{
    string error =
        "Invalid token '" + lexeme +
        "' at line " + to_string(line) +
        ", column " + to_string(column);

    lexicalErrors.push_back(error);
}

void displayLexicalErrors()
{
    cout << "\n========== LEXICAL ERRORS ==========\n";

    if (lexicalErrors.empty())
    {
        cout << "No lexical errors found.\n";
        return;
    }

    for (const string& error : lexicalErrors)
        cout << error << "\n";
}

// 9. HASH-BASED KEYWORD CLASSIFICATION
string getKeywordType(const string& word)
{
    static const unordered_map<string, string> keywordMap =
    {
        {"break", "KEYWORD"},
        {"pass", "KEYWORD"},
        {"continue", "KEYWORD"},
        {"return", "KEYWORD"},
        {"def", "FUNCTION DECLARATION"},
        {"import", "PREPROCESSOR"},
        {"if", "CONDITIONAL"},
        {"elif", "CONDITIONAL"},
        {"else", "CONDITIONAL"},
        {"for", "ITERATIVE KEYWORD"},
        {"while", "ITERATIVE KEYWORD"}
    };

    auto it = keywordMap.find(word);

    if (it != keywordMap.end())
        return it->second;

    return "";
}

// 10. LEXER PERFORMANCE BENCHMARK
template <typename TokenType>
void benchmarkLexer(
    const string& source,
    vector<TokenType> (*tokenizeFunction)(const string&))
{
    auto start =
        chrono::high_resolution_clock::now();

    vector<TokenType> tokens =
        tokenizeFunction(source);

    auto end =
        chrono::high_resolution_clock::now();

    auto timeTaken =
        chrono::duration_cast<
            chrono::microseconds>
        (end - start);

    cout << "\n========== PERFORMANCE ==========\n";

    cout << "Input Size : "
         << source.length()
         << " characters\n";

    cout << "Tokens     : "
         << tokens.size()
         << "\n";

    cout << "Time Taken : "
         << timeTaken.count()
         << " microseconds\n";

    if (timeTaken.count() > 0)
    {
        double throughput =
            static_cast<double>(source.length()) /
            timeTaken.count();

        cout << "Throughput : "
             << throughput
             << " characters/microsecond\n";
    }
}

// 11. TOKEN STREAM SERIALIZATION
void saveTokenStream(
    const vector<AdvancedToken>& tokens,
    const string& filename)
{
    ofstream output(filename);

    if (!output)
    {
        cout << "Unable to create token stream file.\n";
        return;
    }

    for (const AdvancedToken& token : tokens)
    {
        output << "<"
               << token.type
               << ", "
               << token.lexeme
               << ">";

        output << "  [Line: "
               << token.line
               << ", Column: "
               << token.column
               << "]\n";
    }

    output.close();

    cout << "\nToken stream saved to: "
         << filename << "\n";
}

// 12. OPERATOR CLASSIFICATION
string classifyOperator(const string& op)
{
    static const unordered_set<string> arithmetic =
    {
        "+", "-", "*", "/", "%", "//"
    };

    static const unordered_set<string> bitwise =
    {
        "&", "|", "~", "^", "<<", ">>"
    };

    static const unordered_set<string> relational =
    {
        "<", ">", "<=", ">=", "==", "!="
    };

    static const unordered_set<string> assignment =
    {
        "=", "+=", "-=", "/=", "*=", "%=",
        "//=", "&=", "|=", "^=", "<<=", ">>="
    };

    if (arithmetic.find(op) != arithmetic.end())
        return "ARITHMETIC OPERATOR";

    if (bitwise.find(op) != bitwise.end())
        return "BITWISE OPERATOR";

    if (relational.find(op) != relational.end())
        return "RELATIONAL OPERATOR";

    if (assignment.find(op) != assignment.end())
        return "ASSIGNMENT OPERATOR";

    return "UNKNOWN OPERATOR";
}

int main()
{
    cout << "Advanced Lexical Analyzer Method Templates\n";
    cout << "Integrate the required methods into your existing lexer.\n";

    return 0;
}
