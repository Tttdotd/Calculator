#include "calculator.h"

#define MAX_EXPRESSION_LENGTH 100

double eval_expression(char *expression, int *cur);

int is_digit(char c) {
	return (c >= '0' && c <= '9') || c == '.';
}

int term_end(char c) {
	return c == '+' || c == '-' || c == '\0' || c == ')';
}

int expression_end(char c) {
	return c == '\0' || c == ')';
}

double parse_float(char *expression, int *cur) {
	int sign = 1;
	int start = *cur;

	double left = 0;
	double right = 0, weight = 0.1;
	int flag = 1;

	int i;
	for (i = start; is_digit(expression[i]); i++) {
        if (i == start && expression[i] == '-') {
            sign = -1;
            continue;
        }
        if (i == start && expression[i] == '+') {
        }
		if (expression[i] == '.') {
			flag = 0;
			continue;
		}

		if (flag) {
			left = left * 10.0 + (expression[i] - '0');
		} else {
			right = right + weight * (double)(expression[i] - '0');
			weight /= 10.0;
		}
	}

	*cur = i;

	return (left + right) * sign;
}

double eval_factor(char *expression, int *cur) {
	double result = 0.0;
	if (expression[*cur] == '(') {
		*cur += 1;
		result = eval_expression(expression, cur);
		*cur += 1;
	} else {
		result = parse_float(expression, cur);
	}
	return result;
}

double eval_term(char *expression, int *cur) {
	double result = eval_factor(expression, cur);
	while (!term_end(expression[*cur])) {
		char operation = expression[*cur];
		*cur += 1;

		double number = eval_factor(expression, cur);
		if (operation == '*') {
			result = result * number;
		} else if (operation == '/') {
			result = result / number;
		}
	}
	return result;
}

double eval_expression(char *expression, int *cur) {
	double result = eval_term(expression, cur);
	while (!expression_end(expression[*cur])) {
		char operation = expression[*cur];
		*cur += 1;

		double number = eval_term(expression, cur);
		if (operation == '+') {
			result = result + number;
		} else if (operation == '-') {
			result = result - number;
		}
	}

	return result;
}

double evaluate(char *expression) {
	int cur = 0;
	return eval_expression(expression, &cur);
}
