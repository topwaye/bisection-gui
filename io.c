/*
 * io.c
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
#include <stdarg.h>

#include "io.h"

#define PRINT_BUFFER_SIZE       32          /* must be greater than 1 */

char print_buffer [ PRINT_BUFFER_SIZE ] = { 0 };

int print_position = 0;
static print_sink_t print_sink = NULL;

void set_print_sink ( print_sink_t sink )
{
    print_sink = sink;
}

void print_buffer_flush ( void )
{
    print_buffer [ print_position ] = '\0';
    print_position = 0;

    if ( print_sink )
        print_sink ( print_buffer );
    else
        printf ( "%s", print_buffer );
}

void print_buffer_putchar ( char c )
{
    if ( print_position + 1 == PRINT_BUFFER_SIZE )
        print_buffer_flush ( );

    print_buffer [ print_position ++ ] = c;
}

/* simple replacement for C's print supporting only %s and %% */

int print ( const char * fmt, ... )
{
    va_list ap;
    int n;
    const char * p;

    if ( ! fmt )
        return 0;

    va_start ( ap, fmt );

    n = 0;
    p = fmt;
    while ( * p )
    {
        if ( * p == '%' )
        {
            p ++;
            if ( * p == '%' )
            {
                print_buffer_putchar ( '%' );
                n ++;
                p ++;
            }
            else if ( * p == 's' )
            {
                const char * s = va_arg ( ap, const char * );
                if ( ! s )
                    s = "(null)";
                while ( * s )
                {
                    print_buffer_putchar ( * s );
                    n ++;
                    s ++;
                }
                p ++;
            }
            else
            {
                /* unsupported specifier: print percent and the specifier literally */

                print_buffer_putchar ( '%' );
                n ++;
                if ( * p )
                {
                    print_buffer_putchar ( * p );
                    n ++;
                    p ++;
                }
            }
        }
        else
        {
            print_buffer_putchar ( * p );
            n ++;
            p ++;
        }
    }

    va_end ( ap );

    return n;
}
