#ifndef DR_RETAIL_STRINGS_H
#define DR_RETAIL_STRINGS_H

/*
 * Self-documenting wrappers for externally bound retail .data/.rdata string
 * symbols in split translation units. Each macro expands to the bound symbol
 * alone (zero codegen impact under VC 4.2), while `./dr status` verifies every
 * literal against the NUL-terminated bytes at that symbol's retail RVA.
 */
#define DR_STR(sym, literal) (sym)

#define DR_ASSERT_AT(line, file_sym, cond_sym, cond_literal) \
    Game_Assert((line), (file_sym), (cond_sym))

#define DR_ASSERT_FILE_AT(line, file_sym, file_literal, cond_sym, cond_literal) \
    Game_Assert((line), (file_sym), (cond_sym))

#endif
