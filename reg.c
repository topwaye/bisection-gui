/*
 * reg.c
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

#include <assert.h>

#include "user.h"

#define FUNCS_PER_ROW           32

typedef void ( * add_t ) ( void );

const add_t add_func [ ] [ FUNCS_PER_ROW ] =
{
    {
        add_1, add_2, add_3, add_4, add_5, add_6, add_7, add_8, add_9, add_10,
        add_11, add_12, add_13, add_14, add_15, add_16, add_17, add_18, add_19, add_20,
        add_21, add_22, add_23, add_24, add_25, add_26, add_27, add_28, add_29, add_30,
        add_31
    },
    {
        add_32, add_33, add_34, add_35, add_36, add_37, add_38, add_39, add_40, add_41
    },
    {
        add_42, add_43, add_44, add_45, add_46, add_47, add_48, add_49, add_50, add_51
    },
    {
        add_52, add_53, add_54, add_55, add_56, add_57, add_58, add_59, add_60, add_61
    },
    {
        add_62, add_63
    }
};

const int row_count = sizeof ( add_func ) / sizeof ( add_func [ 0 ] );

int get_func_group_count ( void )
{
    return row_count;
}

int run ( int group )
{
    const add_t * pp;

    if ( group < 0 || group >= row_count )
        return -1;

    pp = * ( add_func + group );
    while ( * pp )
        ( * pp ++ ) ( );

    return 0;
}
