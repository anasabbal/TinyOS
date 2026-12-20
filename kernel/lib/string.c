/* IMPLEMENTATION GUIDE — string.c
 * Goal: implement minimal freestanding C string helpers distinct from byte-memory ops.
 * Provide strlen, strcmp, strncpy (with exact C semantics), and only additional functions
 * declared in the public kernel string header. Compare as unsigned char where required,
 * avoid reading beyond terminators, and document whether helpers accept NULL (normally
 * they do not). Keep naming/behavior compatible with compiler expectations and avoid
 * conflicting declarations. Test empty strings, equal/prefix strings, high-bit bytes and
 * strncpy truncation/zero-padding.
 */
