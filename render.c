/*
 * render.c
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

#include <assert.h>

#include "kernel.h"
#include "io.h"

const char * FMT_NEWLINE            = "\n";
const char * FMT_STR_SPACE          = "%s ";
const char * FMT_STR_NT             = "%sn't ";
const char * FMT_AI_NT              = "ain't ";
const char * FMT_WO_NT              = "won't ";
const char * FMT_SHA_NT             = "shan't ";
const char * FMT_CA_NT              = "can't ";
const char * FMT_NOT_S              = "not %s ";
const char * FMT_NOT                = "not ";

const char * DBG_FMT_STR_NEG        = "\"--%s\"\n";
const char * DBG_FMT_STR            = "\"%s\"\n";
const char * DBG_FMT_FRAME_BEGIN    = "{\n";
const char * DBG_FMT_FRAME_END      = "}\n";
const char * DBG_FMT_INDENT         = "        ";

void print_content ( struct en_word * t )
{
    assert ( t );
    if ( * t -> content )
    {
        if ( t -> negative )
            switch ( t -> breakpoint )
            {
                case 2 : print ( FMT_STR_NT, t -> content ); break;
                case 3 : print ( FMT_AI_NT ); break;
                case 4 : print ( FMT_WO_NT ); break;
                case 5 : print ( FMT_SHA_NT ); break;
                case 6 : print ( FMT_CA_NT ); break;
                default : print ( FMT_NOT_S, t -> content );
            }
        else
            print ( FMT_STR_SPACE, t -> content );
    }
    else
    {
        if ( t -> negative )
            print ( FMT_NOT );
    }
}

void print_node ( struct en_word * t )
{
    assert ( t );
    print ( t -> negative ? DBG_FMT_STR_NEG : DBG_FMT_STR, t -> content );
}

void print_indent ( int depth )
{
    int i;

    for ( i = 0; i < depth; i ++ )
        print ( DBG_FMT_INDENT );
}

void print_newline ( int newline )
{
    if ( newline )
        print ( FMT_NEWLINE );

    print_buffer_flush ( );
}

void debug_render_frame ( int depth, int eof )
{
    print_indent ( depth );
    print ( eof ? DBG_FMT_FRAME_END : DBG_FMT_FRAME_BEGIN );
}

void debug_render ( int depth, struct en_word * t )
{
    print_indent ( depth );
    t ? print_node ( t ) : print_newline ( 0 );
}

void render ( struct en_word * t )
{
    t ? print_content ( t ) : print_newline ( 1 );
}

void debug_jump ( int depth, struct en_content * sen )
{
    struct en_word * p, * t;

    if ( sen )
    {
        p = sen -> segments;
        while ( p )
        {
            t = p;
            debug_render_frame ( depth, 0 );
            do
            {
                debug_render ( depth + 1, t );
                debug_jump ( depth + 1, t -> sen_content );
                t = t -> next;
            } while ( t );
            debug_render_frame ( depth, 1 );
            p = p -> down;
        }
    }

    if ( ! depth )
        debug_render ( depth, NULL );
}

void jump ( int depth, struct en_content * sen )
{
    struct en_word * p, * q, * t;

    if ( sen )
    {
        p = sen -> segments;
        if ( p )
        {
            q = sen -> start;
            if ( q )
            {
                if ( ! sen -> outer_start )
                {
                    t = q;
                    do
                    {
                        render ( t );
                        jump ( depth + 1, t -> sen_content );
                        t = t -> next;
                    } while ( t );
                }
            }

            do
            {
                t = p;
                do
                {
                    if ( t == q )
                        break;
                    render ( t );
                    jump ( depth + 1, t -> sen_content );
                    t = t -> next;
                } while ( t );
                p = p -> down;
            } while ( p );
        }
    }

    if ( ! depth )
        render ( NULL );
}
