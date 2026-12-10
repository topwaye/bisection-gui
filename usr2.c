/*
 * usr2.c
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

#include <stdio.h>

#include "kernel.h"
#include "render.h"
#include "dict.h"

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

void insert_32 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_100 );
    struct en_word * segment_2 = new_word ( word_11 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_47 )                        /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_33 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_100 );
    struct en_word * segment_2 = new_word ( word_103 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_47 )                        /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* break zone */
        new_word ( word_12 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_34 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_100 );
    struct en_word * segment_2 = new_word ( word_102 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_48 )                        /* complement zone */
    );

    link_words
    (
        3,
        segment_2,                                  /* break zone */
        new_word ( word_11 ),                       /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_35 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_100 );
    struct en_word * segment_2 = new_word ( word_102 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_48 )                        /* complement zone */
    );

    link_words
    (
        3,
        segment_2,                                  /* break zone */
        new_word ( word_103 ),                      /* break zone */
        new_word ( word_12 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_36 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word_with_negation ( word_100 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_48 ),                       /* complement zone */
        new_word ( word_42 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_42, 0, jump );
}

void insert_37 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_41 );
    struct en_word * segment_2 = new_word ( word_49 );

    link_words
    (
        1,
        segment_1                                   /* complement zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    /* inserting a subject */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_49, 0, jump );
}

void insert_38 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_104 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_50 ),                       /* complement zone */
        new_word ( word_51 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_51, 0, jump );
}

void insert_39 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_100 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_51 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_51, 0, jump );
}

void insert_40 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_104 );

    link_words
    (
        6,
        segment_1,                                  /* break zone */
        new_word ( word_52 ),                       /* complement zone */
        new_word ( word_53 ),                       /* object zone */
        new_word ( word_54 ),                       /* object zone */
        new_word ( word_55 ),                       /* object zone */
        new_word ( word_56 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_41 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_101 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_53 ),                       /* complement zone */
        new_word ( word_59 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words ( 6, segment_1,
                 new_word ( word_57 ), new_word ( word_58 ), new_word ( word_55 ), new_word ( word_21 + 1 ),
                 new_word ( word_58 + 1 ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_42 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word_with_negation ( word_104 );

    link_words
    (
        4,
        segment_1,                                  /* break zone */
        new_word ( word_60 ),                       /* complement zone */
        new_word ( word_11 ),                       /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_43 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_104 );
    struct en_word * segment_2 = new_word ( word_60 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_11 ),                       /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* complement zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_44 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_110 );
    struct en_word * segment_2 = new_word ( word_61 );

    link_words
    (
        4,
        segment_1,                                  /* break zone */
        new_word ( word_109 ),                      /* break zone */
        new_word ( word_17 ),                       /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_62 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_61, 0, jump );
}

void insert_with_starting_point_2 ( struct en_word * starting )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_17 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* forming sentence 1 */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4 */

    struct en_word * segment_3 = new_word ( word_104 );
    struct en_word * segment_4 = word_null;

    link_words
    (
        3,
        segment_3,                                  /* break zone */
        new_word ( word_50 ),                       /* complement zone */
        new_word_with_negation ( word_19 )          /* object zone */
    );

    link_words
    (
        1,
        segment_4                                   /* object zone */
    );

    /* inserting subject 1 */

    link_words ( 2, segment_3, new_word ( word_b ) );

    /* forming sentence 2 */

    link_lines ( 2, segment_3, segment_4 );

    new_sentence ( sentence + 1, segment_3, starting, 0, jump );
}

void insert_45 ( void )
{
    insert_with_starting_point_2 ( NULL );
}

void insert_46 ( void )
{
    insert_with_starting_point_2 ( word_null );
}

void insert_47 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_45 );
    struct en_word * segment_2 = new_word ( word_51 );

    link_words
    (
        1,
        segment_1                                   /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_46 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_51, 0, jump );
}

void insert_48 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_63 );

    link_words
    (
        4,
        segment_1,                                  /* complement zone */
        new_word ( word_12 ),                       /* object zone */
        new_word ( word_53 ),                       /* object zone */
        new_word ( word_59 )                        /* object zone */
    );

    /* inserting a subject */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_49 ( void )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_102 );

    link_words
    (
        5,
        segment_1,                                  /* break zone */
        new_word ( word_103 ),                      /* break zone */
        new_word ( word_27 ),                       /* break zone */
        new_word_with_negation ( word_102 + 1 ),    /* break zone */
        new_word ( word_103 + 1 )                   /* break zone */
    );

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_with_starting_point_3 ( struct en_word * starting )
{
    /* forming a complement-object segment */

    struct en_word * segment_1 = new_word ( word_101 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_64 )                        /* complement zone */
    );

    /* inserting a subject */

    link_words_ahead ( 2, segment_1, new_word ( word_c ) );
    segment_1 = word_c;

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, starting, 0, jump );
}

void insert_50 ( void )
{
    insert_with_starting_point_3 ( NULL );
}

void insert_51 ( void )
{
    insert_with_starting_point_3 ( word_64 );
}

