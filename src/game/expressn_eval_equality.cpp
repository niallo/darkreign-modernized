// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (Expressn.c)
// Retail RVA: 0x2500 .. 0x26c4 (452 bytes), queue symbol @provisional_sub_2500@40.
// Equality ('==', '!=', 'is', 'isnt') expression parser calling Expressn_EvalRelational (0x26d0).
#ifndef DR_PORT_NATIVE

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#endif

typedef char ExpressnToken[80];

extern "C" {
double __fastcall Expressn_EvalRelational(void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens,
    int *types, int *outType, int *outInteger, int *error);
}

extern "C" double __fastcall Expressn_EvalEquality(void *context, int *position, int limit,
    int *integers, double *numbers, ExpressnToken *tokens,
    int *types, int *outType, int *outInteger, int *error)
{
    double leftVal;
    double rightVal;
    int rightInt;
    int leftInt;
    int leftIsInt;
    int rightIsInt;
    int isEqual;
    int done = 0;

    leftVal = Expressn_EvalRelational(context, position, limit, integers,
        numbers, tokens, types, &leftIsInt, &leftInt, error);

    if (*position > limit) {
        done = 1;
    } else if (tokens[*position][0] == '=') {
        if (tokens[*position + 1][0] == '=') {
            isEqual = 1;
            ++*position;
        }
    } else if (tokens[*position][0] == '!') {
        if (tokens[*position + 1][0] == '=') {
            isEqual = 0;
            ++*position;
        }
    } else {
        isEqual = (memcmp(tokens[*position], "is", sizeof("is")) == 0);
        if (!isEqual) {
            isEqual = memcmp(tokens[*position], "isnt", sizeof("isnt"));
            if (isEqual != 0) {
                done = 1;
            }
        }
    }

    if (!done) {
        ++*position;
        rightVal = Expressn_EvalRelational(context, position, limit, integers,
            numbers, tokens, types, &rightIsInt, &rightInt, error);

        if (leftIsInt && rightIsInt) {
            leftIsInt = 1;
        } else {
            leftIsInt = 0;
        }

        if (leftIsInt) {
            if (isEqual) {
                leftInt = (leftInt == rightInt);
            } else {
                leftInt = (leftInt != rightInt);
            }
        } else {
            if (isEqual) {
                leftInt = (rightVal == leftVal);
            } else {
                leftInt = (rightVal != leftVal);
            }
        }
        leftIsInt = 1;
    }

    *outType = leftIsInt;
    if (leftIsInt) {
        *outInteger = leftInt;
        return *outInteger;
    }
    *outInteger = (int)leftVal;
    return leftVal;
}
