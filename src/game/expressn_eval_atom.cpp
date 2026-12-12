// Expressn.c relational expression parser (<, >, <=, >=).
// Retail target: GOG 2.1.0.46 DKREIGN.EXE [0x26d0, 0x290b) (571 bytes).
// Queue/provisional symbol: provisional_sub_26d0.
#ifndef DR_PORT_NATIVE

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#endif

typedef char ExpressnToken[80];

extern "C" double __fastcall Expressn_ParseAdditive(
    void *context, int *position, int limit, int *integers, double *numbers,
    ExpressnToken *tokens, int *types, int *outType, int *outInteger, int *error);

extern "C" double __fastcall Expressn_EvalRelational(
    void *context, int *position, int limit, int *integers, double *numbers,
    ExpressnToken *tokens, int *types, int *outType, int *outInteger, int *error)
{
    int leftInt, leftIsInt;
    int rightInt, rightIsInt;
    double leftVal, rightVal;
    int done, isGreater, isGreaterEqual, isLess, isLessEqual;

    done = 0;
    isGreaterEqual = 0;
    isLess = 0;
    isLessEqual = 0;

    leftVal = Expressn_ParseAdditive(context, position, limit, integers,
        numbers, tokens, types, &leftIsInt, &leftInt, error);

    if (*position <= limit) {
        isGreater = !memcmp(tokens[*position], ">", sizeof(">"));
        if (!isGreater) {
            isLess = !memcmp(tokens[*position], "<", sizeof("<"));
            if (!isLess) {
                done = 1;
            }
        }
    } else {
        done = 1;
    }

    if (!done) {
        ++*position;
        if (!memcmp(tokens[*position], "=", sizeof("="))) {
            if (isGreater) {
                isGreaterEqual = 1;
                isGreater = 0;
            }
            if (isLess) {
                isLess = 0;
                isLessEqual = 1;
            }
            ++*position;
        }

        rightVal = Expressn_ParseAdditive(context, position, limit, integers,
            numbers, tokens, types, &rightIsInt, &rightInt, error);

        leftIsInt = leftIsInt && rightIsInt;
        if (leftIsInt) {
            if (isGreaterEqual) {
                leftInt = (rightInt <= leftInt);
            }
            if (isLessEqual) {
                leftInt = (rightInt >= leftInt);
            }
            if (isGreater) {
                leftInt = (rightInt < leftInt);
            }
            if (isLess) {
                leftInt = (rightInt > leftInt);
            }
        } else {
            if (isGreaterEqual) {
                leftInt = (rightVal <= leftVal);
            }
            if (isLessEqual) {
                leftInt = (rightVal >= leftVal);
            }
            if (isGreater) {
                leftInt = (rightVal < leftVal);
            }
            if (isLess) {
                leftInt = (rightVal > leftVal);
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
