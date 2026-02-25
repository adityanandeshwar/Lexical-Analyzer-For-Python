#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <cctype>

using namespace std;

bool isDelimiter(char ch)
{
    if (ch == '\0' || ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
        ch == '/' || ch == ',' || ch == ':' || ch == '>' ||
        ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
        ch == '[' || ch == ']' || ch == '{' || ch == '}' || ch == ';')
        return true;

    return false;
}

int isOperator(string str)
{
    if (str=="+" || str=="-" || str=="/" || str=="%" || str=="*" || str=="//")
        return 1;
    else if(str=="&" || str=="|" || str=="~" || str=="^" || str==">>" || str=="<<")
        return 2;
    else if(str=="<" || str==">" || str=="<=" || str==">=" || str=="==" || str=="!=")
        return 3;
    else if(str=="=" || str=="+=" || str=="-=" || str=="/=" || str=="*=" ||
            str=="%=" || str=="//=" || str=="&=" || str=="|=" ||
            str=="^=" || str=="<<=" || str==">>=")
        return 4;
    else if(str=="and" || str=="or" || str=="not")
        return 5;

    return 0;
}

bool validIdentifier(string str)
{
    if (isdigit(str[0]) || isDelimiter(str[0]))
        return false;
    return true;
}

int isKeyword(string str)
{
    if (str=="break" || str=="pass" || str=="in" || str=="lambda" ||
        str=="as" || str=="continue" || str=="return" ||
        str=="range" || str=="case")
        return 1;

    if(str=="def")
        return 2;

    if(str=="import")
        return 3;

    return 0;
}

bool isDatatype(string str)
{
    if(str=="int" || str=="float" || str=="complex" ||
       str=="list" || str=="tuple" || str=="dict" ||
       str=="set" || str=="str" || str=="bool" || str=="bytes")
        return true;

    return false;
}

bool isConditional(string str)
{
    if(str=="if" || str=="elif" || str=="while" ||
       str=="switch" || str=="else")
        return true;

    return false;
}

bool isIter(string str)
{
    if(str=="for" || str=="while" || str=="do")
        return true;

    return false;
}

bool isbool(string str)
{
    if(str=="True" || str=="False")
        return true;

    return false;
}

bool isNum(string str)
{
    for(char c : str)
        if(!isdigit(c))
            return false;

    return true;
}

bool isRealNumber(string str)
{
    bool hasDecimal = false;

    for(char c : str)
    {
        if(!isdigit(c) && c!='.')
            return false;

        if(c=='.')
            hasDecimal = true;
    }

    return hasDecimal;
}

bool isString(string str)
{
    if(str.front()=='\'' && str.back()=='\'')
        return true;

    return false;
}

string subString(string str, int left, int right)
{
    return str.substr(left, right-left+1);
}

void parse(string str)
{
    int left = 0, right = 0;
    int len = str.length();

    while (right <= len && left <= right)
    {
        if (!isDelimiter(str[right]))
            right++;

        if (isDelimiter(str[right]) && left == right)
        {
            string sub = subString(str,left,right);

            int op = isOperator(sub);

            if(op==1) cout<<"'"<<sub<<"' IS AN ARITHMETIC OPERATOR\n";
            if(op==2) cout<<"'"<<sub<<"' IS A BITWISE OPERATOR\n";
            if(op==3) cout<<"'"<<sub<<"' IS A RELATIONAL OPERATOR\n";
            if(op==4) cout<<"'"<<sub<<"' IS AN ASSIGNMENT OPERATOR\n";
            if(op==5) cout<<"'"<<sub<<"' IS A LOGICAL OPERATOR\n";

            right++;
            left = right;
        }

        else if ((isDelimiter(str[right]) && left != right) || (right == len && left != right))
        {
            string sub = subString(str,left,right-1);
            int result = isKeyword(sub);

            if(result==3)
                cout<<"'"<<sub<<"' IS A PREPROCESSOR\n";
            if(result==2)
                cout<<"'"<<sub<<"' IS A FUNCTION DECLARATION\n";
            if(result==1)
                cout<<"'"<<sub<<"' IS A KEYWORD\n";

            if(isDatatype(sub))
                cout<<"'"<<sub<<"' IS A DATATYPE\n";

            else if(isConditional(sub))
                cout<<"'"<<sub<<"' IS A CONDITIONAL\n";

            else if(isIter(sub))
                cout<<"'"<<sub<<"' IS AN ITERATIVE KEYWORD\n";

            else if(isbool(sub))
                cout<<"'"<<sub<<"' IS A BOOLEAN\n";

            else if(isNum(sub))
                cout<<"'"<<sub<<"' IS AN INTEGER\n";

            else if(isString(sub))
                cout<<"'"<<sub<<"' IS A STRING\n";

            else if(isRealNumber(sub))
                cout<<"'"<<sub<<"' IS A REAL NUMBER\n";

            else if(validIdentifier(sub))
                cout<<"'"<<sub<<"' IS A VALID IDENTIFIER\n";

            else
                cout<<"'"<<sub<<"' IS NOT A VALID IDENTIFIER\n";

            left = right;
        }
    }
}

int main()
{
    ifstream file("pgm.txt");
    string str;

    while(file >> str)
    {
        parse(str);
    }

    file.close();
    return 0;
}
