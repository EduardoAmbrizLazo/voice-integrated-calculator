/* Integer calculator: 6-digit entry, + - x, chaining, unary minus, overflow. */
#include <string.h>
#include "calc.h"
#include "util.h"

void calc_clear(calc_t *c) { memset(c, 0, sizeof *c); }

static bool apply(calc_t *c, int32_t rhs)
{
    int64_t r = c->acc;
    c->l_lhs = c->acc; c->l_rhs = rhs; c->l_op = c->op;
    switch (c->op) {
    case '+': r += rhs; break;
    case '-': r -= rhs; break;
    case '*': r *= rhs; break;
    }
    if (r > CALC_LIMIT || r < -CALC_LIMIT) { c->error = true; return false; }
    c->acc = (int32_t)r;
    return true;
}

static int32_t take_entry(calc_t *c)
{
    int32_t v = c->neg ? -c->entry : c->entry;
    c->entry = 0; c->ndig = 0; c->neg = false;
    return v;
}

void calc_digit(calc_t *c, int d)
{
    if (c->error || c->result) calc_clear(c);          /* a digit starts a new sum */
    if (c->ndig >= CALC_MAX_DIGITS) return;
    if (c->ndig == 1 && c->entry == 0) c->ndig = 0;    /* no leading zeros */
    c->entry = c->entry * 10 + d;
    c->ndig++;
}

void calc_op(calc_t *c, char op)
{
    if (c->error) return;
    if (c->ndig == 0) {
        /* "minus" with no number yet: sign of the number that follows */
        if (op == '-' && (!c->has_acc || c->op)) { c->neg = !c->neg; return; }
        if (!c->has_acc) return;                       /* "plus" with nothing to add to */
        c->op = op;                                    /* continue from result / change op */
        c->result = false;
        return;
    }
    int32_t v = take_entry(c);
    if (c->has_acc && c->op) { if (!apply(c, v)) return; }
    else { c->acc = v; c->has_acc = true; }
    c->op = op;
    c->result = false;
}

void calc_equals(calc_t *c)
{
    if (c->error || c->ndig == 0) return;
    int32_t v = take_entry(c);
    if (c->has_acc && c->op) { if (!apply(c, v)) return; }
    else { c->acc = v; c->has_acc = true; c->l_op = 0; }
    c->op = 0;
    c->result = true;
}

void calc_main(const calc_t *c, char *buf)
{
    if (c->error) { s_put(buf, "OVERFLOW"); return; }
    if (c->ndig || c->neg) {
        char *p = buf;
        if (c->neg) p = s_chr(p, '-');
        if (c->ndig) s_int(p, c->entry);
        return;
    }
    s_int(buf, c->has_acc ? c->acc : 0);
}

void calc_expr(const calc_t *c, char *buf)
{
    char *p = buf;
    *p = 0;
    if (c->l_op && (c->result || c->error)) {
        p = s_int(p, c->l_lhs); p = s_chr(p, ' '); p = s_chr(p, c->l_op); p = s_chr(p, ' ');
        p = s_int(p, c->l_rhs); s_put(p, " =");
    } else if (c->has_acc && c->op) {
        p = s_int(p, c->acc); p = s_chr(p, ' '); s_chr(p, c->op);
    }
}
