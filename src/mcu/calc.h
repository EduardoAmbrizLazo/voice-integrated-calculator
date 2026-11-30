#ifndef CALC_H
#define CALC_H
#include <stdint.h>
#include <stdbool.h>

#define CALC_MAX_DIGITS 6
#define CALC_LIMIT      999999

typedef struct {
    int32_t acc;     bool has_acc;      /* left operand / running result       */
    int32_t entry;   uint8_t ndig;      /* number being spoken                 */
    bool    neg;                        /* unary minus on the entry            */
    char    op;                         /* pending '+', '-', '*', or 0         */
    bool    result;                     /* display is showing a result         */
    bool    error;                      /* overflow                            */
    int32_t l_lhs, l_rhs; char l_op;    /* last evaluated expression           */
} calc_t;

void calc_clear(calc_t *c);
void calc_digit(calc_t *c, int d);
void calc_op(calc_t *c, char op);
void calc_equals(calc_t *c);
void calc_main(const calc_t *c, char *buf);   /* big line, <= 8 chars   */
void calc_expr(const calc_t *c, char *buf);   /* info line, <= 21 chars */

#endif
