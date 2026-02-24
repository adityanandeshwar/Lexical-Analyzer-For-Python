#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


bool isDelimiter(char ch)
{
	if (ch == '\0' || ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
		ch == '/' || ch == ',' || ch == ':' || ch == '>' ||
		ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
		ch == '[' || ch == ']' || ch == '{' || ch == '}' || ch == ';')
		return (true);
	return (false);
}


int isOperator(char* str)
{
	if (!strcmp(str,"+") || !strcmp(str,"-") || !strcmp(str,"/") ||
    !strcmp(str,"%") || !strcmp(str,"*") || !strcmp(str,"//"))
		return (1);//arith_op
    else if(!strcmp(str,"&") || !strcmp(str,"|") || !strcmp(str,"~") ||
    !strcmp(str,"^") || !strcmp(str,">>") || !strcmp(str,"<<"))
        return (2);//bit_op
    else if(!strcmp(str,"<") || !strcmp(str,">") || !strcmp(str,"<=") ||
    !strcmp(str,">=") || !strcmp(str,"==") || !strcmp(str,"!="))
        return (3);//rel_op
    else if(!strcmp(str,"=") || !strcmp(str,"+=") || !strcmp(str,"-=") ||
    !strcmp(str,"/=") || !strcmp(str,"*=") || !strcmp(str,"%=") ||
    !strcmp(str,"//=") || !strcmp(str,"&=") || !strcmp(str,"|=") ||
    !strcmp(str,"^=") || !strcmp(str,"<<=") || !strcmp(str,">>="))
        return (4);//assign_op
    else if(!strcmp(str,"and") || !strcmp(str,"or") || !strcmp(str,"not")){
        return (5);//logical_op
    }
    else{
        return(0);
    }

	return (0);
}


bool validIdentifier(char* str)
{
	if (str[0] == '0' || str[0] == '1' || str[0] == '2' ||
		str[0] == '3' || str[0] == '4' || str[0] == '5' ||
		str[0] == '6' || str[0] == '7' || str[0] == '8' ||
		str[0] == '9' || isDelimiter(str[0]) == true)
		return (false);
	return (true);
}


int isKeyword(char* str)
{
	if (!strcmp(str, "break") || !strcmp(str, "pass") || !strcmp(str, "in") ||
		!strcmp(str, "lambda") || !strcmp(str, "as") ||!strcmp(str, "continue")
		|| !strcmp(str, "return") || !strcmp(str, "as") ||!strcmp(str, "range")
		|| !strcmp(str, "case") )
		return (1);
    if(!strcmp(str, "def"))
        return(2);//function declaration
    if(!strcmp(str, "import"))
        return(3);//PreProcessor
	return (0);
}

bool isDatatype(char* str)
{
    if(!strcmp(str,"int") ||!strcmp(str,"float") ||!strcmp(str,"complex") ||
    !strcmp(str,"list") ||!strcmp(str,"tuple") ||!strcmp(str,"dict") ||
    !strcmp(str,"set") ||!strcmp(str,"str") ||!strcmp(str,"bool") ||!strcmp(str,"bytes"))
        return (true);
    return (false);
}

bool isConditional(char* str)
{
    if(!strcmp(str, "if") || !strcmp(str, "elif") ||
		!strcmp(str, "while") || !strcmp(str, "switch") || !strcmp(str, "else")  )
        return (true);
    return(false);
}

bool isIter(char* str)
{
    if(!strcmp(str, "for") ||!strcmp(str, "while") ||!strcmp(str, "do"))
        return (true);
    return (false);
}

bool isbool(char* str)
{
    if(!strcmp(str, "True") || !strcmp(str, "False") )
        return (true);
    return(false);
}



bool isNum(char* str)
{
	int i, len = strlen(str);

	if (len == 0)
		return (false);
	for (i = 0; i < len; i++) {
		if (str[i] != '0' && str[i] != '1' && str[i] != '2'
			&& str[i] != '3' && str[i] != '4' && str[i] != '5'
			&& str[i] != '6' && str[i] != '7' && str[i] != '8'
			&& str[i] != '9' || (str[i] == '-' && i > 0))
			return (false);
	}
	return (true);
}


bool isRealNumber(char* str)
{
	int i, len = strlen(str);
	bool hasDecimal = false;

	if (len == 0)
		return (false);
	for (i = 0; i < len; i++) {
		if (str[i] != '0' && str[i] != '1' && str[i] != '2'
			&& str[i] != '3' && str[i] != '4' && str[i] != '5'
			&& str[i] != '6' && str[i] != '7' && str[i] != '8'
			&& str[i] != '9' && str[i] != '.' ||
			(str[i] == '-' && i > 0))
			return (false);
		if (str[i] == '.')
			hasDecimal = true;
	}
	return (hasDecimal);
}