void insert_52 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_100 );
    struct en_word * segment_2 = new_word ( word_102 );
    struct en_word * segment_3 = new_word ( word_49 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_65 )                        /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* break zone */
        new_word ( word_41 )                        /* complement zone */
    );

    link_words
    (
        1,
        segment_3                                   /* complement zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 3, segment_1, segment_2, segment_3 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_53 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_67 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_68 )                        /* object zone */
    );

    /* inserting a subject */

    link_words_ahead ( 4, segment_1, new_word ( word_b ), new_word ( word_66 ), new_word ( word_35 ) );
    segment_1 = word_b;

    /* forming a sentence */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_54 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_11 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* inserting subject 1 */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming sentence 1 */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_12, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3 */

    struct en_word * segment_3 = new_word ( word_101 );

    link_words
    (
        2,
        segment_3,                                  /* break zone */
        new_word_with_negation ( word_19 )          /* complement zone */
    );

    /* inserting subject 2 */

    link_words_ahead ( 2, segment_3, word_null );
    segment_3 = word_null;

    /* forming sentence 2 */

    link_lines ( 1, segment_3 );

    new_sentence ( sentence + 1, segment_3, NULL, 0, jump );
}

void insert_55 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_69 );
    struct en_word * segment_2 = new_word ( word_11 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_35 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_56 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_105 );
    struct en_word * segment_2 = new_word ( word_71 );

    link_words
    (
        2,
        segment_1,                                  /* break zone */
        new_word ( word_70 )                        /* complement zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_12 )                        /* object zone */
    );

    /* inserting a subject */

    link_words ( 2, segment_1, new_word ( word_12 + 1 ) );

    /* forming a sentence */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_12, 0, jump );
}

void insert_57 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word_with_negation ( word_105 );
    struct en_word * segment_2 = new_word ( word_72 );
    struct en_word * segment_3 = new_word ( word_104 );

    link_words
    (
        3,
        segment_1,                                  /* break zone */
        new_word ( word_11 ),                       /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* sentence zone */
    );

    struct en_word word_0 [ ] = { { "(play)" }, { "(cards)" } };

    link_words
    (
        3,
        segment_3,                                  /* break zone */
        word_0,                                     /* complement zone */
        word_0 + 1                                  /* object zone */
    );

    /* inserting subjects */

    link_words_ahead ( 2, segment_1, new_word ( word_c ) );
    segment_1 = word_c;
    link_words ( 2, segment_3, new_word ( word_b ) );

    /* forming a sentence */

    link_lines ( 3, segment_1, segment_2, segment_3 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_58 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_73 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_104 );

    link_words
    (
        2,
        segment_1,                                  /* sentence zone */
        new_word ( word_74 )                        /* sentence zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        3,
        segment_3,                                  /* break zone */
        new_word ( word_50 ),                       /* complement zone */
        new_word_with_negation ( word_19 )          /* object zone */
    );

    /* inserting subjects */

    link_words_ahead ( 2, segment_2, new_word ( word_b ) );
    segment_2 = word_b;
    link_words ( 2, segment_3, new_word ( word_b + 1 ) );

    /* forming a sentence */

    link_lines ( 3, segment_1, segment_2, segment_3 );

    new_sentence ( sentence, segment_1, NULL, 0, jump );
}

void insert_59 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_73 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_50 );

    link_words
    (
        2,
        segment_1,                                  /* sentence zone */
        new_word ( word_74 )                        /* sentence zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word_with_negation ( word_19 )          /* object zone */
    );

    /* inserting subjects */

    link_words_ahead ( 2, segment_2, new_word ( word_b ) );
    segment_2 = word_b;
    link_words_ahead ( 2, segment_3, new_word ( word_b + 1 ) );
    segment_3 = word_b + 1;

    /* forming a sentence */

    link_lines ( 3, segment_3, segment_1, segment_2 );

    new_sentence ( sentence, segment_3, NULL, 0, jump );
}

void insert_60 ( void )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* inserting subject 1 */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming sentence 1 */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4 */

    struct en_word * segment_3 = new_word ( word_104 );
    struct en_word * segment_4 = new_word ( word_73 );

    link_words
    (
        3,
        segment_3,                                  /* break zone */
        new_word ( word_50 ),                       /* complement zone */
        new_word_with_negation ( word_19 )          /* object zone */
    );

    link_words
    (
        2,
        segment_4,                                  /* object zone */
        word_null                                   /* object zone */
    );

    /* inserting subject 2 */

    link_words ( 2, segment_3, new_word ( word_b + 1 ) );

    /* forming sentence 2 */

    link_lines ( 2, segment_3, segment_4 );

    new_sentence ( sentence + 1, segment_3, word_73, 0, jump );
}

void insert_61 ( void )
{
    /* forming complement-object segment 1, 2 */

    struct en_word * segment_1 = new_word ( word_11 );
    struct en_word * segment_2 = new_word ( word_62 );

    link_words
    (
        2,
        segment_1,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_2                                   /* object zone */
    );

    /* inserting subject 1 */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming sentence 1 */

    link_lines ( 2, segment_1, segment_2 );

    new_sentence ( sentence, segment_1, word_62, 0, NULL );

    /* filling word_null */

    new_null_word ( word_null, sentence );

    /* forming complement-object segment 3, 4 */

    struct en_word * segment_3 = new_word ( word_50 );
    struct en_word * segment_4 = new_word ( word_73 );

    link_words
    (
        2,
        segment_3,                                  /* complement zone */
        new_word_with_negation ( word_19 )          /* object zone */
    );

    link_words
    (
        2,
        segment_4,                                  /* object zone */
        word_null                                   /* object zone */
    );

    /* inserting subject 2 */

    link_words_ahead ( 2, segment_3, new_word ( word_b + 1 ) );
    segment_3 = word_b + 1;

    /* forming sentence 2 */

    link_lines ( 2, segment_3, segment_4 );

    new_sentence ( sentence + 1, segment_3, NULL, 0, jump );
}
