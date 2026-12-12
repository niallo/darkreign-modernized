// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x2a40, 0x2b67) (size 295).
// Queue symbol: provisional_sub_2a40.
// Source unit: D:\Dev\Projects\DarkReign\Expressn.c (multiplicative '*' / '/' precedence level).

typedef char ExpressnToken[80];

extern "C" {
// Existing claimed callee at RVA 0x2b70 (src/parse_it_unary_power.cpp).
double __fastcall provisional_sub_2b70(void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens, int *types,
    int *outType, int *outInteger, int *error);
}

extern "C" double Expressn_ParseMulDiv(void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens, int *types,
    int *outType, int *outInteger, int *error)
{
    int integral, integer;
    double value = provisional_sub_2b70(context, position, limit, integers,
        numbers, tokens, types, &integral, &integer, error);

    if (*position <= limit) {
        char op;
        while ((op = tokens[*position][0]) == '*' || op == '/') {
            ++*position;
            int rhsIntegral, rhsInteger;
            double rhs = provisional_sub_2b70(context, position, limit, integers,
                numbers, tokens, types, &rhsIntegral, &rhsInteger, error);
            integral = integral && rhsIntegral;
            if (integral) {
                if (op == '*') {
                    integer *= rhsInteger;
                } else {
                    integer /= rhsInteger;
                }
            } else {
                if (op == '*') {
                    value *= rhs;
                } else {
                    value /= rhs;
                }
            }
        }
    }

    *outType = integral;
    if (integral) {
        *outInteger = integer;
        return *outInteger;
    }
    *outInteger = (int)value;
    return value;
}
