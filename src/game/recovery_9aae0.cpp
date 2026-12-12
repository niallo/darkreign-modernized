// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x9aae0 (95 B).
// Queue provisional symbol: provisional_sub_9aae0.
// Semantic name: Tfendcnd_ParseLinkedCondition.

struct Tfparse;
struct GenLinkedList;

struct EndConditionRecord {
    int reserved00;
    int field04;
    int field08;
    GenLinkedList *idList;
    int reserved10;
    int reserved14;
    int thresholdValue;
};

extern "C" {
GenLinkedList *__fastcall GLL_Create(void);
int __fastcall Tfparse_ExpectEmptyParens(Tfparse *parser);
int __fastcall Tfparse_ReadInteger(Tfparse *parser, int *outValue);
int __fastcall Tfparse_ReadLinkedIntegers(Tfparse *parser, GenLinkedList *outList);
}

extern "C" int __fastcall Tfendcnd_ParseLinkedCondition(
    Tfparse *parser,
    EndConditionRecord *condition,
    int hasThreshold
) {
    condition->field04 = 0;
    condition->field08 = 0;
    condition->idList = GLL_Create();

    if (!hasThreshold) {
        if (!Tfparse_ExpectEmptyParens(parser)) {
            return 0;
        }
    } else {
        if (!Tfparse_ReadInteger(parser, &condition->thresholdValue)) {
            return 0;
        }
    }

    return Tfparse_ReadLinkedIntegers(parser, condition->idList);
}
