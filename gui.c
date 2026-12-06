/*
 * gui.c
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
 * in other words, a negation marks a false value. ( the truth value is the opposite of the false value. )
 *
 * here is how to construct an unconditional negation step by step:
 *
 * 1. take a false value ( from the opposite of a true value ).
 * 2. mark a false value.
 *    a. add a negation marker to a break syllable of the false value to form a negative break syllable, resulting in the false value
 *       with a negative break syllable, in the form of a break syllable version of 'not' followed by the false value. ( recommended )
 *    b. add a negation marker to the false value. ( not recommended )
 *
 * here is how to construct a conditional negation step by step:
 *
 * 1. take a true value.
 * 2. mark a false value.
 *    1. add a negation marker to a break syllable of the true value to form a negative break syllable, resulting in the true value
 *       with a negative break syllable, in the form of a break syllable version of 'not' followed by the true value.
 *    2. insert a subject, then the subject with the negative break syllable is a false value compared to the true value.
 *
 * an unconditional negation example:
 *
 * 1. 'understand' is the false value for 'misunderstand'.
 * 2.
 *    a.
 *       1. add a negation marker to a break syllable of 'understand', resulting in the prototype of 'don't understand'.
 *       2. 'understand' is indicated as a false value by the negative break syllable 'don't'.
 *    b.
 *       1. add a negation marker to the false value, resulting in 'not understand'.
 *       2. 'understand' is indicated by the negation marker as a false value.
 *
 * a conditional negation example:
 *
 * 1. take 'understand' as a true value.
 * 2. add a negation marker to a break syllable of 'understand', resulting in the prototype of 'don't understand'.
 * 3. insert a subject, resulting in 'don't you understand'.
 * 4. 'you' is indicated as a false value by the negative break syllable 'don't', compared to 'understand'.
 *
 * note: if you put 'don't understand', 'don't you understand' and 'you don't understand' into the language formula for English below,
 *       you will find that the structures of these three sentences are exactly the same.
 * note: a predicate can express a complete meaning on its own without the help of other words. in English, there are only
 *       two predicates, 'do' and 'be', which have already degenerated into break syllables, so we no longer use the predicate concept.
 *       instead, we use the complement concept.
 * note: a negative break syllable can be combined with a subject to control whether a subject is a false value ( conditionally ),
 *       or more commonly, combined with a complement to control whether a complement is a false value ( unconditionally ).
 * note: the structure for a negative statement is 'subject + NOT + complement', where 'NOT' is a break syllable version of 'not',
 *       that is, both 'don't' and 'aren't' are equivalent to 'NOT'!
 *
 * in ancient times, there were no subjects, only complement-object phrases. in modern times, when constructing a sentence, we need
 * to insert a subject into these complement-object phrases.
 *
 * the language formula for English is as follows:
 *
 *            @
 *     @      S
 *     C      C      @
 *     -  =>  -  =>  S C | O
 *     O      O
 *
 * the language formula extension for English is as follows:
 *
 *            @
 *     @      S
 *     @      @
 *     @      @        @
 *     C      C      @ @
 *     -  =>  -  =>  S C | O
 *     O      O
 *
 *  S: a subject.
 *  C: a complement, which can be a verb, preposition, adjective, or noun, which is overlaid with break syllables, like 'do/don't'.
 *  O: an object.
 *
 * note: whether a word is a subject, complement, or object is unconditionally determined by its position in the sentence formula.
 * note: the difference between a complement and an object is that a subject and a complement are in the same group, while an object
 *       is in another group.
 *
 * here are example sentences applying the above formula:
 *
 * 1. who are you ?
 *    @who => @you who
 *
 * 2. what do you think you play ?
 *    @think; play | what => @you think; you play | what
 *
 * 3. don't you want me to play with him ?
 *    @want | me; @play; with | him => @you want | me; @play; with | him
 *
 * 4. my love shall in my verse ever live young.
 *    in | my verse; ever @live | young; => @my love [ in | my verse ] ever live | young
 *
 * 5. would you have been playing cards ?
 *    @@@playing | cards => @you @@playing | cards
 *
 * 6. don't be bad.
 *    @@bad => @(you) @bad
 *
 * know that all the thinking in our brains is just mathematical permutations and combinations.
 *
 * https://github.com/topwaye/bisection
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <string.h>

#include "gui.h"
#include "kernel.h"
#include "io.h"
#include "reg.h"
#include "render.h"

#define MAX_GROUPS             8
#define MAX_SENTENCES          96
#define MAX_GRAPH_NODES        128
#define MAX_GRAPH_EDGES        256
#define MAX_SENTENCE_TEXT      512
#define MAX_NESTING            16
#define WINDOW_CLASS_NAME      "BisectionCustomCanvas"
#define PANEL_TOP              140
#define LIST_TOP               214
#define GRAPH_TOP              216
#define NODE_WIDTH             142
#define NODE_HEIGHT            44
#define NODE_COLUMN_STEP       184
#define NODE_ROW_STEP          70

enum edge_kind
{
    EDGE_WORD_LINK,
    EDGE_SEGMENT_LINK,
    EDGE_NESTED_SENTENCE,
    EDGE_SENTENCE_START
};

enum node_kind
{
    NODE_WORD,
    NODE_SENTENCE
};

struct graph_node
{
    enum node_kind kind;
    const struct en_word * source;
    const struct en_content * sentence;
    char content [ EN_CHAR_NUM ];
    int negative;
    int breakpoint;
    int depth;
    int column;
    int row;
    int outer_start;
};

struct graph_edge
{
    int from;
    int to;
    enum edge_kind kind;
};

struct sentence_item
{
    char text [ MAX_SENTENCE_TEXT ];
    struct graph_node nodes [ MAX_GRAPH_NODES ];
    struct graph_edge edges [ MAX_GRAPH_EDGES ];
    int node_count;
    int edge_count;
    int rows [ MAX_GRAPH_NODES ];
    int max_depth;
    int overflow;
};

static struct sentence_item sentence_items [ MAX_GROUPS ] [ MAX_SENTENCES ];
static int sentence_counts [ MAX_GROUPS ];
static int active_group;
static int selected_sentence;
static int list_scroll;
static int graph_scroll_x;
static int graph_scroll_y;
static int capture_group;
static int dropped_sentences [ MAX_GROUPS ];
static struct sentence_item * capturing_item;
static HWND main_window;
static HFONT title_font;
static HFONT body_font;
static HFONT small_font;
static HFONT mono_font;

static int find_node ( const struct sentence_item * item, const struct en_word * source )
{
    int i;

    for ( i = 0; i < item -> node_count; i ++ )
        if ( item -> nodes [ i ].kind == NODE_WORD && item -> nodes [ i ].source == source )
            return i;

    return -1;
}

static int find_sentence ( const struct sentence_item * item, const struct en_content * source )
{
    int i;

    for ( i = 0; i < item -> node_count; i ++ )
        if ( item -> nodes [ i ].kind == NODE_SENTENCE && item -> nodes [ i ].sentence == source )
            return i;

    return -1;
}

static int group_count ( void )
{
    int count = get_func_group_count ( );
    return count < MAX_GROUPS ? count : MAX_GROUPS;
}

static int capture_word ( struct sentence_item * item, const struct en_word * source, int depth,
                          int column, int preferred_row );

static int capture_content ( struct sentence_item * item, const struct en_content * content, int depth,
                             int column )
{
    int index;
    struct graph_node * node;

    if ( ! content || depth >= MAX_NESTING || column >= MAX_GRAPH_NODES )
    {
        if ( content )
            item -> overflow = 1;
        return -1;
    }

    index = find_sentence ( item, content );
    if ( index >= 0 )
        return index;
    if ( item -> node_count >= MAX_GRAPH_NODES )
    {
        item -> overflow = 1;
        return -1;
    }

    index = item -> node_count ++;
    node = & item -> nodes [ index ];
    memset ( node, 0, sizeof ( * node ) );
    node -> kind = NODE_SENTENCE;
    node -> sentence = content;
    node -> outer_start = content -> outer_start;
    node -> depth = depth;
    node -> column = column;
    node -> row = item -> rows [ column ] ++;
    if ( depth > item -> max_depth )
        item -> max_depth = depth;

    if ( content -> segments )
        capture_word ( item, content -> segments, depth, column, -1 );
    if ( content -> start )
        capture_word ( item, content -> start, depth, column, -1 );

    return index;
}

static int capture_word ( struct sentence_item * item, const struct en_word * source, int depth,
                          int column, int preferred_row )
{
    struct graph_node * node;
    int index;

    if ( ! source )
        return -1;

    index = find_node ( item, source );
    if ( index >= 0 )
        return index;

    if ( item -> node_count >= MAX_GRAPH_NODES || depth >= MAX_NESTING || column >= MAX_GRAPH_NODES )
    {
        item -> overflow = 1;
        return -1;
    }

    index = item -> node_count ++;
    node = & item -> nodes [ index ];
    memset ( node, 0, sizeof ( * node ) );
    node -> kind = NODE_WORD;
    node -> source = source;
    memcpy ( node -> content, source -> content, EN_CHAR_NUM );
    node -> content [ EN_CHAR_NUM - 1 ] = '\0';
    node -> negative = source -> negative;
    node -> breakpoint = source -> breakpoint;
    node -> depth = depth;
    node -> column = column;
    if ( preferred_row >= 0 )
    {
        node -> row = preferred_row;
        if ( item -> rows [ column ] <= preferred_row )
            item -> rows [ column ] = preferred_row + 1;
    }
    else
        node -> row = item -> rows [ column ] ++;
    if ( depth > item -> max_depth )
        item -> max_depth = depth;

    capture_word ( item, source -> next, depth, column, -1 );
    capture_word ( item, source -> prior, depth, column, -1 );
    capture_word ( item, source -> down, depth, column + 1, node -> row );
    capture_content ( item, source -> sen_content, depth + 1, column + 1 );

    return index;
}

static void add_edge ( struct sentence_item * item, int from, int to, enum edge_kind kind, int undirected )
{
    int i;

    if ( from < 0 || to < 0 || from == to )
        return;

    if ( undirected && from > to )
    {
        int swap = from;
        from = to;
        to = swap;
    }

    for ( i = 0; i < item -> edge_count; i ++ )
    {
        const struct graph_edge * edge = & item -> edges [ i ];
        if ( edge -> from == from && edge -> to == to && edge -> kind == kind )
            return;
    }

    if ( item -> edge_count >= MAX_GRAPH_EDGES )
    {
        item -> overflow = 1;
        return;
    }

    item -> edges [ item -> edge_count ].from = from;
    item -> edges [ item -> edge_count ].to = to;
    item -> edges [ item -> edge_count ].kind = kind;
    item -> edge_count ++;
}

static void capture_edges ( struct sentence_item * item )
{
    int i;

    for ( i = 0; i < item -> node_count; i ++ )
    {
        const struct graph_node * node = & item -> nodes [ i ];

        if ( node -> kind == NODE_WORD )
        {
            const struct en_word * source = node -> source;

            add_edge ( item, i, find_node ( item, source -> next ), EDGE_WORD_LINK, 1 );
            add_edge ( item, i, find_node ( item, source -> prior ), EDGE_WORD_LINK, 1 );
            add_edge ( item, i, find_node ( item, source -> down ), EDGE_SEGMENT_LINK, 0 );
            if ( source -> sen_content )
                add_edge ( item, i, find_sentence ( item, source -> sen_content ), EDGE_NESTED_SENTENCE, 0 );
        }
        else
        {
            const struct en_content * source = node -> sentence;

            add_edge ( item, i, find_node ( item, source -> segments ), EDGE_SEGMENT_LINK, 0 );
            add_edge ( item, i, find_node ( item, source -> start ), EDGE_SENTENCE_START, 0 );
        }
    }
}

static void append_text ( char * target, size_t capacity, const char * text )
{
    size_t used = strlen ( target );
    size_t remaining = capacity - used;
    size_t copy_length = strlen ( text );

    if ( remaining <= 1 )
    {
        if ( capturing_item )
            capturing_item -> overflow = 1;
        return;
    }
    if ( copy_length >= remaining )
    {
        copy_length = remaining - 1;
        if ( capturing_item )
            capturing_item -> overflow = 1;
    }

    memcpy ( target + used, text, copy_length );
    target [ used + copy_length ] = '\0';
}

static void capture_output ( const char * text )
{
    if ( capturing_item )
        append_text ( capturing_item -> text, sizeof ( capturing_item -> text ), text );
}

static void capture_sentence ( struct en_content * content, jump_t renderer )
{
    struct sentence_item * item;
    size_t length;

    if ( renderer != jump || capture_group < 0 || capture_group >= MAX_GROUPS )
        return;

    if ( sentence_counts [ capture_group ] >= MAX_SENTENCES )
    {
        dropped_sentences [ capture_group ] ++;
        return;
    }

    item = & sentence_items [ capture_group ] [ sentence_counts [ capture_group ] ++ ];
    memset ( item, 0, sizeof ( * item ) );
    capturing_item = item;
    set_print_sink ( capture_output );
    renderer ( 0, content );
    capturing_item = NULL;
    length = strlen ( item -> text );
    while ( length && ( item -> text [ length - 1 ] == ' ' ||
                        item -> text [ length - 1 ] == '\n' ||
                        item -> text [ length - 1 ] == '\r' ) )
        item -> text [ -- length ] = '\0';

    capture_content ( item, content, 0, 0 );
    capture_edges ( item );
}

static void set_color ( HDC dc, COLORREF color )
{
    SetTextColor ( dc, color );
    SetBkMode ( dc, TRANSPARENT );
}

static void fill_rect ( HDC dc, const RECT * rect, COLORREF color )
{
    HBRUSH brush = CreateSolidBrush ( color );
    FillRect ( dc, rect, brush );
    DeleteObject ( brush );
}

static void draw_text ( HDC dc, const char * text, RECT rect, COLORREF color, HFONT font, UINT flags )
{
    HFONT previous = ( HFONT ) SelectObject ( dc, font );
    set_color ( dc, color );
    DrawTextA ( dc, text, -1, & rect, flags );
    SelectObject ( dc, previous );
}

static void draw_line ( HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int width )
{
    HPEN pen = CreatePen ( PS_SOLID, width, color );
    HPEN previous = ( HPEN ) SelectObject ( dc, pen );
    MoveToEx ( dc, x1, y1, NULL );
    LineTo ( dc, x2, y2 );
    SelectObject ( dc, previous );
    DeleteObject ( pen );
}

static COLORREF edge_color ( enum edge_kind kind )
{
    switch ( kind )
    {
        case EDGE_SEGMENT_LINK : return RGB ( 251, 146, 60 );
        case EDGE_NESTED_SENTENCE : return RGB ( 52, 211, 153 );
        case EDGE_SENTENCE_START : return RGB ( 192, 132, 252 );
        default : return RGB ( 96, 165, 250 );
    }
}

static void draw_group_tabs ( HDC dc )
{
    int group;
    int x = 26;
    int y = 82;
    int tab_width = 132;
    int tab_height = 34;

    for ( group = 0; group < group_count ( ); group ++ )
    {
        RECT rect = { x, y, x + tab_width, y + tab_height };
        char label [ 32 ];

        fill_rect ( dc, & rect, group == active_group ? RGB ( 37, 99, 235 ) : RGB ( 30, 41, 59 ) );
        sprintf_s ( label, sizeof ( label ), "GROUP %d", group );
        draw_text ( dc, label, rect, RGB ( 241, 245, 249 ), body_font, DT_CENTER | DT_VCENTER | DT_SINGLELINE );
        x += tab_width + 10;
    }
}

static void format_node_label ( const struct graph_node * node, int number, char * label, size_t capacity )
{
    const char * content = node -> content;
    char word [ EN_CHAR_NUM + 8 ];

    if ( node -> kind == NODE_SENTENCE )
    {
        sprintf_s ( label, capacity, "%02d  SENTENCE%s", number,
                    node -> outer_start ? "  [outer]" : "" );
        return;
    }

    if ( ! * content )
        content = "(empty)";
    if ( node -> negative && ! node -> content [ 0 ] )
        strcpy_s ( word, sizeof ( word ), "not" );
    else if ( node -> negative )
    {
        switch ( node -> breakpoint )
        {
            case 2 : sprintf_s ( word, sizeof ( word ), "%sn't", content ); break;
            case 3 : strcpy_s ( word, sizeof ( word ), "ain't" ); break;
            case 4 : strcpy_s ( word, sizeof ( word ), "won't" ); break;
            case 5 : strcpy_s ( word, sizeof ( word ), "shan't" ); break;
            case 6 : strcpy_s ( word, sizeof ( word ), "can't" ); break;
            default :
                if ( node -> content [ 0 ] )
                    sprintf_s ( word, sizeof ( word ), "not %s", content );
                else
                    strcpy_s ( word, sizeof ( word ), "not" );
                break;
        }
    }
    else
        strcpy_s ( word, sizeof ( word ), content );

    sprintf_s ( label, capacity, "%02d  %s%s", number, word, node -> breakpoint ? "  *" : "" );
}

static void draw_sentence_list ( HDC dc, RECT panel, int left_width )
{
    int i;
    int x = panel.left + 14;
    int card_width = left_width - 28;
    int y = LIST_TOP - list_scroll;
    int saved_dc;
    char count_text [ 64 ];

    sprintf_s ( count_text, sizeof ( count_text ), "%d generated sentence%s",
                sentence_counts [ active_group ],
                sentence_counts [ active_group ] == 1 ? "" : "s" );
    draw_text ( dc, "Generated sentences", ( RECT ) { x, panel.top + 17, panel.right - 12, panel.top + 42 },
                RGB ( 241, 245, 249 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_text ( dc, count_text, ( RECT ) { x, panel.top + 43, panel.right - 12, panel.top + 64 },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );

    saved_dc = SaveDC ( dc );
    IntersectClipRect ( dc, panel.left + 1, LIST_TOP, panel.right - 1, panel.bottom - 12 );
    for ( i = 0; i < sentence_counts [ active_group ]; i ++ )
    {
        RECT card = { x, y, x + card_width, y + 56 };
        RECT number_rect = { x + 12, y + 8, x + 43, y + 48 };
        RECT text_rect = { x + 50, y + 7, x + card_width - 10, y + 50 };
        char number [ 16 ];

        fill_rect ( dc, & card, i == selected_sentence ? RGB ( 30, 58, 95 ) : RGB ( 30, 41, 59 ) );
        sprintf_s ( number, sizeof ( number ), "%02d", i + 1 );
        draw_text ( dc, number, number_rect, RGB ( 96, 165, 250 ), mono_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
        draw_text ( dc, sentence_items [ active_group ] [ i ].text, text_rect,
                    RGB ( 226, 232, 240 ), body_font, DT_LEFT | DT_VCENTER | DT_WORDBREAK | DT_END_ELLIPSIS );
        y += 64;
    }
    RestoreDC ( dc, saved_dc );

    if ( ! sentence_counts [ active_group ] )
        draw_text ( dc, "No generated sentences in this group.",
                    ( RECT ) { x, LIST_TOP + 10, panel.right - 10, LIST_TOP + 48 },
                    RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_WORDBREAK );

    if ( dropped_sentences [ active_group ] )
    {
        char warning [ 96 ];
        sprintf_s ( warning, sizeof ( warning ), "%d additional sentences omitted", dropped_sentences [ active_group ] );
        draw_text ( dc, warning, ( RECT ) { x, panel.bottom - 34, panel.right - 10, panel.bottom - 12 },
                    RGB ( 251, 191, 36 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    }
}

static void draw_graph ( HDC dc, RECT panel )
{
    struct sentence_item * item;
    int canvas_left = panel.left + 14;
    int canvas_right = panel.right - 14;
    int canvas_top = GRAPH_TOP;
    int canvas_bottom = panel.bottom - 14;
    RECT clip = { canvas_left, canvas_top, canvas_right, canvas_bottom };
    int saved_dc;
    int i;

    if ( ! sentence_counts [ active_group ] )
        return;

    item = & sentence_items [ active_group ] [ selected_sentence ];
    saved_dc = SaveDC ( dc );
    IntersectClipRect ( dc, clip.left, clip.top, clip.right, clip.bottom );

    for ( i = 0; i < item -> edge_count; i ++ )
    {
        const struct graph_edge * edge = & item -> edges [ i ];
        const struct graph_node * from = & item -> nodes [ edge -> from ];
        const struct graph_node * to = & item -> nodes [ edge -> to ];
        int x1 = canvas_left + 24 + from -> column * NODE_COLUMN_STEP - graph_scroll_x + NODE_WIDTH / 2;
        int y1 = canvas_top + 22 + from -> row * NODE_ROW_STEP - graph_scroll_y + NODE_HEIGHT / 2;
        int x2 = canvas_left + 24 + to -> column * NODE_COLUMN_STEP - graph_scroll_x + NODE_WIDTH / 2;
        int y2 = canvas_top + 22 + to -> row * NODE_ROW_STEP - graph_scroll_y + NODE_HEIGHT / 2;

        if ( edge -> kind == EDGE_SENTENCE_START && from -> column == to -> column )
        {
            int lane_x = x1 + NODE_WIDTH / 2 + 8;
            int node_right = x1 + NODE_WIDTH / 2;

            draw_line ( dc, node_right, y1, lane_x, y1, edge_color ( edge -> kind ), 2 );
            draw_line ( dc, lane_x, y1, lane_x, y2, edge_color ( edge -> kind ), 2 );
            draw_line ( dc, lane_x, y2, node_right, y2, edge_color ( edge -> kind ), 2 );
        }
        else
            draw_line ( dc, x1, y1, x2, y2, edge_color ( edge -> kind ), 2 );
    }

    for ( i = 0; i < item -> node_count; i ++ )
    {
        const struct graph_node * node = & item -> nodes [ i ];
        int x = canvas_left + 24 + node -> column * NODE_COLUMN_STEP - graph_scroll_x;
        int y = canvas_top + 22 + node -> row * NODE_ROW_STEP - graph_scroll_y;
        RECT rect = { x, y, x + NODE_WIDTH, y + NODE_HEIGHT };
        RECT label_rect = { x + 8, y + 4, x + NODE_WIDTH - 8, y + NODE_HEIGHT - 4 };
        char label [ EN_CHAR_NUM + 32 ];

        fill_rect ( dc, & rect, node -> negative ? RGB ( 69, 37, 48 ) : RGB ( 30, 41, 59 ) );
        if ( node -> negative )
            SetDCBrushColor ( dc, RGB ( 248, 113, 113 ) );
        else
            SetDCBrushColor ( dc, RGB ( 71, 85, 105 ) );
        FrameRect ( dc, & rect, ( HBRUSH ) GetStockObject ( DC_BRUSH ) );

        format_node_label ( node, i + 1, label, sizeof ( label ) );

        draw_text ( dc, label, label_rect,
                    node -> negative ? RGB ( 254, 202, 202 ) : RGB ( 226, 232, 240 ),
                    small_font, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS );
        if ( node -> breakpoint )
        {
            RECT breakpoint_rect = { x + NODE_WIDTH - 24, y - 5, x + NODE_WIDTH - 6, y + 5 };
            fill_rect ( dc, & breakpoint_rect, RGB ( 251, 146, 60 ) );
        }
    }
    RestoreDC ( dc, saved_dc );

    if ( item -> overflow )
        draw_text ( dc, "Sentence text or graph details exceeded the display limit.",
                    ( RECT ) { panel.left + 18, panel.bottom - 36, panel.right - 18, panel.bottom - 16 },
                    RGB ( 251, 191, 36 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
}

static void draw_interface ( HDC dc, const RECT * client )
{
    int width = client -> right - client -> left;
    int height = client -> bottom - client -> top;
    int left_width = width * 36 / 100;
    int left = 20;
    int right = left + left_width + 14;
    RECT background = { 0, 0, width, height };
    RECT left_panel = { left, PANEL_TOP, left + left_width, height - 20 };
    RECT right_panel = { right, PANEL_TOP, width - 20, height - 20 };
    RECT sentence_rect;
    char count_text [ 80 ];
    int legend_x;
    int legend_y = PANEL_TOP + 55;

    fill_rect ( dc, & background, RGB ( 15, 23, 42 ) );
    draw_text ( dc, "BISECTION", ( RECT ) { 26, 16, 420, 52 },
                RGB ( 248, 250, 252 ), title_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_text ( dc, "Explore generated sentences and their linked data structures",
                ( RECT ) { 28, 52, width - 24, 76 }, RGB ( 148, 163, 184 ), small_font,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_group_tabs ( dc );

    fill_rect ( dc, & left_panel, RGB ( 17, 26, 45 ) );
    fill_rect ( dc, & right_panel, RGB ( 17, 26, 45 ) );
    draw_sentence_list ( dc, left_panel, left_width );

    draw_text ( dc, "Sentence structure", ( RECT ) { right + 16, PANEL_TOP + 16, width - 38, PANEL_TOP + 42 },
                RGB ( 241, 245, 249 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    if ( sentence_counts [ active_group ] )
    {
        sentence_rect.left = right + 16;
        sentence_rect.top = PANEL_TOP + 40;
        sentence_rect.right = width - 34;
        sentence_rect.bottom = PANEL_TOP + 65;
        draw_text ( dc, sentence_items [ active_group ] [ selected_sentence ].text, sentence_rect,
                    RGB ( 203, 213, 225 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS );
    }

    legend_x = right + 16;
    draw_line ( dc, legend_x, legend_y + 7, legend_x + 18, legend_y + 7, edge_color ( EDGE_WORD_LINK ), 2 );
    draw_text ( dc, "next / prior", ( RECT ) { legend_x + 23, legend_y - 4, legend_x + 112, legend_y + 18 },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    legend_x += 122;
    draw_line ( dc, legend_x, legend_y + 7, legend_x + 18, legend_y + 7, edge_color ( EDGE_SEGMENT_LINK ), 2 );
    draw_text ( dc, "segment / down", ( RECT ) { legend_x + 23, legend_y - 4, legend_x + 125, legend_y + 18 },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    legend_x += 137;
    draw_line ( dc, legend_x, legend_y + 7, legend_x + 18, legend_y + 7, edge_color ( EDGE_NESTED_SENTENCE ), 2 );
    draw_text ( dc, "nested sentence", ( RECT ) { legend_x + 23, legend_y - 4, legend_x + 145, legend_y + 18 },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    legend_x += 158;
    draw_line ( dc, legend_x, legend_y + 7, legend_x + 18, legend_y + 7, edge_color ( EDGE_SENTENCE_START ), 2 );
    draw_text ( dc, "sentence start", ( RECT ) { legend_x + 23, legend_y - 4, legend_x + 130, legend_y + 18 },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );

    if ( sentence_counts [ active_group ] )
    {
        struct sentence_item * item = & sentence_items [ active_group ] [ selected_sentence ];
        sprintf_s ( count_text, sizeof ( count_text ), "%d nodes  /  %d links", item -> node_count, item -> edge_count );
        draw_text ( dc, count_text, ( RECT ) { right_panel.right - 180, PANEL_TOP + 17, right_panel.right - 16, PANEL_TOP + 42 },
                    RGB ( 100, 116, 139 ), small_font, DT_RIGHT | DT_VCENTER | DT_SINGLELINE );
        draw_graph ( dc, right_panel );
    }
    else
    {
        draw_text ( dc, "No structure to display.",
                    ( RECT ) { right + 18, GRAPH_TOP + 18, width - 38, GRAPH_TOP + 60 },
                    RGB ( 148, 163, 184 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    }

}

static void create_fonts ( void )
{
    title_font = CreateFontA ( 27, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    body_font = CreateFontA ( 16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    small_font = CreateFontA ( 13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    mono_font = CreateFontA ( 14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              FIXED_PITCH | FF_MODERN, "Consolas" );
}

static void destroy_fonts ( void )
{
    if ( title_font ) DeleteObject ( title_font );
    if ( body_font ) DeleteObject ( body_font );
    if ( small_font ) DeleteObject ( small_font );
    if ( mono_font ) DeleteObject ( mono_font );
    title_font = body_font = small_font = mono_font = NULL;
}

static void collect_group ( int group )
{
    capture_group = group;
    sentence_counts [ group ] = 0;
    dropped_sentences [ group ] = 0;
    set_print_sink ( capture_output );
    capturing_item = NULL;
    set_sentence_observer ( capture_sentence );
    if ( run ( group ) != 0 )
        sentence_counts [ group ] = 0;
    set_sentence_observer ( NULL );
    set_print_sink ( NULL );
}

static LRESULT CALLBACK window_proc ( HWND window, UINT message, WPARAM wparam, LPARAM lparam )
{
    switch ( message )
    {
        case WM_CREATE:
            main_window = window;
            create_fonts ( );
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
        {
            PAINTSTRUCT paint;
            RECT client;
            HDC dc = BeginPaint ( window, & paint );
            GetClientRect ( window, & client );
            draw_interface ( dc, & client );
            EndPaint ( window, & paint );
            return 0;
        }

        case WM_SIZE:
            InvalidateRect ( window, NULL, FALSE );
            return 0;

        case WM_LBUTTONDOWN:
        {
            int x = GET_X_LPARAM ( lparam );
            int y = GET_Y_LPARAM ( lparam );
            int tab = 26;
            int group;
            RECT client;
            int left_width;
            int left_right;

            for ( group = 0; group < group_count ( ); group ++ )
            {
                if ( x >= tab && x < tab + 132 && y >= 82 && y < 116 )
                {
                    active_group = group;
                    selected_sentence = 0;
                    list_scroll = graph_scroll_x = graph_scroll_y = 0;
                    InvalidateRect ( window, NULL, FALSE );
                    return 0;
                }
                tab += 142;
            }

            GetClientRect ( window, & client );
            left_width = ( client.right - client.left ) * 36 / 100;
            left_right = 20 + left_width;
            if ( x >= 20 && x < left_right && y >= LIST_TOP && y < client.bottom - 20 )
            {
                int index = ( y - LIST_TOP + list_scroll ) / 64;
                if ( index >= 0 && index < sentence_counts [ active_group ] )
                {
                    selected_sentence = index;
                    graph_scroll_x = graph_scroll_y = 0;
                    InvalidateRect ( window, NULL, FALSE );
                }
            }
            return 0;
        }

        case WM_MOUSEWHEEL:
        {
            POINT point;
            RECT client;
            int delta = GET_WHEEL_DELTA_WPARAM ( wparam );

            point.x = GET_X_LPARAM ( lparam );
            point.y = GET_Y_LPARAM ( lparam );
            ScreenToClient ( window, & point );
            GetClientRect ( window, & client );
            if ( point.x < 20 + ( client.right - client.left ) * 36 / 100 )
            {
                list_scroll -= delta / WHEEL_DELTA * 64;
                if ( list_scroll < 0 ) list_scroll = 0;
                if ( list_scroll > sentence_counts [ active_group ] * 64 ) list_scroll = sentence_counts [ active_group ] * 64;
            }
            else if ( GetKeyState ( VK_SHIFT ) & 0x8000 )
            {
                graph_scroll_x -= delta / WHEEL_DELTA * 72;
                if ( graph_scroll_x < 0 ) graph_scroll_x = 0;
            }
            else
            {
                graph_scroll_y -= delta / WHEEL_DELTA * 72;
                if ( graph_scroll_y < 0 ) graph_scroll_y = 0;
            }
            InvalidateRect ( window, NULL, FALSE );
            return 0;
        }

        case WM_KEYDOWN:
            if ( wparam == VK_LEFT || wparam == VK_RIGHT )
            {
                int group = active_group + ( wparam == VK_RIGHT ? 1 : -1 );
                if ( group >= 0 && group < group_count ( ) )
                {
                    active_group = group;
                    selected_sentence = 0;
                    list_scroll = graph_scroll_x = graph_scroll_y = 0;
                    InvalidateRect ( window, NULL, FALSE );
                }
            }
            else if ( wparam == VK_UP || wparam == VK_DOWN )
            {
                int direction = wparam == VK_DOWN ? 1 : -1;
                selected_sentence += direction;
                if ( selected_sentence < 0 ) selected_sentence = 0;
                if ( selected_sentence >= sentence_counts [ active_group ] )
                    selected_sentence = sentence_counts [ active_group ] ? sentence_counts [ active_group ] - 1 : 0;
                InvalidateRect ( window, NULL, FALSE );
            }
            return 0;

        case WM_GETMINMAXINFO:
            ( ( MINMAXINFO * ) lparam ) -> ptMinTrackSize.x = 980;
            ( ( MINMAXINFO * ) lparam ) -> ptMinTrackSize.y = 620;
            return 0;

        case WM_DESTROY:
            destroy_fonts ( );
            PostQuitMessage ( 0 );
            return 0;
    }

    return DefWindowProcA ( window, message, wparam, lparam );
}

int launch_gui ( void )
{
    WNDCLASSA window_class;
    MSG message;
    int group;

    memset ( & window_class, 0, sizeof ( window_class ) );
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = GetModuleHandleA ( NULL );
    window_class.hCursor = LoadCursorA ( NULL, MAKEINTRESOURCEA ( 32512 ) );
    window_class.hbrBackground = ( HBRUSH ) GetStockObject ( BLACK_BRUSH );
    window_class.lpszClassName = WINDOW_CLASS_NAME;

    if ( ! RegisterClassA ( & window_class ) )
    {
        MessageBoxA ( NULL, "Unable to register the Bisection window.", "Bisection", MB_OK | MB_ICONERROR );
        return 1;
    }

    for ( group = 0; group < group_count ( ); group ++ )
        collect_group ( group );

    main_window = CreateWindowExA ( 0, WINDOW_CLASS_NAME, "Bisection - sentence structure explorer",
                                    WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1240, 820,
                                    NULL, NULL, window_class.hInstance, NULL );
    if ( ! main_window )
    {
        MessageBoxA ( NULL, "Unable to create the Bisection window.", "Bisection", MB_OK | MB_ICONERROR );
        return 1;
    }

    ShowWindow ( main_window, SW_SHOW );
    UpdateWindow ( main_window );

    while ( GetMessageA ( & message, NULL, 0, 0 ) > 0 )
    {
        TranslateMessage ( & message );
        DispatchMessageA ( & message );
    }

    return ( int ) message.wParam;
}
