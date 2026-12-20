/* IMPLEMENTATION GUIDE — list.c
 * Goal: provide intrusive doubly linked list primitives with no hidden allocation. Define
 * a node type and sentinel-head convention. Implement init, empty, insert-before/after,
 * push/pop and remove; decide whether removed links become NULL or self-linked. Document
 * that container objects own nodes and that one node cannot belong to multiple lists at
 * once. Provide safe iteration macros only if they remain readable and evaluate inputs
 * once. These helpers do not synchronize; callers protect shared lists. Test empty/single
 * node transitions, head/tail insertion and repeated removal policy.
 */
