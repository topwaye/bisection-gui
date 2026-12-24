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

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdarg.h>
#include <string.h>

#include <windows.h>

#include "io.h"
#include "reg.h"
#include "gui.h"

static HANDLE console_output;
static int owns_console_output;
static int owns_console_window;
static DWORD console_output_error;

static int write_console_bytes ( const char * text, DWORD length )
{
    while ( length )
    {
        DWORD written;

        if ( ! WriteFile ( console_output, text, length, & written, NULL ) || ! written )
        {
            console_output_error = GetLastError ( );
            if ( ! console_output_error )
                console_output_error = ERROR_WRITE_FAULT;
            return 0;
        }

        text += written;
        length -= written;
    }

    return 1;
}

static void console_output_sink ( const char * text )
{
    char buffer [ 256 ];
    DWORD length = 0;

    if ( console_output_error )
        return;

    while ( * text )
    {
        if ( * text == '\n' )
            buffer [ length ++ ] = '\r';
        buffer [ length ++ ] = * text ++;

        if ( length >= ( DWORD ) sizeof ( buffer ) - 2 )
        {
            if ( ! write_console_bytes ( buffer, length ) )
                return;
            length = 0;
        }
    }

    if ( length )
        write_console_bytes ( buffer, length );
}

static void console_printf ( const char * format, ... )
{
    char buffer [ 512 ];
    va_list arguments;
    int length;

    va_start ( arguments, format );
    length = vsprintf_s ( buffer, sizeof ( buffer ), format, arguments );
    va_end ( arguments );

    if ( length < 0 )
    {
        console_output_error = ERROR_INSUFFICIENT_BUFFER;
        return;
    }

    console_output_sink ( buffer );
}

static void print_banner ( int group )
{
    console_printf ( "bisection %d\n", group );

    /* echo the copyright information of this program */

    console_printf ( "***********************************************************************************************************************\n" );
    console_printf ( "the English formula about how our brains construct sentences, called Bisection, is shown below:\n" );
    console_printf ( "\n" );
    console_printf ( "   +S |\n" );
    console_printf ( "    C | O\n" );
    console_printf ( "\n" );
    console_printf ( " +: a break syllable, like 'do' or 'be', INVISIBLE in our brains.\n" );
    console_printf ( " S: a subject.\n" );
    console_printf ( " C: a complement, which can be a verb, preposition, adjective, or noun, overlaid with break syllables.\n" );
    console_printf ( " O: an object.\n" );
    console_printf ( "\n" );
    console_printf ( "copyright (C) 2026.12.25 TOP WAYE topwaye@hotmail.com\n" );
    console_printf ( "***********************************************************************************************************************\n" );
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

static int open_console_output ( void )
{
    HANDLE output = GetStdHandle ( STD_OUTPUT_HANDLE );
    DWORD output_type = output != NULL && output != INVALID_HANDLE_VALUE
                        ? GetFileType ( output ) : FILE_TYPE_UNKNOWN;

    if ( output_type != FILE_TYPE_UNKNOWN )
    {
        console_output = output;
        return 1;
    }

    output = CreateFileW ( L"CONOUT$", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( output == INVALID_HANDLE_VALUE )
        return 0;

    console_output = output;
    owns_console_output = 1;
    return 1;
}

static void close_console_output ( void )
{
    if ( owns_console_output )
    {
        CloseHandle ( console_output );
        console_output = INVALID_HANDLE_VALUE;
        owns_console_output = 0;
    }
    if ( owns_console_window )
    {
        FreeConsole ( );
        owns_console_window = 0;
    }
}

static void show_group_argument_error ( void )
{
    int count = get_func_group_count ( );
    char message [ 160 ];

    if ( count > 0 )
        sprintf_s ( message, sizeof ( message ),
                    "Specify one group number from 0 to %d.", count - 1 );
    else
        sprintf_s ( message, sizeof ( message ), "No sentence groups are available." );

    MessageBoxA ( NULL, message, "Bisection", MB_OK | MB_ICONERROR );
}

int WINAPI WinMain ( _In_ HINSTANCE instance, _In_opt_ HINSTANCE previous,
                    _In_ LPSTR command_line, _In_ int show_command )
{
    int group;
    int result;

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
                show_group_argument_error ( );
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
                    owns_console_window = 1;
                }
                else if ( error != ERROR_ACCESS_DENIED )
                {
                    MessageBoxA ( NULL, "Unable to attach to the parent console.", "Bisection", MB_OK | MB_ICONERROR );
                    return 1;
                }
            }
            if ( ! open_console_output ( ) )
            {
                char message [ 160 ];
                DWORD error = GetLastError ( );

                sprintf_s ( message, sizeof ( message ),
                            "Unable to open console output (Windows error %lu).",
                            ( unsigned long ) error );
                MessageBoxA ( NULL, message, "Bisection", MB_OK | MB_ICONERROR );
                close_console_output ( );
                return 1;
            }

            console_output_error = 0;
            set_print_sink ( console_output_sink );
            print_banner ( group );
            result = run ( group );
            print_buffer_flush ( );
            set_print_sink ( NULL );
            if ( console_output_error )
            {
                char message [ 160 ];
                sprintf_s ( message, sizeof ( message ),
                            "Unable to write console output (Windows error %lu).",
                            ( unsigned long ) console_output_error );
                MessageBoxA ( NULL, message, "Bisection", MB_OK | MB_ICONERROR );
                close_console_output ( );
                return 1;
            }
            close_console_output ( );
            return result == 0 ? 0 : 1;
        }
    }

    return launch_gui ( );
}
