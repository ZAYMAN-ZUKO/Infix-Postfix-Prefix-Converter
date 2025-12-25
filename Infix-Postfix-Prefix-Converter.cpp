#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) {
    if(top < MAX-1) 
	stack[++top] = c;
}

char pop() {
    if(top >= 0) 
	return stack[top--];
    return '\0';
}

char peek() {
    if(top >= 0) 
	return stack[top];
    return '\0';
}

int isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/' || c=='^');
}

int precedence(char c) {
    if(c=='+' || c=='-') return 1;
    if(c=='*' || c=='/') return 2;
    if(c=='^') return 3;
    return 0;
}

void infixToPostfix(char infix[], char postfix[]) {
    int i=0, k=0;
    char c;
    top = -1;

    while((c = infix[i++]) != '\0') {
        if(isalnum(c)) postfix[k++] = c;
        else if(c=='(') push(c);
        else if(c==')') {
            while(peek() != '\0' && peek() != '(') postfix[k++] = pop();
            pop();
        }
        else if(isOperator(c)) {
            while(top!=-1 && precedence(peek()) >= precedence(c)) postfix[k++] = pop();
            push(c);
        }
    }
    while(top != -1) postfix[k++] = pop();
    postfix[k] = '\0';
}

void reverseStr(char str[]) {
    int len = strlen(str);
    for(int i=0; i<len/2; i++) {
        char temp = str[i];
        str[i] = str[len-i-1];
        str[len-i-1] = temp;
    }
}

void swapParentheses(char str[]) {
    for(int i=0; str[i]; i++) {
        if(str[i]=='(') str[i]=')';
        else if(str[i]==')') str[i]='(';
    }
}

void infixToPrefix(char infix[], char prefix[]) {
    char temp[MAX];
    strcpy(temp, infix);
    reverseStr(temp);
    swapParentheses(temp);
    infixToPostfix(temp, prefix);
    reverseStr(prefix);
}

int main() {
    char infix[MAX], postfix[MAX], prefix[MAX];
    printf("Enter infix expression: ");
    scanf("%s", infix);
    infixToPostfix(infix, postfix);
    infixToPrefix(infix, prefix);
    printf("Postfix: %s\n", postfix);
    printf("Prefix: %s\n", prefix);
    return 0;
}
