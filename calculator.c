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
    /*
     * 前置条件: 
     *  1. expression是一个合法字符串，以'\0'字符结尾
     *  2. cur指向expression的一个合法位置，且该位置的字符没有被消费
     * 
     * 后置条件:
     *  1. 如果返回: CALC_OK
     *      + cur指向一个非数字字符(非'.', '0-9')位置, 且该位置未消费
     *      + result指向当前浮点的值
     *  2. 如果返回: !CALC_OK
     *      + cur指向初始位置
     *      + result不会被更改
     */
	int start = *cur;

	double left = 0;
	double right = 0, weight = 0.1;
	int flag = 1;

	int i;
	for (i = start; is_digit(expression[i]); i++) {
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
    
    //the first char is not digit, this is not a float
    if (i == start) {
        return CALC_INVALID_EXPR;
    }

	*cur = i;

    *result = left + right;
	return CALC_OK;
}

CalcStatus eval_factor(char *expression, int *cur, double *result) {
    /*
     * 前置条件:
     *  1. expression是合法字符串，以'\0'结尾
     *  2. cur指向expression的合法范围，且未被消费
     * 后置条件:
     *  1. 成功消费一个完整的factor
     *  2. cur指向一个尚未消费的字符
     *  3. 至少消费了一个字符
     */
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
	} else {
		return parse_float(expression, cur, result);
	}
}

CalcStatus eval_unary (char *expression, int *cur, double *result) {
    /*
     * 前置条件:
     *  1. expression是一个合法字符串
     *  2. cur指向一个尚未消费的字符
     * 后置条件:
     *  1. 完整消费一个unary
     *  2. cur指向一个未消费的字符
     *  3. 至少消费了一个字符
     */
    char operation = expression[*cur];
    if (operation == '-') {
        *cur += 1;
        double number = 0.0;
        CalcStatus status = eval_unary (expression, cur, &number);
        if (status != CALC_OK) {
            return status;
        }

        *result = -number;
        return CALC_OK;
    } else {
        return eval_factor (expression, cur, result);
    }
}

CalcStatus eval_term(char *expression, int *cur, double *result) {
	CalcStatus status = eval_unary (expression, cur, result);
    if (status != CALC_OK) {
        return status;
    }
	while (expression[*cur] == '*' || expression[*cur] == '/') {
		char operation = expression[*cur];
		*cur += 1;

		double number = 0.0;
        status = eval_unary (expression, cur, &number);
        if (status != CALC_OK) {
            return status;
        }

		if (operation == '*') {
			*result *= number;
		} else {
            if (*result == 0 && number == 0) {
                return CALC_INVALID_EXPR;
            } else if (number == 0) {
                return CALC_INF;
            }

			*result /= number;
		}
	}
	return CALC_OK;
}

CalcStatus eval_expression(char *expression, int *cur, double *result) {
	CalcStatus status = eval_term(expression, cur, result);
    if (status != CALC_OK) {
        return status;
    }
	while (expression[*cur] == '+' || expression[*cur] == '-') {
		char operation = expression[*cur];
		*cur += 1;

		double number = 0.0;
        status = eval_term (expression, cur, &number);
        if (status != CALC_OK) {
            return status;
        }

		if (operation == '+') {
			*result += number;
		} else {
			*result -= number;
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
