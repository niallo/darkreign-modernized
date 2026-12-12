// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE decoded [0x2910, 0x2a33)
// Queue symbol: provisional_sub_2910 (Expressn.c additive expression parser)

typedef char ExpressnToken[80];

extern "C" {
double __fastcall Expressn_ParseMulDiv(
    void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens, int *types,
    int *outType, int *outInteger, int *error);
}

extern "C" double __fastcall Expressn_ParseAdditive(
    void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens, int *types,
    int *outType, int *outInteger, int *error)
{
    double value;
    double rhsValue;
    int integral;
    int rhsIntegral;
    int integer;
    int rhsInteger;
    char op;

    value = Expressn_ParseMulDiv(
        context, position, limit, integers, numbers, tokens, types,
        &integral, &integer, error);

    if (*position <= limit) {
        while ((op = tokens[*position][0]) == '+' || op == '-') {
            ++*position;
            rhsValue = Expressn_ParseMulDiv(
                context, position, limit, integers, numbers, tokens, types,
                &rhsIntegral, &rhsInteger, error);

            integral = integral && rhsIntegral;
            if (integral) {
                if (op == '+') {
                    integer += rhsInteger;
                } else {
                    integer -= rhsInteger;
                }
            } else {
                if (op == '+') {
                    value = rhsValue + value;
                } else {
                    value = value - rhsValue;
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
