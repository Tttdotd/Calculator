#include <stdio.h>

#define MAX_EXPRESSION_LENGTH 100

int is_digit(char c) {
	return (c >= '0' && c <= '9') || c == '.';
}

int term_end(char c) {
	return c == '+' || c == '-' || c == '\0';
}

int expression_end(char c) {
	return c == '\0';
}

double parse_float(char *str, int *consumed) {
	int sign = 1;
	int start = 0;
	if (str[0] == '-') {
		sign = -1;
		start ++;
	}
	if (str[0] == '+') {
		start ++;
	}

	double left = 0;
	double right = 0, weight = 0.1;
	int flag = 1;

	int cur;
	for (cur = start; is_digit(str[cur]); cur ++) {
		if (str[cur] == '.') {
			flag = 0;
			continue;
		}

		if (flag) {
			left = left * 10.0 + (str[cur] - '0');
		} else {
			right = right + weight * (double)(str[cur] - '0');
			weight /= 10.0;
		}
	}

	*consumed += cur + 1;

	return (left + right) * sign;
}

double eval_term(char *str, int *consumed) {
	//double result = parse_float(expression, consumed);
	//while (!term_end());
}

double evaluate(char *expression) {
	int consumed = -1;

	double result = parse_float(expression, &consumed);
	while (!expression_end(expression[consumed])) {
		char operation = expression[consumed];
		double number = parse_float(expression + consumed + 1, &consumed);
		if (operation == '+') {
			result = result + number;
		} else if (operation == '-') {
			result = result - number;
		}
	}

	return result;
}

int main() {
	char expression[MAX_EXPRESSION_LENGTH];
	printf("%s", "please input the expression:");
	scanf("%s", expression);

	double result = evaluate(expression);
	int flag = 1;
	
	if (flag) {
		printf("the result is %f", result);
	} else {
		printf("Invalid operation!");
	}

	return 0;
}
