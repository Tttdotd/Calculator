#ifndef CALCULATOR_H
#define CALCULATOR_H

typedef enum {
    CALC_OK,
    CALC_INVALID_EXPR,
    CALC_INF
} CalcStatus;

CalcStatus evaluate(char *expression, double *result);

#endif