bool StartsWith(const char *a, const char *b)
{
   if(strncmp(a, b, strlen(b)) == 0) return 1;
   return 0;
}

int EndsWith(char* str, char* end){
    if(strcmp(str + strlen(str) - strlen(end), end) == 0) return 1;
    return 0;
}

bool isString(char* str)
{
    int i, len = strlen(str);
    if(StartsWith(str,"'") || EndsWith(str,"'"))
    {
        for (int i = 0; i < len; i++)
        if (isdigit(str[i]) != true)
            return true;
    }

    return false;
}


char* subString(char* str, int left, int right)
{
	int i;
	char* subStr = (char*)malloc(
				sizeof(char) * (right - left + 2));

	for (i = left; i <= right; i++)
		subStr[i - left] = str[i];
	subStr[right - left + 1] = '\0';
	return (subStr);
}


void parse(char* str)
{
	int left = 0, right = 0;
	int len = strlen(str);

	while (right <= len && left <= right) {
		if (isDelimiter(str[right]) == false)
			right++;

		if(isDelimiter(str[right]) == true && left == 	right) {
		    if(str[right]!='\0' && str[right]!=' ' && str[right]!='=' && str[right]!='+'&&
            str[right]!='-'&& str[right]!='*'&& str[right]!='/'&&
            str[right]!='%' && str[right]!=';' && str[right]!='<' && str[right]!='>')
		        printf("'%c' is an delimiter\n",str[right]);
			int IsAnOp = isOperator(subString(str,left,right));
			if(IsAnOp==1)
				printf("'%s' IS AN Arthimatic OPERATOR\n",subString(str,left,right));
			if(IsAnOp==2)
				printf("'%s' IS AN Bitwise OPERATOR\n",subString(str,left,right));
			if(IsAnOp==3)
				printf("'%s' IS AN Relational OPERATOR\n",subString(str,left,right));
			if(IsAnOp==4)
				printf("'%s' IS AN Assignment OPERATOR\n",subString(str,left,right));
			if(IsAnOp==5)
				printf("'%s' IS AN Logical OPERATOR\n",subString(str,left,right));

			right++;
			left = right;
		} else if (isDelimiter(str[right]) == true && left != right
				|| (right == len && left != right)) {
			char* subStr = subString(str, left, right - 1);
			int result = isKeyword(subStr);
			if ( result == 3)
				printf("'%s' IS A PREPPROCESSOR\n",subStr);
			if(result == 2)
				printf("'%s' IS A FUNCTION DECLARATION\n",subStr);
			if ( result == 1)
				printf("'%s' IS A KEYWORD\n", subStr);

			if(isDatatype(subStr)==true)
				printf("'%s' IS AN DATATYPE\n",subStr);

			else if(isConditional(subStr)==true)
				printf("'%s' IS AN CONDITIONAL\n",subStr);

			else if(isIter(subStr)==true)
				printf("'%s' IS AN ITERATIVE KEYWORD\n",subStr);

			else if(isbool(subStr)==true)
				printf("'%s' IS AN BOOLEAN\n",subStr);

			else if (isNum(subStr) == true){
			    int x;
                sscanf(subStr, "%d", &x);
				printf("'%d' IS AN INTEGER\n", x);
			}

            else if(isString(subStr)==true)
				    printf("'%s' IS AN STRING\n",subStr);

			else if (isRealNumber(subStr) == true)
				printf("'%s' IS A REAL NUMBER\n", subStr);

			else if (validIdentifier(subStr) == true
					&& isDelimiter(str[right - 1]) == false)
					if ( result != 3 && result != 2  && result!=1)
				        printf("'%s' IS A VALID IDENTIFIER\n", subStr);

			else if (validIdentifier(subStr) == false
					&& isDelimiter(str[right - 1]) == false)
				printf("'%s' IS NOT A VALID IDENTIFIER\n", subStr);
			left = right;
		}
	}
	return;
}


int main()
{
    char str[100];
    int i = 0;
    FILE *file;
	//char str[100] = "a + b = 'hello';";
	/*char str[100];
	printf("Enter input: ");
	fgets(str, sizeof(str), stdin);*/
	if (file = fopen("pgm.txt", "r"))
    {
    while (fscanf(file, "%s", str) != EOF)
    {
        parse(str);
    }
    fclose(file);
    }

    //parse(str);

	return (0);
}


