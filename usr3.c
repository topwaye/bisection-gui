/*
 * usr3.c
 *
 * Copyright (C) 1976.12.27 TOP WAYE topwaye@hotmail.com
 *
 * basic human brain language logic shown by a recursive algorithm running on a basic CPU architecture.
 * give a few words to the algorithm, and it gives you an English sentence. this algorithm is called Bisection.
 *
 * for a language, being clearly spoken and clearly heard is the top priority. that is why it is necessary to change the pronunciation
 * of certain words by adding break syllables. for example, 'play' is changed to 'to play', and 'be' is changed to 'to be', that is,
 * add a break syllable as a breakpoint to make the target word sound clearer in the middle of multiple words. another example,
 * 'do' is overlaid onto a subject to change pronunciation, helping to clearly locate the subject in a sentence.
 *
 * 'not' is a judgment concept in logic. it's a matter of 'true' or 'false'. for example, 'not him' means he is false, that is,
 * he is negated. ( placed in a context of choice, it means a negative choice against him. )
 *
 * 'do' is a predicate that has degenerated into a break syllable overlaid onto a subject. 'don't' is the negation of 'do',
 * which means 'do' is false. ( which means the opposite of 'do' is true. for example, if 'red' is false, then the opposite,
 * 'not red', is true. )
 *
 * negation marks a value as false with a negation marker, that is, it turns a value into its opposite meaning to flip a value.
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
 *            @
 *     @      S      @                @
 *     C  =>  C  =>  S + C O => C O + S
 *     O      O
 *
 * the language formula extension for English is as follows:
 *
 *            @
 *     @      S
 *     @      @          @      @
 *     @      @      @   @      @     @
 *     C  =>  C  =>  S + C O => C O + S
 *     O      O
 *
 *  S: a subject.
 *  C: a complement, which can be a verb, preposition, adjective, or noun, which is overlaid with break syllables, like 'do/don't'.
 *  O: an object.
 *
 * here are example sentences applying the above formula:
 *
 * 1. who are you ?
 *    @who # => @you + who # => who # + @you
 *
 * 2. what do you think you play ?
 *    @think #; play what => @you + think # + you + play what => think # + you + play what + @you
 *
 * 3. don't you want me to play with him ?
 *    @want me; @play #; with him => @you + want me + @play # + with him => want me + @play # + with him + @you
 *
 * 4. my love shall in my verse ever live young.
 *    in my verse; ever @live young; => @my love + [ in my verse ] + ever live young => [ in my verse ] + ever live young + @my love
 *
 * 5. would you have been playing cards ?
 *    @@@playing cards => @you + @@playing cards => @@playing cards + @you
 *
 * 6. don't be bad.
 *    @@bad # => @( you ) + @bad # => @bad # + @( you )
 *
 * know that all the thinking in our brains is just mathematical permutations and combinations.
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
 *     @  | breakpoint |
 *        +------------+
 *     C  | complement |
 *        +------------+
 *     O  |   object   |
 *        +------------+
 *
 * note: a segment contains up to 2 groups: group one where complements and breakpoints belong, and group two where objects belong.
 * note: only complements are overlaid with breakpoints.
 */

void insert_62 ( void )
{
    /* forming complement-object segments */

    struct en_word * segment_1 = new_word ( word_74 );
    struct en_word * segment_2 = new_word ( word_11 );
    struct en_word * segment_3 = new_word ( word_12 );

    link_words
    (
        1,
        segment_1                                   /* sentence zone */
    );

    link_words
    (
        2,
        segment_2,                                  /* complement zone */
        new_word ( word_18 )                        /* object zone */
    );

    link_words
    (
        1,
        segment_3                                   /* object zone */
    );

    /* inserting a subject */

    link_words_ahead ( 2, segment_2, new_word ( word_b ) );
    segment_2 = word_b;

    /* forming a sentence */

    link_lines ( 3, segment_3, segment_1, segment_2 );

    new_sentence ( sentence, segment_3, NULL, 0, jump );
}

void insert_63 ( void )
{
    /* forming complement-object segment 1 */

    struct en_word * segment_1 = new_word ( word_100 );

    link_words
    (
        2,
        segment_1,                          /* break zone */
        new_word ( word_30 )                /* complement zone */
    );

    /* inserting subject 1 */

    link_words_ahead ( 2, segment_1, new_word ( word_b ) );
    segment_1 = word_b;

    /* forming sentence 1 */

    link_lines ( 1, segment_1 );

    new_sentence ( sentence, segment_1, word_30, 0, NULL );

    /* filling word_nulls */

    new_null_word ( word_null, sentence );
    new_null_word ( word_null + 1, sentence );

    /* forming complement-object segment 2 */

    struct en_word * segment_2 = new_word ( word_101 );

    link_words
    (
        2,
        segment_2,                          /* break zone */
        word_null                           /* complement zone */
    );

    /* inserting subject 2 */

    link_words_ahead ( 2, segment_2, word_null + 1 );
    segment_2 = word_null + 1;

    /* forming sentence 2 */

    link_lines ( 1, segment_2 );

    new_sentence ( sentence + 1, segment_2, NULL, 0, debug_jump );
    new_sentence ( sentence + 1, segment_2, NULL, 0, jump );
}
