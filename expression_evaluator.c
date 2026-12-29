
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 200

typedef struct {
    double value;
    char op;
    int is_operator;
} Token;

Token output[MAX];
char operators[MAX];

int output_count = 0;
int operator_top = -1;

int precedence(char op) {
    if (op == '*' || op == '/')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return 0;
}

void add_number(double value) {
    output[output_count].value = value;
    output[output_count].is_operator = 0;
    output_count++;
}

void add_operator(char op) {
    output[output_count].op = op;
    output[output_count].is_operator = 1;
    output_count++;
}

int convert_to_postfix(char expression[]) {
    int i = 0;
    int expecting_operand = 1;

    while (expression[i] != '\0') {

        if (isspace((unsigned char)expression[i])) {
            i++;
            continue;
        }

        if (isdigit((unsigned char)expression[i]) ||
            expression[i] == '.') {

            if (!expecting_operand)
                return 0;

            char *end;
            double number = strtod(&expression[i], &end);

            if (end == &expression[i])
                return 0;

            add_number(number);
            i = (int)(end - expression);
            expecting_operand = 0;
        }

        else if (expression[i] == '(') {

            if (!expecting_operand)
                return 0;

            operators[++operator_top] = '(';
            i++;
        }

        else if (expression[i] == ')') {

            if (expecting_operand)
                return 0;

            while (operator_top >= 0 &&
                   operators[operator_top] != '(') {

                add_operator(operators[operator_top--]);
            }

            if (operator_top < 0)
                return 0;

            operator_top--;
            i++;
            expecting_operand = 0;
        }

        else if (strchr("+-*/", expression[i])) {

            if (expecting_operand)
                return 0;

            char current = expression[i];

            while (operator_top >= 0 &&
                   operators[operator_top] != '(' &&
                   precedence(operators[operator_top]) >=
                   precedence(current)) {

                add_operator(operators[operator_top--]);
            }

            operators[++operator_top] = current;
            i++;
            expecting_operand = 1;
        }

        else {
            return 0;
        }

        if (output_count >= MAX - 1 ||
            operator_top >= MAX - 1)
            return 0;
    }

    if (expecting_operand)
        return 0;

    while (operator_top >= 0) {

        if (operators[operator_top] == '(')
            return 0;

        add_operator(operators[operator_top--]);
    }

    return 1;
}

int evaluate_postfix(double *answer) {
    double stack[MAX];
    int top = -1;

    for (int i = 0; i < output_count; i++) {

        if (!output[i].is_operator) {
            stack[++top] = output[i].value;
        }

        else {
            if (top < 1)
                return 0;

            double b = stack[top--];
            double a = stack[top--];

            switch (output[i].op) {

                case '+':
                    stack[++top] = a + b;
                    break;

                case '-':
                    stack[++top] = a - b;
                    break;

                case '*':
                    stack[++top] = a * b;
                    break;

                case '/':
                    if (b == 0)
                        return 0;

                    stack[++top] = a / b;
                    break;
            }
        }
    }

    if (top != 0)
        return 0;

    *answer = stack[top];
    return 1;
}

int main() {
    char expression[MAX];
    double answer;

    printf("Enter mathematical expression: ");

    if (!fgets(expression, sizeof(expression), stdin)) {
        printf("Input error!\n");
        return 1;
    }

    if (!convert_to_postfix(expression)) {
        printf("Invalid expression!\n");
        return 1;
    }

    if (!evaluate_postfix(&answer)) {
        printf("Calculation error!\n");
        return 1;
    }

    printf("\nResult: %.2f\n", answer);

    return 0;
}
