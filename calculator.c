#include "calculator.h"

#define MAX_EXPRESSION_LENGTH 100

CalcStatus eval_expression(char *expression, int *cur, double *result);

int is_digit(char c) {
	return (c >= '0' && c <= '9') || c == '.';
}

int is_valid (char c) {
    int is_operator = c == '+' || c == '-' || c == '*' || c == '/';
    return is_digit(c) || is_operator || c == ')' || c == '(';
}

int term_end(char c) {
	return c == '+' || c == '-' || c == '\0' || c == ')';
}

int expression_end(char c) {
	return c == '\0' || c == ')';
}

CalcStatus parse_float(char *expression, int *cur, double *result) {
	int sign = 1;
	int start = *cur;

	double left = 0;
	double right = 0, weight = 0.1;
	int flag = 1;

	int i;
	for (i = start; is_digit(expression[i]); i++) {
        //-1 + 1 is valid
        if (i == start && expression[i] == '-') {
            sign = -1;
            continue;
        }
        //+1 + 1 is invalid
        if (i == start && expression[i] == '+') {
            return CALC_INVALID_EXPR;
        }

		if (expression[i] == '.') {
            if (flag) {
			    flag = 0;
			    continue;
            } else {
                return CALC_INVALID_EXPR;
            }
		}

		if (flag) {
			left = left * 10.0 + (expression[i] - '0');
		} else {
			right = right + weight * (double)(expression[i] - '0');
			weight /= 10.0;
		}
	}

	*cur = i;

    *result = (left + right) * sign;
	return CALC_OK;
}

CalcStatus eval_factor(char *expression, int *cur, double *result) {
	if (expression[*cur] == '(') {
		*cur += 1;
		CalcStatus status = eval_expression(expression, cur, result);

        if (status != CALC_OK) {
            return status;
        }

        if (expression[*cur] != ')') {
            return CALC_INVALID_EXPR;
        }

		*cur += 1;
        return CALC_OK;
	} else if (is_digit (expression[*cur])){
		return parse_float(expression, cur, result);
	} else {
        return CALC_INVALID_EXPR;
    }
}

CalcStatus eval_term(char *expression, int *cur, double *result) {
	CalcStatus status = eval_factor(expression, cur, result);
    if (status != CALC_OK) {
        return status;
    }
	while (!term_end(expression[*cur])) {
        if (!is_valid (expression[*cur])) {
            return CALC_INVALID_EXPR;
        }
		char operation = expression[*cur];
		*cur += 1;

		double number = 0.0;
        CalcStatus status = eval_factor (expression, cur, &number);
        if (status != CALC_OK) {
            return status;
        }

		if (operation == '*') {
			*result *= number;
		} else if (operation == '/') {
            if (*result == 0 && number == 0) {
                return CALC_INVALID_EXPR;
            } else if (number == 0) {
                return CALC_INF;
            }

			*result /= number;
		} else {
            return CALC_INVALID_EXPR;
        }
	}
	return CALC_OK;
}

CalcStatus eval_expression(char *expression, int *cur, double *result) {
	CalcStatus status = eval_term(expression, cur, result);
    if (status != CALC_OK) {
        return status;
    }
	while (!expression_end(expression[*cur])) {
        if (!is_valid (expression[*cur])) {
            return CALC_INVALID_EXPR;
        }
		char operation = expression[*cur];
		*cur += 1;

		double number = 0.0;
        CalcStatus status = eval_term (expression, cur, &number);
        if (status != CALC_OK) {
            return status;
        }

		if (operation == '+') {
			*result += number;
		} else if (operation == '-') {
			*result -= number;
		} else {
            return CALC_INVALID_EXPR;
        }
	}

	return CALC_OK;
}

CalcStatus evaluate(char *expression, double *result) {
	int cur = 0;
    CalcStatus status = eval_expression (expression, &cur, result);
    if (expression[cur] == '\0')
        return status;
    else
        return CALC_INVALID_EXPR;
}
