/*
 * dict.h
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
 * note: a predicate can express a complete meaning on its own without the help of other words. in English, there are only 2 predicates,
 *       'do' and 'be', which have already degenerated into break syllables, so we no longer use the predicate concept. instead, we use
 *       the complement concept.
 * note: the structure for a negative statement is 'subject + NOT + complement', where 'NOT' is a break syllable version of 'not',
 *       that is, both 'don't' and 'aren't' are equivalent to 'NOT'!
 *
 * in ancient times, there were no subjects, only complement-object phrases. in modern times, when constructing a sentence, we need
 * to insert a subject into these complement-object phrases.
 *
 * the language formula for English is as follows:
 *
 *              +
 *     +        S
 *     C        C          O
 *    ---  =>  ---  =>  + -----
 *     O        O          S C
 *
 * the language formula extension for English is as follows:
 *
 *              +
 *     +        S
 *     +        +
 *     +        +
 *     C        C          O
 *    ---  =>  ---  =>  + -------------
 *     O        O          S ( + + C )
 *
 *  +: a break syllable, like 'do' or 'be'.
 *  S: a subject.
 *  C: a complement, which can be a verb, preposition, adjective, or noun, overlaid with break syllables.
 *  O: an object.
 *
 * here are example sentences applying the above formula:
 *
 * 1. who are you ?
 *
 *      #            #
 *    ----- => + ---------
 *    + who      you * who
 *
 * 2. what do you think you play ?
 *                                                          what
 *                                                       ----------
 *       #     what           #            what          you * play
 *    -------; ----; => + ----------- * ---------- => + ------------
 *    + think  play       you * think   you * play       you * think
 *
 * 3. don't you want me to play with him ?
 *                                                                            him
 *                                                                            ----
 *      me      #     him           me         #      him           me        with
 *    ------; ------; ---- => - ---------- * ------ * ---- => - ---------- * ------
 *    - want  + play  with      you * want   + play   with      you * want   + play
 *
 * 4. my love shall in my verse ever live young.
 *
 *    my + verse        young                                young                                       young                my + verse
 *    ----------; -----------------; => + -------------------------------------------- => + ------------------------------- * ----------
 *        in      + ( ever + live )                       my + verse                        ( my + love ) * ( ever + live )       in
 *                                        ( my + love ) * ---------- * ( ever + live )
 *                                                            in
 * 5. would you have been playing cards ?
 *
 *        cards                  cards
 *    ------------- => + ---------------------
 *    + + + playing      you * ( + + playing )
 *
 * 6. don't be bad.
 *
 *       #                 #
 *    ------- => - -------------------
 *    - + bad      [ you ] * ( + bad )
 *
 * note: English is multiplication and division. ( the positive and negative signs are transferable in multiplication, while division is
 *       viewed from a Y-axis perspective rather than an X-axis perspective! )
 * note: all the thinking in our brains is just mathematical permutations and combinations.
 *
 * https://github.com/topwaye/bisection-gui
 */

#ifndef DICT_H
#define DICT_H

/* complement-object phrases */

extern struct en_word word_11 [ ];
extern struct en_word word_12 [ ];

extern struct en_word word_13 [ ];
extern struct en_word word_14 [ ];

extern struct en_word word_15 [ ];

extern struct en_word word_16 [ ];

extern struct en_word word_17 [ ];
extern struct en_word word_18 [ ];

extern struct en_word word_19 [ ];

extern struct en_word word_20 [ ];
extern struct en_word word_21 [ ];
extern struct en_word word_22 [ ];

extern struct en_word word_23 [ ];
extern struct en_word word_24 [ ];
extern struct en_word word_25 [ ];

extern struct en_word word_26 [ ];
extern struct en_word word_27 [ ];
extern struct en_word word_28 [ ];

extern struct en_word word_29 [ ];
extern struct en_word word_30 [ ];

extern struct en_word word_31 [ ];
extern struct en_word word_32 [ ];

extern struct en_word word_33 [ ];

extern struct en_word word_34 [ ];
extern struct en_word word_35 [ ];

extern struct en_word word_36 [ ];

extern struct en_word word_37 [ ];

extern struct en_word word_38 [ ];

extern struct en_word word_39 [ ];
extern struct en_word word_40 [ ];

extern struct en_word word_41 [ ];
extern struct en_word word_42 [ ];

extern struct en_word word_43 [ ];
extern struct en_word word_44 [ ];

extern struct en_word word_45 [ ];
extern struct en_word word_46 [ ];

extern struct en_word word_47 [ ];

extern struct en_word word_48 [ ];
extern struct en_word word_49 [ ];

extern struct en_word word_50 [ ];
extern struct en_word word_51 [ ];

extern struct en_word word_52 [ ];
extern struct en_word word_53 [ ];
extern struct en_word word_54 [ ];
extern struct en_word word_55 [ ];
extern struct en_word word_56 [ ];

extern struct en_word word_57 [ ];
extern struct en_word word_58 [ ];

extern struct en_word word_59 [ ];

extern struct en_word word_60 [ ];

extern struct en_word word_61 [ ];
extern struct en_word word_62 [ ];

extern struct en_word word_63 [ ];

extern struct en_word word_64 [ ];

extern struct en_word word_65 [ ];

extern struct en_word word_66 [ ];

extern struct en_word word_67 [ ];
extern struct en_word word_68 [ ];

extern struct en_word word_69 [ ];

extern struct en_word word_70 [ ];

extern struct en_word word_71 [ ];

extern struct en_word word_72 [ ];

extern struct en_word word_73 [ ];
extern struct en_word word_74 [ ];

/* break syllables */

extern struct en_word word_100 [ ];
extern struct en_word word_101 [ ];
extern struct en_word word_102 [ ];
extern struct en_word word_103 [ ];

extern struct en_word word_104 [ ];
extern struct en_word word_105 [ ];

extern struct en_word word_106 [ ];

extern struct en_word word_107 [ ];
extern struct en_word word_108 [ ];
extern struct en_word word_109 [ ];

extern struct en_word word_110 [ ];

extern struct en_word word_111 [ ];

/* subjects */

extern struct en_word word_b [ ];
extern struct en_word word_c [ ];

/* word_null: the only entry point where a sentence is nested */

extern struct en_word word_null [ ];

/* sentences */

extern struct en_content sentence [ ];

#endif
