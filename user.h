/*
 * user.h
 *
 * Copyright (C) 1976.12.27 TOP WAYE topwaye@hotmail.com
 *
 * basic human brain language logic shown by a recursive algorithm running on a basic CPU architecture.
 * give a few words to the algorithm, and it gives you an English sentence. this algorithm is called Bisection.
 *
 * for a language, being clearly spoken and clearly heard is the top priority. that is why it is necessary to change the pronunciation
 * of certain words by adding break syllables. for example, 'play' is changed to 'to play', and 'be' is changed to 'to be', that is,
 * add a break syllable as a breakpoint to make the target word sound clearer in the middle of multiple words. another example,
 * 'do' is SUPERFICIALLY overlaid onto a subject to change pronunciation, helping to clearly locate the subject in a sentence.
 *
 * 'not' is a judgment concept in logic. it's a matter of 'true' or 'false'. for example, 'not him' means he is false, that is,
 * he is negated. ( placed in a context of choice, it means a negative choice against him. )
 *
 * 'do' is a predicate that has degenerated into a break syllable. 'don't' is the negation of 'do', which means 'do' is false.
 * ( which means the opposite of 'do' is true. for example, if 'red' is false, then the opposite, 'not red', is true. )
 *
 * negation flips a value by marking the value as false with a negation marker to turn the value into its opposite meaning.
 *
 * both 'do' and 'be' mean 'to merge', and their negatives mean 'not to merge'. in language logic, 'to merge' happens automatically,
 * no matter whether 'do' and 'be' are used. 'not to merge' has to be explicitly indicated using the negative forms of 'do' and 'be'.
 *
 * note: the negatives of 'do' and 'be' only negate themselves, while 'will', 'have', and 'can' have their own meanings, and their
 *       negative forms only negate themselves as well.
 * note: in English, there are only 2 predicates, 'do' and 'be', which have already degenerated into break syllables, so we no longer
 *       use the predicate concept. instead, we use the complement concept.
 * note: the structure for a negative sentence is 'subject NOT', where 'NOT' is a break syllable version of 'not', that is,
 *       both 'don't' and 'aren't' are equivalent to 'NOT'.
 *
 * in ancient times, there were no subjects, only complement-object phrases. in modern times, when constructing a sentence, we need
 * to add a subject to these complement-object phrases.
 *
 * the language formula for English is as follows:
 *
 *            S
 *     +      +                  +          +S |
 *     C  =>  C  =>  S+C(O)  =>  SC(O)  =>   C | O
 *     O      O
 *
 * the language formula extension for English is as follows:
 *
 *            S
 *     +      +
 *     +      +        +          +
 *     +      +        +         ++          +S |
 *     C  =>  C  =>  S+C(O)  =>  SC(O)  =>  ++C | O
 *     O      O
 *
 *  +: a break syllable, like 'do' or 'be', INVISIBLE in our brains.
 *  S: a subject.
 *  C: a complement, which can be a verb, preposition, adjective, or noun, overlaid with break syllables.
 *  O: an object.
 *
 * here are example sentences applying the above formula:
 *
 * 1. who are you ?
 *
 *             +you |
 *              who |
 *
 * 2. what do you think you play ?
 *
 *             +you |
 *            think |
 *              you |
 *             play | what
 *
 * 3. don't you want me to play with him ?
 *
 *             -you |
 *             want | me
 *            +play |
 *             with | him
 *
 * 4. my love shall in my verse ever live young.
 *
 *         +my love |
 *               in | my verse
 *        ever live |
 *            young |
 *
 * 5. would you have been playing cards ?
 *
 *             +you |
 *        ++playing | cards
 *
 * 6. don't be bad.
 *
 *           -[you] |
 *             +bad |
 *
 * note: all the thinking in our brains is just mathematical permutations and combinations.
 *
 * https://github.com/topwaye/bisection-gui
 */

#ifndef USER_H
#define USER_H

/*
 * here is the segment structure used by the following functions:
 *
 *        +------------+
 *     +  | breakpoint |
 *        +------------+
 *     C  | complement |
 *        +------------+
 *     O  |   object   |
 *        +------------+
 *
 * note: a segment contains up to 2 groups: group one where complements and breakpoints belong, and group two where objects belong.
 * note: only complements are overlaid with breakpoints.
 */

extern void add_1 ( void );
extern void add_2 ( void );
extern void add_3 ( void );
extern void add_4 ( void );
extern void add_5 ( void );

extern void add_6 ( void );
extern void add_7 ( void );
extern void add_8 ( void );
extern void add_9 ( void );
extern void add_10 ( void );

extern void add_11 ( void );
extern void add_12 ( void );
extern void add_13 ( void );
extern void add_14 ( void );
extern void add_15 ( void );

extern void add_16 ( void );
extern void add_17 ( void );
extern void add_18 ( void );
extern void add_19 ( void );
extern void add_20 ( void );

extern void add_21 ( void );
extern void add_22 ( void );
extern void add_23 ( void );
extern void add_24 ( void );
extern void add_25 ( void );

extern void add_26 ( void );
extern void add_27 ( void );
extern void add_28 ( void );
extern void add_29 ( void );
extern void add_30 ( void );

extern void add_31 ( void );
extern void add_32 ( void );
extern void add_33 ( void );
extern void add_34 ( void );
extern void add_35 ( void );

extern void add_36 ( void );
extern void add_37 ( void );
extern void add_38 ( void );
extern void add_39 ( void );
extern void add_40 ( void );

extern void add_41 ( void );
extern void add_42 ( void );
extern void add_43 ( void );
extern void add_44 ( void );
extern void add_45 ( void );

extern void add_46 ( void );
extern void add_47 ( void );
extern void add_48 ( void );
extern void add_49 ( void );
extern void add_50 ( void );

extern void add_51 ( void );
extern void add_52 ( void );
extern void add_53 ( void );
extern void add_54 ( void );
extern void add_55 ( void );

extern void add_56 ( void );
extern void add_57 ( void );
extern void add_58 ( void );
extern void add_59 ( void );
extern void add_60 ( void );

extern void add_61 ( void );
extern void add_62 ( void );
extern void add_63 ( void );

#endif
