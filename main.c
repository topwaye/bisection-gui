/*
 * main.c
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
 *    @think ( play what ) => @you + think ( you + play what ) => think ( play what + you ) + @you;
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
#include <stdlib.h>
#include <errno.h>

#include <windows.h>

#include "reg.h"
#include "gui.h"

static void print_banner ( int group )
{
    printf ( "bisection %d\n", group );

    /* echo the copyright information of this program */

    printf ( "***********************************************************************************************************************\n" );
    printf ( "the English formula about how our brains construct sentences, called Bisection, is shown below:\n" );
    printf ( "\n" );
    printf ( "  +-------+\n" );
    printf ( "  | +---+ |\n" );
    printf ( "  |C| O | |      @\n" );
    printf ( "  | +---+ |  +-------+\n" );
    printf ( "  +-------+  |       |\n" );
    printf ( "             |   S   |\n" );
    printf ( "  +-------+  |       |\n" );
    printf ( "  | +-+-+ |  +-------+\n" );
    printf ( "  |C|O|^| |\n" );
    printf ( "  | +-+-+ |\n" );
    printf ( "  +-------+\n" );
    printf ( "\n" );
    printf ( " S: a subject.\n" );
    printf ( " C: a complement, which can be a verb, preposition, adjective, or noun, overlaid with break syllables, like 'do/don't'.\n" );
    printf ( " O: an object.\n" );
    printf ( "                                               @\n" );
    printf ( " usage: always consider COs first, then add an S.\n" );
    printf ( "\n" );
    printf ( "copyright (C) 2026.12.7 TOP WAYE topwaye@hotmail.com\n" );
    printf ( "***********************************************************************************************************************\n" );
}

static int parse_group_argument ( const char * argument, int * group )
{
    const char * start = argument;
    char * end;
    long parsed;
    int quoted;

    while ( * start == ' ' || * start == '\t' )
        start ++;
    quoted = * start == '"';
    if ( quoted )
        start ++;

    errno = 0;
    parsed = strtol ( start, & end, 10 );
    if ( end == start || errno == ERANGE )
        return 0;

    if ( quoted )
    {
        if ( * end != '"' )
            return 0;
        end ++;
    }

    while ( * end == ' ' || * end == '\t' )
        end ++;
    if ( * end || parsed < 0 || parsed >= get_func_group_count ( ) )
        return 0;

    * group = ( int ) parsed;
    return 1;
}

int WINAPI WinMain ( HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command )
{
    int group;
    FILE * stream;

    ( void ) instance;
    ( void ) previous;
    ( void ) show_command;

    if ( command_line && * command_line )
    {
        const char * argument = command_line;
        while ( * argument == ' ' || * argument == '\t' )
            argument ++;
        if ( * argument )
        {
            if ( ! parse_group_argument ( argument, & group ) )
            {
                MessageBoxA ( NULL, "Specify one group number from 0 to 4.", "Bisection", MB_OK | MB_ICONERROR );
                return 1;
            }

            if ( ! AttachConsole ( ATTACH_PARENT_PROCESS ) )
            {
                DWORD error = GetLastError ( );
                if ( error == ERROR_INVALID_HANDLE )
                {
                    if ( ! AllocConsole ( ) )
                    {
                        MessageBoxA ( NULL, "Unable to create a console.", "Bisection", MB_OK | MB_ICONERROR );
                        return 1;
                    }
                }
                else if ( error != ERROR_ACCESS_DENIED )
                {
                    MessageBoxA ( NULL, "Unable to attach to the parent console.", "Bisection", MB_OK | MB_ICONERROR );
                    return 1;
                }
            }
            if ( freopen_s ( & stream, "CONOUT$", "w", stdout ) != 0 )
            {
                MessageBoxA ( NULL, "Unable to open console output.", "Bisection", MB_OK | MB_ICONERROR );
                return 1;
            }

            print_banner ( group );
            return run ( group ) == 0 ? 0 : 1;
        }
    }

    return launch_gui ( );
}
