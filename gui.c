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
#define CARD_STRIDE            64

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

struct gui_layout
{
    RECT left_panel;
    RECT right_panel;
    RECT list_viewport;
    RECT graph_viewport;
};

enum graph_scrollbar_axis
{
    GRAPH_SCROLLBAR_NONE,
    GRAPH_SCROLLBAR_HORIZONTAL,
    GRAPH_SCROLLBAR_VERTICAL
};

enum scrollbar_click_result
{
    SCROLLBAR_CLICK_NONE,
    SCROLLBAR_CLICK_PAGE,
    SCROLLBAR_CLICK_THUMB
};

struct graph_scrollbars
{
    RECT viewport;
    RECT horizontal_track;
    RECT horizontal_thumb;
    RECT vertical_track;
    RECT vertical_thumb;
    int horizontal;
    int vertical;
    int maximum_x;
    int maximum_y;
};

struct list_scrollbar
{
    RECT track;
    RECT thumb;
    int maximum;
};

static struct sentence_item sentence_items [ MAX_GROUPS ] [ MAX_SENTENCES ];
static int sentence_counts [ MAX_GROUPS ];
static int collected_groups [ MAX_GROUPS ];
static int active_group;
static int selected_sentence;
static int list_scroll;
static int list_scrollbar_drag;
static int list_scrollbar_drag_origin;
static int list_scrollbar_drag_position;
static int graph_scroll_x;
static int graph_scroll_y;
static enum graph_scrollbar_axis graph_scrollbar_drag;
static int graph_scrollbar_drag_origin;
static int graph_scrollbar_drag_position;
static int capture_group;
static int hovered_group = -1;
static int hovered_sentence = -1;
static int tracking_mouse;
static int dropped_sentences [ MAX_GROUPS ];
static struct sentence_item * capturing_item;
static HWND main_window;
static HFONT title_font;
static HFONT body_font;
static HFONT small_font;
static HFONT mono_font;
static HPEN edge_pens [ 4 ];
static UINT ui_dpi = 96;
static HDC back_buffer_dc;
static HBITMAP back_buffer_bitmap;
static HBITMAP back_buffer_original_bitmap;
static int back_buffer_width;
static int back_buffer_height;

static int scale_ui ( int value )
{
    return MulDiv ( value, ui_dpi, 96 );
}

static int clamp ( int value, int minimum, int maximum );
static void destroy_back_buffer ( void );

static int get_list_scroll_limit ( int viewport_height )
{
    int content_height = sentence_counts [ active_group ] * scale_ui ( CARD_STRIDE );

    return content_height > viewport_height ? content_height - viewport_height : 0;
}

static void get_layout ( const RECT * client, struct gui_layout * layout )
{
    int width = client -> right - client -> left;
    int height = client -> bottom - client -> top;
    int left = scale_ui ( 20 );
    int gap = scale_ui ( 14 );
    int right_margin = scale_ui ( 20 );
    int minimum_left_width = scale_ui ( 240 );
    int minimum_right_width = scale_ui ( 420 );
    int preferred_left_width = width * 36 / 100;
    int maximum_left_width = width - left - gap - right_margin - minimum_right_width;
    int left_width;

    if ( maximum_left_width < minimum_left_width )
        maximum_left_width = minimum_left_width;
    left_width = clamp ( preferred_left_width, minimum_left_width, maximum_left_width );
    layout -> left_panel.left = left;
    layout -> left_panel.top = scale_ui ( PANEL_TOP );
    layout -> left_panel.right = left + left_width;
    layout -> left_panel.bottom = height - scale_ui ( 20 );
    layout -> right_panel.left = layout -> left_panel.right + gap;
    layout -> right_panel.top = layout -> left_panel.top;
    layout -> right_panel.right = width - right_margin;
    layout -> right_panel.bottom = layout -> left_panel.bottom;
    layout -> list_viewport.left = layout -> left_panel.left + 1;
    layout -> list_viewport.top = scale_ui ( LIST_TOP );
    layout -> list_viewport.right = layout -> left_panel.right - 1;
    layout -> list_viewport.bottom = layout -> left_panel.bottom - scale_ui ( 12 );
    layout -> graph_viewport.left = layout -> right_panel.left + scale_ui ( 14 );
    layout -> graph_viewport.top = scale_ui ( GRAPH_TOP );
    layout -> graph_viewport.right = layout -> right_panel.right - scale_ui ( 14 );
    layout -> graph_viewport.bottom = layout -> right_panel.bottom - scale_ui ( 14 );
}

static void get_window_layout ( HWND window, RECT * client, struct gui_layout * layout )
{
    GetClientRect ( window, client );
    get_layout ( client, layout );
}

static int clamp ( int value, int minimum, int maximum )
{
    if ( maximum < minimum )
        maximum = minimum;
    if ( value < minimum )
        return minimum;
    if ( value > maximum )
        return maximum;
    return value;
}

static void get_graph_scroll_limits ( const struct sentence_item * item, const RECT * viewport,
                                      int * maximum_x, int * maximum_y )
{
    int content_right = scale_ui ( 24 );
    int content_bottom = scale_ui ( 22 );
    int i;

    for ( i = 0; i < item -> node_count; i ++ )
    {
        const struct graph_node * node = & item -> nodes [ i ];
        int right = scale_ui ( 24 ) + node -> column * scale_ui ( NODE_COLUMN_STEP ) + scale_ui ( NODE_WIDTH );
        int bottom = scale_ui ( 22 ) + node -> row * scale_ui ( NODE_ROW_STEP ) + scale_ui ( NODE_HEIGHT );

        if ( right > content_right ) content_right = right;
        if ( bottom > content_bottom ) content_bottom = bottom;
    }

    * maximum_x = content_right - ( viewport -> right - viewport -> left );
    * maximum_y = content_bottom - ( viewport -> bottom - viewport -> top );
    if ( * maximum_x < 0 ) * maximum_x = 0;
    if ( * maximum_y < 0 ) * maximum_y = 0;
}

static void set_scrollbar_thumb ( const RECT * track, int vertical, int viewport_extent,
                                 int maximum_scroll, int position, RECT * thumb )
{
    int track_extent = vertical ? track -> bottom - track -> top : track -> right - track -> left;
    int thumb_extent;
    int thumb_minimum = scale_ui ( 24 );
    int thumb_offset;

    if ( track_extent <= 0 || viewport_extent <= 0 || maximum_scroll <= 0 )
    {
        * thumb = * track;
        return;
    }

    thumb_extent = track_extent * viewport_extent / ( viewport_extent + maximum_scroll );
    thumb_extent = clamp ( thumb_extent, thumb_minimum, track_extent );
    thumb_offset = ( track_extent - thumb_extent ) * position / maximum_scroll;

    if ( vertical )
    {
        thumb -> left = track -> left;
        thumb -> right = track -> right;
        thumb -> top = track -> top + thumb_offset;
        thumb -> bottom = thumb -> top + thumb_extent;
    }
    else
    {
        thumb -> top = track -> top;
        thumb -> bottom = track -> bottom;
        thumb -> left = track -> left + thumb_offset;
        thumb -> right = thumb -> left + thumb_extent;
    }
}

static void get_graph_scrollbars ( const struct sentence_item * item, const RECT * bounds,
                                   struct graph_scrollbars * scrollbars )
{
    int bar_size = scale_ui ( 8 );

    memset ( scrollbars, 0, sizeof ( * scrollbars ) );

    for ( ; ; )
    {
        RECT viewport = * bounds;
        int horizontal;
        int vertical;

        if ( scrollbars -> vertical )
            viewport.right -= bar_size;
        if ( scrollbars -> horizontal )
            viewport.bottom -= bar_size;
        if ( item )
            get_graph_scroll_limits ( item, & viewport, & scrollbars -> maximum_x,
                                      & scrollbars -> maximum_y );
        else
            scrollbars -> maximum_x = scrollbars -> maximum_y = 0;
        horizontal = scrollbars -> maximum_x > 0;
        vertical = scrollbars -> maximum_y > 0;
        if ( horizontal == scrollbars -> horizontal && vertical == scrollbars -> vertical )
            break;
        scrollbars -> horizontal = horizontal;
        scrollbars -> vertical = vertical;
    }

    scrollbars -> viewport = * bounds;
    if ( scrollbars -> vertical )
        scrollbars -> viewport.right -= bar_size;
    if ( scrollbars -> horizontal )
        scrollbars -> viewport.bottom -= bar_size;

    if ( scrollbars -> horizontal )
    {
        int viewport_extent = scrollbars -> viewport.right - scrollbars -> viewport.left;
        scrollbars -> horizontal_track.left = scrollbars -> viewport.left;
        scrollbars -> horizontal_track.top = scrollbars -> viewport.bottom;
        scrollbars -> horizontal_track.right = scrollbars -> viewport.right;
        scrollbars -> horizontal_track.bottom = bounds -> bottom;
        set_scrollbar_thumb ( & scrollbars -> horizontal_track, 0, viewport_extent,
                              scrollbars -> maximum_x, graph_scroll_x,
                              & scrollbars -> horizontal_thumb );
    }
    if ( scrollbars -> vertical )
    {
        int viewport_extent = scrollbars -> viewport.bottom - scrollbars -> viewport.top;
        scrollbars -> vertical_track.left = scrollbars -> viewport.right;
        scrollbars -> vertical_track.top = scrollbars -> viewport.top;
        scrollbars -> vertical_track.right = bounds -> right;
        scrollbars -> vertical_track.bottom = scrollbars -> viewport.bottom;
        set_scrollbar_thumb ( & scrollbars -> vertical_track, 1, viewport_extent,
                              scrollbars -> maximum_y, graph_scroll_y,
                              & scrollbars -> vertical_thumb );
    }
}

static void clamp_scroll_positions ( HWND window )
{
    RECT client;
    struct gui_layout layout;
    struct graph_scrollbars graph_scrollbars;
    int viewport_height;
    int list_scroll_limit;
    const struct sentence_item * item = NULL;

    get_window_layout ( window, & client, & layout );
    viewport_height = layout.list_viewport.bottom - layout.list_viewport.top;
    list_scroll_limit = get_list_scroll_limit ( viewport_height );
    list_scroll = clamp ( list_scroll, 0, list_scroll_limit );

    if ( sentence_counts [ active_group ] )
        item = & sentence_items [ active_group ] [ selected_sentence ];
    get_graph_scrollbars ( item, & layout.graph_viewport, & graph_scrollbars );
    graph_scroll_x = clamp ( graph_scroll_x, 0, graph_scrollbars.maximum_x );
    graph_scroll_y = clamp ( graph_scroll_y, 0, graph_scrollbars.maximum_y );
}

static void clamp_selected_sentence ( void )
{
    int count = sentence_counts [ active_group ];

    if ( count == 0 )
        selected_sentence = 0;
    else
        selected_sentence = clamp ( selected_sentence, 0, count - 1 );
}

static void reset_selection_view ( void )
{
    clamp_selected_sentence ( );
    list_scroll = graph_scroll_x = graph_scroll_y = 0;
    hovered_sentence = -1;
}

static void ensure_selected_sentence_visible ( HWND window )
{
    RECT client;
    struct gui_layout layout;
    int viewport_height;
    int item_top;

    clamp_selected_sentence ( );
    if ( ! sentence_counts [ active_group ] )
        return;

    get_window_layout ( window, & client, & layout );
    viewport_height = layout.list_viewport.bottom - layout.list_viewport.top;
    item_top = scale_ui ( LIST_TOP ) - list_scroll +
               selected_sentence * scale_ui ( CARD_STRIDE );

    if ( item_top < layout.list_viewport.top )
        list_scroll = selected_sentence * scale_ui ( CARD_STRIDE );
    else if ( item_top + scale_ui ( 56 ) > layout.list_viewport.bottom )
        list_scroll = ( selected_sentence + 1 ) * scale_ui ( CARD_STRIDE ) -
                      viewport_height;

    list_scroll = clamp ( list_scroll, 0, get_list_scroll_limit ( viewport_height ) );
}

static int scroll_position_from_drag ( int initial_position, int coordinate_delta,
                                       int track_extent, int thumb_extent, int maximum )
{
    int travel = track_extent - thumb_extent;

    if ( travel <= 0 )
        return initial_position;

    return clamp ( initial_position + MulDiv ( coordinate_delta, maximum, travel ), 0, maximum );
}

static enum scrollbar_click_result handle_scrollbar_click (
    const RECT * track, const RECT * thumb, const RECT * viewport, int horizontal,
    int maximum, int * scroll_position, int * drag_origin, int * drag_position, POINT point )
{
    int coordinate = horizontal ? point.x : point.y;

    if ( ! PtInRect ( track, point ) )
        return SCROLLBAR_CLICK_NONE;

    if ( PtInRect ( thumb, point ) )
    {
        * drag_origin = coordinate;
        * drag_position = * scroll_position;
        return SCROLLBAR_CLICK_THUMB;
    }

    {
        int viewport_extent = horizontal
            ? viewport -> right - viewport -> left
            : viewport -> bottom - viewport -> top;
        int thumb_start = horizontal ? thumb -> left : thumb -> top;

        * scroll_position += coordinate < thumb_start ? -viewport_extent : viewport_extent;
        * scroll_position = clamp ( * scroll_position, 0, maximum );
    }

    return SCROLLBAR_CLICK_PAGE;
}

static void update_scrollbar_drag ( const RECT * track, const RECT * thumb, int horizontal,
                                   int maximum, int initial_position, int initial_coordinate,
                                   int coordinate, int * scroll_position )
{
    int track_extent = horizontal ? track -> right - track -> left : track -> bottom - track -> top;
    int thumb_extent = horizontal ? thumb -> right - thumb -> left : thumb -> bottom - thumb -> top;

    * scroll_position = scroll_position_from_drag ( initial_position,
                                                    coordinate - initial_coordinate,
                                                    track_extent, thumb_extent, maximum );
}

static int scroll_graph_by ( HWND window, int horizontal, int amount )
{
    RECT client;
    struct gui_layout layout;
    struct graph_scrollbars scrollbars;
    int previous_position;
    const struct sentence_item * item = sentence_counts [ active_group ]
        ? & sentence_items [ active_group ] [ selected_sentence ] : NULL;

    get_window_layout ( window, & client, & layout );
    get_graph_scrollbars ( item, & layout.graph_viewport, & scrollbars );
    if ( horizontal )
    {
        previous_position = graph_scroll_x;
        graph_scroll_x = clamp ( graph_scroll_x + amount, 0, scrollbars.maximum_x );
        return graph_scroll_x != previous_position;
    }
    else
    {
        previous_position = graph_scroll_y;
        graph_scroll_y = clamp ( graph_scroll_y + amount, 0, scrollbars.maximum_y );
        return graph_scroll_y != previous_position;
    }
}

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

static void get_list_scrollbar ( const RECT * panel, const RECT * viewport,
                                 struct list_scrollbar * scrollbar )
{
    int viewport_height = viewport -> bottom - viewport -> top;

    scrollbar -> track.left = panel -> right - scale_ui ( 12 );
    scrollbar -> track.top = viewport -> top;
    scrollbar -> track.right = panel -> right;
    scrollbar -> track.bottom = viewport -> bottom;
    scrollbar -> maximum = get_list_scroll_limit ( viewport_height );
    set_scrollbar_thumb ( & scrollbar -> track, 1, viewport_height, scrollbar -> maximum,
                          list_scroll, & scrollbar -> thumb );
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
    size_t remaining;
    size_t text_length;
    size_t copy_length;
    int truncated;

    if ( capacity == 0 )
        return;
    if ( used >= capacity )
        used = capacity - 1;

    remaining = capacity - used;
    text_length = strlen ( text );
    truncated = text_length >= remaining;
    copy_length = truncated ? ( remaining > 1 ? remaining - 1 : 0 ) : text_length;

    if ( copy_length )
        memcpy ( target + used, text, copy_length );
    target [ used + copy_length ] = '\0';

    if ( truncated && capturing_item )
        capturing_item -> overflow = 1;

    if ( truncated )
    {
        size_t end = used + copy_length;
        if ( end >= 3 )
        {
            target [ end - 3 ] = '.';
            target [ end - 2 ] = '.';
            target [ end - 1 ] = '.';
        }
    }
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
    print_buffer_flush ( );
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

static COLORREF edge_color ( enum edge_kind kind );

static void fill_rect ( HDC dc, const RECT * rect, COLORREF color )
{
    HBRUSH brush = ( HBRUSH ) GetStockObject ( DC_BRUSH );
    if ( brush )
    {
        SetDCBrushColor ( dc, color );
        FillRect ( dc, rect, brush );
    }
}

static void draw_scrollbar ( HDC dc, const RECT * track, const RECT * thumb )
{
    fill_rect ( dc, track, RGB ( 30, 41, 59 ) );
    fill_rect ( dc, thumb, RGB ( 71, 85, 105 ) );
}

static void draw_text ( HDC dc, const char * text, RECT rect, COLORREF color, HFONT font, UINT flags )
{
    HFONT previous = font ? ( HFONT ) SelectObject ( dc, font ) : NULL;
    set_color ( dc, color );
    DrawTextA ( dc, text, -1, & rect, flags );
    if ( previous && previous != ( HFONT ) HGDI_ERROR )
        SelectObject ( dc, previous );
}

static void draw_line ( HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int width )
{
    HPEN pen = NULL;
    HPEN previous;
    int owned = 0;
    int i;

    for ( i = 0; i < 4; i ++ )
        if ( color == edge_color ( ( enum edge_kind ) i ) && width == scale_ui ( 2 ) )
        {
            pen = edge_pens [ i ];
            break;
        }
    if ( ! pen )
    {
        pen = CreatePen ( PS_SOLID, width, color );
        owned = 1;
    }
    if ( ! pen )
        return;

    previous = ( HPEN ) SelectObject ( dc, pen );
    if ( ! previous || previous == ( HPEN ) HGDI_ERROR )
    {
        if ( owned )
            DeleteObject ( pen );
        return;
    }
    MoveToEx ( dc, x1, y1, NULL );
    LineTo ( dc, x2, y2 );
    SelectObject ( dc, previous );
    if ( owned )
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

static void draw_legend_item ( HDC dc, int x, int y, enum edge_kind kind,
                               const char * label, int label_width )
{
    draw_line ( dc, x, y + scale_ui ( 7 ), x + scale_ui ( 18 ), y + scale_ui ( 7 ),
                edge_color ( kind ), scale_ui ( 2 ) );
    draw_text ( dc, label,
                ( RECT ) { x + scale_ui ( 23 ), y - scale_ui ( 4 ),
                           x + scale_ui ( 23 + label_width ), y + scale_ui ( 18 ) },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
}

static RECT get_group_tab_rect ( int group, int width )
{
    int x = scale_ui ( 26 );
    int y = scale_ui ( 82 );
    int tab_width = scale_ui ( 132 );
    int tab_height = scale_ui ( 34 );
    int count = group_count ( );
    int gap = scale_ui ( 10 );
    int available_width = width - x - scale_ui ( 26 );
    RECT rect;

    if ( count > 0 )
    {
        int fitted_width = ( available_width - gap * ( count - 1 ) ) / count;
        if ( fitted_width < tab_width )
            tab_width = fitted_width;
    }
    if ( tab_width < scale_ui ( 72 ) )
        tab_width = scale_ui ( 72 );

    x += group * ( tab_width + gap );
    rect.left = x;
    rect.top = y;
    rect.right = x + tab_width;
    rect.bottom = y + tab_height;
    return rect;
}

static void draw_group_tabs ( HDC dc, int width )
{
    int group;
    for ( group = 0; group < group_count ( ); group ++ )
    {
        RECT rect = get_group_tab_rect ( group, width );
        char label [ 32 ];

        fill_rect ( dc, & rect, group == active_group ? RGB ( 37, 99, 235 ) :
                    group == hovered_group ? RGB ( 51, 65, 85 ) : RGB ( 30, 41, 59 ) );
        sprintf_s ( label, sizeof ( label ), "GROUP %d", group );
        draw_text ( dc, label, rect, RGB ( 241, 245, 249 ), body_font, DT_CENTER | DT_VCENTER | DT_SINGLELINE );
    }
}

static int group_at_point ( int x, int y, int width )
{
    int group;

    if ( y < scale_ui ( 82 ) || y >= scale_ui ( 116 ) )
        return -1;

    for ( group = 0; group < group_count ( ); group ++ )
    {
        RECT rect = get_group_tab_rect ( group, width );
        if ( x >= rect.left && x < rect.right )
            return group;
    }

    return -1;
}

static int sentence_at_point ( POINT point, const struct gui_layout * layout )
{
    struct list_scrollbar scrollbar;
    int card_left = layout -> left_panel.left + scale_ui ( 14 );
    int card_right = layout -> left_panel.right - scale_ui ( 14 );
    int row_offset;
    int index;

    if ( point.x < card_left || point.x >= card_right ||
         point.y < layout -> list_viewport.top || point.y >= layout -> list_viewport.bottom )
        return -1;

    get_list_scrollbar ( & layout -> left_panel, & layout -> list_viewport, & scrollbar );
    if ( scrollbar.maximum && PtInRect ( & scrollbar.track, point ) )
        return -1;

    row_offset = point.y - scale_ui ( LIST_TOP ) + list_scroll;
    index = row_offset / scale_ui ( CARD_STRIDE );
    if ( row_offset % scale_ui ( CARD_STRIDE ) >= scale_ui ( 56 ) ||
         index < 0 || index >= sentence_counts [ active_group ] )
        return -1;

    return index;
}

static void invalidate_group_tab ( HWND window, int group )
{
    RECT client;
    RECT rect;

    if ( group < 0 || group >= group_count ( ) )
        return;

    GetClientRect ( window, & client );
    rect = get_group_tab_rect ( group, client.right - client.left );
    InvalidateRect ( window, & rect, FALSE );
}

static void invalidate_sentence_card ( HWND window, int sentence )
{
    RECT client;
    struct gui_layout layout;
    RECT rect;

    if ( sentence < 0 || sentence >= sentence_counts [ active_group ] )
        return;

    get_window_layout ( window, & client, & layout );
    rect.left = layout.left_panel.left + scale_ui ( 14 );
    rect.top = scale_ui ( LIST_TOP ) - list_scroll +
               sentence * scale_ui ( CARD_STRIDE );
    rect.right = layout.left_panel.right - scale_ui ( 14 );
    rect.bottom = rect.top + scale_ui ( 56 );
    InvalidateRect ( window, & rect, FALSE );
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
    int x = panel.left + scale_ui ( 14 );
    int card_width = left_width - scale_ui ( 28 );
    int stride = scale_ui ( CARD_STRIDE );
    int viewport_height = panel.bottom - scale_ui ( 12 ) - scale_ui ( LIST_TOP );
    int first_sentence = list_scroll / stride;
    int last_sentence = ( list_scroll + viewport_height + stride - 1 ) / stride;
    int y = scale_ui ( LIST_TOP ) - list_scroll + first_sentence * stride;
    int saved_dc;
    char count_text [ 64 ];

    if ( last_sentence > sentence_counts [ active_group ] )
        last_sentence = sentence_counts [ active_group ];

    sprintf_s ( count_text, sizeof ( count_text ), "%d generated sentence%s",
                sentence_counts [ active_group ],
                sentence_counts [ active_group ] == 1 ? "" : "s" );
    draw_text ( dc, "Generated sentences", ( RECT ) { x, panel.top + scale_ui ( 17 ), panel.right - scale_ui ( 12 ), panel.top + scale_ui ( 42 ) },
                RGB ( 241, 245, 249 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_text ( dc, count_text, ( RECT ) { x, panel.top + scale_ui ( 43 ), panel.right - scale_ui ( 12 ), panel.top + scale_ui ( 64 ) },
                RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );

    saved_dc = SaveDC ( dc );
    if ( ! saved_dc )
        return;
    IntersectClipRect ( dc, panel.left + 1, scale_ui ( LIST_TOP ), panel.right - 1, panel.bottom - scale_ui ( 12 ) );
    for ( i = first_sentence; i < last_sentence; i ++ )
    {
        RECT card = { x, y, x + card_width, y + scale_ui ( 56 ) };
        RECT number_rect = { x + scale_ui ( 12 ), y + scale_ui ( 8 ), x + scale_ui ( 43 ), y + scale_ui ( 48 ) };
        RECT text_rect = { x + scale_ui ( 50 ), y + scale_ui ( 7 ), x + card_width - scale_ui ( 10 ), y + scale_ui ( 50 ) };
        char number [ 16 ];

        fill_rect ( dc, & card, i == selected_sentence ? RGB ( 30, 58, 95 ) :
                    i == hovered_sentence ? RGB ( 51, 65, 85 ) : RGB ( 30, 41, 59 ) );
        sprintf_s ( number, sizeof ( number ), "%02d", i + 1 );
        draw_text ( dc, number, number_rect, RGB ( 96, 165, 250 ), mono_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
        draw_text ( dc, sentence_items [ active_group ] [ i ].text, text_rect,
                    RGB ( 226, 232, 240 ), body_font, DT_LEFT | DT_VCENTER | DT_WORDBREAK | DT_END_ELLIPSIS );
        y += scale_ui ( CARD_STRIDE );
    }
    RestoreDC ( dc, saved_dc );

    if ( ! sentence_counts [ active_group ] )
        draw_text ( dc, "No generated sentences in this group.",
                    ( RECT ) { x, scale_ui ( LIST_TOP + 10 ), panel.right - scale_ui ( 10 ), scale_ui ( LIST_TOP + 48 ) },
                    RGB ( 148, 163, 184 ), small_font, DT_LEFT | DT_WORDBREAK );

    if ( dropped_sentences [ active_group ] )
    {
        char warning [ 96 ];
        sprintf_s ( warning, sizeof ( warning ), "%d additional sentences omitted", dropped_sentences [ active_group ] );
        draw_text ( dc, warning, ( RECT ) { x, panel.bottom - scale_ui ( 34 ), panel.right - scale_ui ( 10 ), panel.bottom - scale_ui ( 12 ) },
                    RGB ( 251, 191, 36 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    }

    if ( sentence_counts [ active_group ] )
    {
        RECT viewport = { 0, scale_ui ( LIST_TOP ), 0, panel.bottom - scale_ui ( 12 ) };
        struct list_scrollbar scrollbar;

        get_list_scrollbar ( & panel, & viewport, & scrollbar );
        if ( scrollbar.maximum )
        {
            RECT track = scrollbar.track;
            RECT thumb = scrollbar.thumb;

            track.left += scale_ui ( 4 );
            track.right -= scale_ui ( 4 );
            thumb.left += scale_ui ( 4 );
            thumb.right -= scale_ui ( 4 );
            draw_scrollbar ( dc, & track, & thumb );
        }
    }
}

static POINT graph_node_position ( const struct graph_node * node, int canvas_left, int canvas_top )
{
    POINT position;

    position.x = canvas_left + scale_ui ( 24 ) +
                 node -> column * scale_ui ( NODE_COLUMN_STEP ) - graph_scroll_x;
    position.y = canvas_top + scale_ui ( 22 ) +
                 node -> row * scale_ui ( NODE_ROW_STEP ) - graph_scroll_y;
    return position;
}

static void draw_graph ( HDC dc, RECT panel )
{
    struct sentence_item * item;
    struct graph_scrollbars scrollbars;
    int canvas_left = panel.left + scale_ui ( 14 );
    int canvas_top = scale_ui ( GRAPH_TOP );
    RECT bounds = { canvas_left, canvas_top, panel.right - scale_ui ( 14 ),
                    panel.bottom - scale_ui ( 14 ) };
    int saved_dc;
    int i;

    if ( ! sentence_counts [ active_group ] )
        return;

    item = & sentence_items [ active_group ] [ selected_sentence ];
    get_graph_scrollbars ( item, & bounds, & scrollbars );
    saved_dc = SaveDC ( dc );
    if ( ! saved_dc )
        return;
    IntersectClipRect ( dc, scrollbars.viewport.left, scrollbars.viewport.top,
                        scrollbars.viewport.right, scrollbars.viewport.bottom );

    for ( i = 0; i < item -> edge_count; i ++ )
    {
        const struct graph_edge * edge = & item -> edges [ i ];
        const struct graph_node * from = & item -> nodes [ edge -> from ];
        const struct graph_node * to = & item -> nodes [ edge -> to ];
        POINT from_position = graph_node_position ( from, canvas_left, canvas_top );
        POINT to_position = graph_node_position ( to, canvas_left, canvas_top );
        int x1 = from_position.x + scale_ui ( NODE_WIDTH ) / 2;
        int y1 = from_position.y + scale_ui ( NODE_HEIGHT ) / 2;
        int x2 = to_position.x + scale_ui ( NODE_WIDTH ) / 2;
        int y2 = to_position.y + scale_ui ( NODE_HEIGHT ) / 2;

        if ( ( x1 < scrollbars.viewport.left && x2 < scrollbars.viewport.left ) ||
             ( x1 >= scrollbars.viewport.right && x2 >= scrollbars.viewport.right ) ||
             ( y1 < scrollbars.viewport.top && y2 < scrollbars.viewport.top ) ||
             ( y1 >= scrollbars.viewport.bottom && y2 >= scrollbars.viewport.bottom ) )
            continue;

        if ( edge -> kind == EDGE_SENTENCE_START && from -> column == to -> column )
        {
            int lane_x = x1 + scale_ui ( NODE_WIDTH ) / 2 + scale_ui ( 8 );
            int node_right = x1 + scale_ui ( NODE_WIDTH ) / 2;

            draw_line ( dc, node_right, y1, lane_x, y1, edge_color ( edge -> kind ), scale_ui ( 2 ) );
            draw_line ( dc, lane_x, y1, lane_x, y2, edge_color ( edge -> kind ), scale_ui ( 2 ) );
            draw_line ( dc, lane_x, y2, node_right, y2, edge_color ( edge -> kind ), scale_ui ( 2 ) );
        }
        else
            draw_line ( dc, x1, y1, x2, y2, edge_color ( edge -> kind ), scale_ui ( 2 ) );
    }

    for ( i = 0; i < item -> node_count; i ++ )
    {
        const struct graph_node * node = & item -> nodes [ i ];
        POINT position = graph_node_position ( node, canvas_left, canvas_top );
        int x = position.x;
        int y = position.y;
        RECT rect = { x, y, x + scale_ui ( NODE_WIDTH ), y + scale_ui ( NODE_HEIGHT ) };
        RECT label_rect = { x + scale_ui ( 8 ), y + scale_ui ( 4 ), x + scale_ui ( NODE_WIDTH - 8 ), y + scale_ui ( NODE_HEIGHT - 4 ) };
        char label [ EN_CHAR_NUM + 32 ];

        if ( rect.right < scrollbars.viewport.left || rect.left >= scrollbars.viewport.right ||
             rect.bottom < scrollbars.viewport.top || rect.top >= scrollbars.viewport.bottom )
            continue;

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
            RECT breakpoint_rect = { x + scale_ui ( NODE_WIDTH - 24 ), y - scale_ui ( 5 ), x + scale_ui ( NODE_WIDTH - 6 ), y + scale_ui ( 5 ) };
            fill_rect ( dc, & breakpoint_rect, RGB ( 251, 146, 60 ) );
        }
    }
    RestoreDC ( dc, saved_dc );

    if ( scrollbars.horizontal )
    {
        RECT track = scrollbars.horizontal_track;
        RECT thumb = scrollbars.horizontal_thumb;

        track.top += ( track.bottom - track.top - scale_ui ( 4 ) ) / 2;
        track.bottom = track.top + scale_ui ( 4 );
        thumb.top = track.top;
        thumb.bottom = track.bottom;
        draw_scrollbar ( dc, & track, & thumb );
    }
    if ( scrollbars.vertical )
    {
        RECT track = scrollbars.vertical_track;
        RECT thumb = scrollbars.vertical_thumb;

        track.left += ( track.right - track.left - scale_ui ( 4 ) ) / 2;
        track.right = track.left + scale_ui ( 4 );
        thumb.left = track.left;
        thumb.right = track.right;
        draw_scrollbar ( dc, & track, & thumb );
    }

    if ( item -> overflow )
        draw_text ( dc, "Sentence text or graph details exceeded the display limit.",
                    ( RECT ) { panel.left + scale_ui ( 18 ), panel.bottom - scale_ui ( 36 ),
                               panel.right - scale_ui ( 18 ), panel.bottom - scale_ui ( 16 ) },
                    RGB ( 251, 191, 36 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
}

static void draw_interface ( HDC dc, const RECT * client )
{
    int width = client -> right - client -> left;
    struct gui_layout layout;
    RECT update_rect;
    RECT intersection;
    RECT graph_area;
    int has_update_rect;
    RECT background = { 0, 0, width, client -> bottom - client -> top };
    RECT sentence_rect;
    char count_text [ 80 ];
    int legend_x;
    int legend_y = scale_ui ( PANEL_TOP + 55 );
    int legend_advance [ 3 ];
    int compact_legend;
    const char * legend_labels [ 4 ];
    const int full_label_widths [ 4 ] = { 89, 102, 122, 107 };
    const int compact_label_widths [ 4 ] = { 45, 62, 48, 35 };
    int i;

    get_layout ( client, & layout );
    has_update_rect = GetClipBox ( dc, & update_rect ) != ERROR;
    graph_area.left = layout.right_panel.left + scale_ui ( 14 );
    graph_area.top = scale_ui ( GRAPH_TOP );
    graph_area.right = layout.right_panel.right;
    graph_area.bottom = layout.right_panel.bottom;

    fill_rect ( dc, & background, RGB ( 15, 23, 42 ) );
    draw_text ( dc, "BISECTION", ( RECT ) { scale_ui ( 26 ), scale_ui ( 16 ), scale_ui ( 420 ), scale_ui ( 52 ) },
                RGB ( 248, 250, 252 ), title_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_text ( dc, "Explore generated sentences and their linked data structures",
                ( RECT ) { scale_ui ( 28 ), scale_ui ( 52 ), width - scale_ui ( 24 ), scale_ui ( 76 ) },
                RGB ( 148, 163, 184 ), small_font,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    draw_group_tabs ( dc, width );

    fill_rect ( dc, & layout.left_panel, RGB ( 17, 26, 45 ) );
    fill_rect ( dc, & layout.right_panel, RGB ( 17, 26, 45 ) );
    if ( ! has_update_rect || IntersectRect ( & intersection, & update_rect, & layout.left_panel ) )
        draw_sentence_list ( dc, layout.left_panel, layout.left_panel.right - layout.left_panel.left );

    draw_text ( dc, "Sentence structure", ( RECT ) { layout.right_panel.left + scale_ui ( 16 ), scale_ui ( PANEL_TOP + 16 ), width - scale_ui ( 38 ), scale_ui ( PANEL_TOP + 42 ) },
                RGB ( 241, 245, 249 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    if ( sentence_counts [ active_group ] )
    {
        sentence_rect.left = layout.right_panel.left + scale_ui ( 16 );
        sentence_rect.top = scale_ui ( PANEL_TOP + 40 );
        sentence_rect.right = width - scale_ui ( 34 );
        sentence_rect.bottom = scale_ui ( PANEL_TOP + 65 );
        draw_text ( dc, sentence_items [ active_group ] [ selected_sentence ].text, sentence_rect,
                    RGB ( 203, 213, 225 ), small_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS );
    }

    legend_x = layout.right_panel.left + scale_ui ( 16 );
    compact_legend = layout.right_panel.right - legend_x - scale_ui ( 14 ) < scale_ui ( 575 );
    if ( compact_legend )
    {
        legend_labels [ 0 ] = "words";
        legend_labels [ 1 ] = "segments";
        legend_labels [ 2 ] = "nested";
        legend_labels [ 3 ] = "start";
        legend_advance [ 0 ] = 80;
        legend_advance [ 1 ] = 94;
        legend_advance [ 2 ] = 80;
    }
    else
    {
        legend_labels [ 0 ] = "next / prior";
        legend_labels [ 1 ] = "segment / down";
        legend_labels [ 2 ] = "nested sentence";
        legend_labels [ 3 ] = "sentence start";
        legend_advance [ 0 ] = 122;
        legend_advance [ 1 ] = 137;
        legend_advance [ 2 ] = 158;
    }
    for ( i = 0; i < 4; i ++ )
    {
        int label_width = compact_legend ? compact_label_widths [ i ] : full_label_widths [ i ];
        draw_legend_item ( dc, legend_x, legend_y, ( enum edge_kind ) i,
                           legend_labels [ i ], label_width );
        if ( i < 3 )
            legend_x += scale_ui ( legend_advance [ i ] );
    }

    if ( sentence_counts [ active_group ] )
    {
        struct sentence_item * item = & sentence_items [ active_group ] [ selected_sentence ];
        sprintf_s ( count_text, sizeof ( count_text ), "%d nodes  /  %d links", item -> node_count, item -> edge_count );
        draw_text ( dc, count_text, ( RECT ) { layout.right_panel.right - scale_ui ( 180 ), scale_ui ( PANEL_TOP + 17 ), layout.right_panel.right - scale_ui ( 16 ), scale_ui ( PANEL_TOP + 42 ) },
                    RGB ( 100, 116, 139 ), small_font, DT_RIGHT | DT_VCENTER | DT_SINGLELINE );
        if ( ! has_update_rect || IntersectRect ( & intersection, & update_rect, & graph_area ) )
            draw_graph ( dc, layout.right_panel );
    }
    else if ( ! has_update_rect || IntersectRect ( & intersection, & update_rect, & graph_area ) )
    {
        draw_text ( dc, "No structure to display.",
                    ( RECT ) { layout.right_panel.left + scale_ui ( 18 ), scale_ui ( GRAPH_TOP + 18 ), width - scale_ui ( 38 ), scale_ui ( GRAPH_TOP + 60 ) },
                    RGB ( 148, 163, 184 ), body_font, DT_LEFT | DT_VCENTER | DT_SINGLELINE );
    }

}

static void create_fonts ( void )
{
    int i;

    title_font = CreateFontA ( scale_ui ( 27 ), 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    body_font = CreateFontA ( scale_ui ( 16 ), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    small_font = CreateFontA ( scale_ui ( 13 ), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, "Segoe UI" );
    mono_font = CreateFontA ( scale_ui ( 14 ), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              FIXED_PITCH | FF_MODERN, "Consolas" );
    for ( i = 0; i < 4; i ++ )
        edge_pens [ i ] = CreatePen ( PS_SOLID, scale_ui ( 2 ), edge_color ( ( enum edge_kind ) i ) );
}

static void destroy_fonts ( void )
{
    int i;

    if ( title_font ) DeleteObject ( title_font );
    if ( body_font ) DeleteObject ( body_font );
    if ( small_font ) DeleteObject ( small_font );
    if ( mono_font ) DeleteObject ( mono_font );
    for ( i = 0; i < 4; i ++ )
    {
        if ( edge_pens [ i ] )
            DeleteObject ( edge_pens [ i ] );
        edge_pens [ i ] = NULL;
    }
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
    collected_groups [ group ] = 1;
}

static void ensure_group_collected ( int group )
{
    if ( group >= 0 && group < group_count ( ) && ! collected_groups [ group ] )
        collect_group ( group );
}

static void activate_group ( HWND window, int group )
{
    if ( group < 0 || group >= group_count ( ) )
        return;

    active_group = group;
    ensure_group_collected ( active_group );
    reset_selection_view ( );
    InvalidateRect ( window, NULL, FALSE );
}

static void set_ui_dpi ( UINT dpi )
{
    if ( ! dpi || dpi == ui_dpi )
        return;

    if ( ui_dpi )
    {
        list_scroll = MulDiv ( list_scroll, dpi, ui_dpi );
        graph_scroll_x = MulDiv ( graph_scroll_x, dpi, ui_dpi );
        graph_scroll_y = MulDiv ( graph_scroll_y, dpi, ui_dpi );
    }
    ui_dpi = dpi;
    destroy_back_buffer ( );
    destroy_fonts ( );
    create_fonts ( );
}

static void destroy_back_buffer ( void )
{
    if ( back_buffer_dc )
    {
        if ( back_buffer_bitmap )
        {
            SelectObject ( back_buffer_dc, back_buffer_original_bitmap );
            DeleteObject ( back_buffer_bitmap );
        }
        DeleteDC ( back_buffer_dc );
    }

    back_buffer_dc = NULL;
    back_buffer_bitmap = NULL;
    back_buffer_original_bitmap = NULL;
    back_buffer_width = 0;
    back_buffer_height = 0;
}

static int ensure_back_buffer ( HDC reference_dc, int width, int height )
{
    HDC dc;
    HBITMAP bitmap;
    HBITMAP original_bitmap;

    if ( back_buffer_dc && back_buffer_bitmap &&
         back_buffer_width == width && back_buffer_height == height )
        return 1;

    destroy_back_buffer ( );
    if ( width <= 0 || height <= 0 )
        return 0;

    dc = CreateCompatibleDC ( reference_dc );
    if ( ! dc )
        return 0;

    bitmap = CreateCompatibleBitmap ( reference_dc, width, height );
    if ( ! bitmap )
    {
        DeleteDC ( dc );
        return 0;
    }

    original_bitmap = ( HBITMAP ) SelectObject ( dc, bitmap );
    if ( ! original_bitmap || original_bitmap == ( HBITMAP ) HGDI_ERROR )
    {
        DeleteObject ( bitmap );
        DeleteDC ( dc );
        return 0;
    }

    back_buffer_dc = dc;
    back_buffer_bitmap = bitmap;
    back_buffer_original_bitmap = original_bitmap;
    back_buffer_width = width;
    back_buffer_height = height;
    return 1;
}

static LRESULT CALLBACK window_proc ( HWND window, UINT message, WPARAM wparam, LPARAM lparam )
{
    switch ( message )
    {
        case WM_CREATE:
            main_window = window;
            ui_dpi = GetDpiForWindow ( window );
            if ( ! ui_dpi )
                ui_dpi = 96;
            create_fonts ( );
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
        {
            PAINTSTRUCT paint;
            RECT client;
            HDC dc = BeginPaint ( window, & paint );
            int width;
            int height;

            GetClientRect ( window, & client );
            width = client.right - client.left;
            height = client.bottom - client.top;
            if ( ! ensure_back_buffer ( dc, width, height ) )
                draw_interface ( dc, & client );
            else
            {
                int saved_dc = SaveDC ( back_buffer_dc );

                if ( saved_dc )
                {
                    IntersectClipRect ( back_buffer_dc, paint.rcPaint.left, paint.rcPaint.top,
                                        paint.rcPaint.right, paint.rcPaint.bottom );
                    draw_interface ( back_buffer_dc, & client );
                    RestoreDC ( back_buffer_dc, saved_dc );
                }
                else
                    draw_interface ( back_buffer_dc, & client );

                if ( ! BitBlt ( dc, paint.rcPaint.left, paint.rcPaint.top,
                                paint.rcPaint.right - paint.rcPaint.left,
                                paint.rcPaint.bottom - paint.rcPaint.top,
                                back_buffer_dc, paint.rcPaint.left, paint.rcPaint.top, SRCCOPY ) )
                    draw_interface ( dc, & client );
            }
            EndPaint ( window, & paint );
            return 0;
        }

        case WM_SIZE:
            set_ui_dpi ( GetDpiForWindow ( window ) );
            clamp_scroll_positions ( window );
            InvalidateRect ( window, NULL, FALSE );
            return 0;

        case WM_DPICHANGED:
        {
            RECT * suggested = ( RECT * ) lparam;
            UINT dpi = HIWORD ( wparam );

            set_ui_dpi ( dpi );
            SetWindowPos ( window, NULL, suggested -> left, suggested -> top,
                           suggested -> right - suggested -> left,
                           suggested -> bottom - suggested -> top,
                           SWP_NOZORDER | SWP_NOACTIVATE );
            clamp_scroll_positions ( window );
            InvalidateRect ( window, NULL, FALSE );
            return 0;
        }

        case WM_MOUSEMOVE:
        {
            POINT point = { GET_X_LPARAM ( lparam ), GET_Y_LPARAM ( lparam ) };
            RECT client;
            struct gui_layout layout;
            int group;
            int sentence = -1;

            get_window_layout ( window, & client, & layout );
            group = group_at_point ( point.x, point.y,
                                    client.right - client.left );

            if ( list_scrollbar_drag )
            {
                struct list_scrollbar scrollbar;

                get_list_scrollbar ( & layout.left_panel, & layout.list_viewport, & scrollbar );
                update_scrollbar_drag ( & scrollbar.track, & scrollbar.thumb, 0,
                                        scrollbar.maximum, list_scrollbar_drag_position,
                                        list_scrollbar_drag_origin, point.y, & list_scroll );
                SetCursor ( LoadCursorW ( NULL, IDC_ARROW ) );
                InvalidateRect ( window, & layout.list_viewport, FALSE );
                return 0;
            }

            if ( graph_scrollbar_drag != GRAPH_SCROLLBAR_NONE )
            {
                struct graph_scrollbars scrollbars;
                const struct sentence_item * item = sentence_counts [ active_group ]
                    ? & sentence_items [ active_group ] [ selected_sentence ] : NULL;
                int horizontal = graph_scrollbar_drag == GRAPH_SCROLLBAR_HORIZONTAL;
                const RECT * track;
                const RECT * thumb;
                int maximum;
                int coordinate;
                int * scroll_position;

                get_graph_scrollbars ( item, & layout.graph_viewport, & scrollbars );
                track = horizontal ? & scrollbars.horizontal_track : & scrollbars.vertical_track;
                thumb = horizontal ? & scrollbars.horizontal_thumb : & scrollbars.vertical_thumb;
                maximum = horizontal ? scrollbars.maximum_x : scrollbars.maximum_y;
                coordinate = horizontal ? point.x : point.y;
                scroll_position = horizontal ? & graph_scroll_x : & graph_scroll_y;
                update_scrollbar_drag ( track, thumb, horizontal, maximum,
                                        graph_scrollbar_drag_position,
                                        graph_scrollbar_drag_origin, coordinate, scroll_position );
                SetCursor ( LoadCursorW ( NULL, IDC_ARROW ) );
                InvalidateRect ( window, & layout.graph_viewport, FALSE );
                return 0;
            }

            if ( group < 0 )
                sentence = sentence_at_point ( point, & layout );
            if ( group != hovered_group || sentence != hovered_sentence )
            {
                invalidate_group_tab ( window, hovered_group );
                invalidate_group_tab ( window, group );
                invalidate_sentence_card ( window, hovered_sentence );
                invalidate_sentence_card ( window, sentence );
                hovered_group = group;
                hovered_sentence = sentence;
            }
            if ( ! tracking_mouse )
            {
                TRACKMOUSEEVENT tracking;
                tracking.cbSize = sizeof ( tracking );
                tracking.dwFlags = TME_LEAVE;
                tracking.hwndTrack = window;
                tracking.dwHoverTime = 0;
                if ( TrackMouseEvent ( & tracking ) )
                    tracking_mouse = 1;
            }
            SetCursor ( LoadCursorW ( NULL, ( group >= 0 || sentence >= 0 ) ? IDC_HAND : IDC_ARROW ) );
            return 0;
        }

        case WM_MOUSELEAVE:
            tracking_mouse = 0;
            if ( hovered_group >= 0 || hovered_sentence >= 0 )
            {
                invalidate_group_tab ( window, hovered_group );
                invalidate_sentence_card ( window, hovered_sentence );
                hovered_group = hovered_sentence = -1;
            }
            return 0;

        case WM_SETCURSOR:
            if ( LOWORD ( lparam ) == HTCLIENT )
            {
                SetCursor ( LoadCursorW ( NULL, ! list_scrollbar_drag &&
                                          graph_scrollbar_drag == GRAPH_SCROLLBAR_NONE &&
                                          ( hovered_group >= 0 || hovered_sentence >= 0 ) ?
                                          IDC_HAND : IDC_ARROW ) );
                return TRUE;
            }
            break;

        case WM_LBUTTONDOWN:
        {
            int x = GET_X_LPARAM ( lparam );
            int y = GET_Y_LPARAM ( lparam );
            RECT client;
            struct gui_layout layout;
            int group;

            SetFocus ( window );
            get_window_layout ( window, & client, & layout );
            group = group_at_point ( x, y, client.right - client.left );
            {
                struct list_scrollbar scrollbar;
                POINT point = { x, y };

                get_list_scrollbar ( & layout.left_panel, & layout.list_viewport, & scrollbar );
                if ( scrollbar.maximum )
                {
                    enum scrollbar_click_result result = handle_scrollbar_click (
                        & scrollbar.track, & scrollbar.thumb, & layout.list_viewport, 0,
                        scrollbar.maximum, & list_scroll, & list_scrollbar_drag_origin,
                        & list_scrollbar_drag_position, point );

                    if ( result != SCROLLBAR_CLICK_NONE )
                    {
                        if ( result == SCROLLBAR_CLICK_THUMB )
                        {
                            list_scrollbar_drag = 1;
                            SetCapture ( window );
                            SetCursor ( LoadCursorW ( NULL, IDC_ARROW ) );
                        }
                        InvalidateRect ( window, & layout.list_viewport, FALSE );
                        return 0;
                    }
                }
            }
            if ( sentence_counts [ active_group ] )
            {
                struct graph_scrollbars scrollbars;
                struct sentence_item * item =
                    & sentence_items [ active_group ] [ selected_sentence ];
                POINT point = { x, y };

                get_graph_scrollbars ( item, & layout.graph_viewport, & scrollbars );
                if ( scrollbars.horizontal )
                {
                    enum scrollbar_click_result result = handle_scrollbar_click (
                        & scrollbars.horizontal_track, & scrollbars.horizontal_thumb,
                        & scrollbars.viewport, 1, scrollbars.maximum_x, & graph_scroll_x,
                        & graph_scrollbar_drag_origin, & graph_scrollbar_drag_position, point );

                    if ( result != SCROLLBAR_CLICK_NONE )
                    {
                        if ( result == SCROLLBAR_CLICK_THUMB )
                        {
                            graph_scrollbar_drag = GRAPH_SCROLLBAR_HORIZONTAL;
                            SetCapture ( window );
                        }
                        InvalidateRect ( window, & layout.graph_viewport, FALSE );
                        return 0;
                    }
                }
                if ( scrollbars.vertical )
                {
                    enum scrollbar_click_result result = handle_scrollbar_click (
                        & scrollbars.vertical_track, & scrollbars.vertical_thumb,
                        & scrollbars.viewport, 0, scrollbars.maximum_y, & graph_scroll_y,
                        & graph_scrollbar_drag_origin, & graph_scrollbar_drag_position, point );

                    if ( result != SCROLLBAR_CLICK_NONE )
                    {
                        if ( result == SCROLLBAR_CLICK_THUMB )
                        {
                            graph_scrollbar_drag = GRAPH_SCROLLBAR_VERTICAL;
                            SetCapture ( window );
                        }
                        InvalidateRect ( window, & layout.graph_viewport, FALSE );
                        return 0;
                    }
                }
            }

            if ( group >= 0 )
            {
                activate_group ( window, group );
                return 0;
            }

            {
                POINT point = { x, y };
                int index = sentence_at_point ( point, & layout );
                if ( index >= 0 )
                {
                    int previous_sentence = selected_sentence;

                    selected_sentence = index;
                    graph_scroll_x = graph_scroll_y = 0;
                    hovered_sentence = index;
                    invalidate_sentence_card ( window, previous_sentence );
                    invalidate_sentence_card ( window, index );
                    InvalidateRect ( window, & layout.right_panel, FALSE );
                }
            }
            return 0;
        }

        case WM_LBUTTONUP:
            if ( list_scrollbar_drag )
            {
                list_scrollbar_drag = 0;
                ReleaseCapture ( );
                return 0;
            }
            if ( graph_scrollbar_drag != GRAPH_SCROLLBAR_NONE )
            {
                graph_scrollbar_drag = GRAPH_SCROLLBAR_NONE;
                ReleaseCapture ( );
                return 0;
            }
            break;

        case WM_CAPTURECHANGED:
            list_scrollbar_drag = 0;
            graph_scrollbar_drag = GRAPH_SCROLLBAR_NONE;
            return 0;

        case WM_CANCELMODE:
        case WM_KILLFOCUS:
            if ( list_scrollbar_drag || graph_scrollbar_drag != GRAPH_SCROLLBAR_NONE )
            {
                list_scrollbar_drag = 0;
                graph_scrollbar_drag = GRAPH_SCROLLBAR_NONE;
                ReleaseCapture ( );
                InvalidateRect ( window, NULL, FALSE );
            }
            return 0;

        case WM_MOUSEWHEEL:
        {
            POINT point;
            RECT client;
            int delta = GET_WHEEL_DELTA_WPARAM ( wparam );
            struct gui_layout layout;
            int scroll_before;
            int hover_before;

            point.x = GET_X_LPARAM ( lparam );
            point.y = GET_Y_LPARAM ( lparam );
            ScreenToClient ( window, & point );
            get_window_layout ( window, & client, & layout );
            if ( point.x >= layout.list_viewport.left && point.x < layout.list_viewport.right &&
                 point.y >= layout.list_viewport.top && point.y < layout.list_viewport.bottom )
            {
                int viewport_height = layout.list_viewport.bottom - layout.list_viewport.top;
                scroll_before = list_scroll;
                hover_before = hovered_sentence;
                list_scroll -= MulDiv ( delta, scale_ui ( CARD_STRIDE ), WHEEL_DELTA );
                list_scroll = clamp ( list_scroll, 0, get_list_scroll_limit ( viewport_height ) );
                hovered_sentence = sentence_at_point ( point, & layout );
                if ( list_scroll != scroll_before || hovered_sentence != hover_before )
                    InvalidateRect ( window, & layout.list_viewport, FALSE );
                return 0;
            }
            else if ( point.x >= layout.graph_viewport.left && point.x < layout.graph_viewport.right &&
                      point.y >= layout.graph_viewport.top && point.y < layout.graph_viewport.bottom )
            {
                int horizontal = ( GetKeyState ( VK_SHIFT ) & 0x8000 ) != 0;

                if ( scroll_graph_by ( window, horizontal,
                                       -MulDiv ( delta, scale_ui ( 72 ), WHEEL_DELTA ) ) )
                    InvalidateRect ( window, & layout.graph_viewport, FALSE );
            }
            return 0;
        }

        case WM_KEYDOWN:
            if ( ( wparam == VK_LEFT || wparam == VK_RIGHT ) &&
                 ( GetKeyState ( VK_SHIFT ) & 0x8000 ) )
            {
                RECT client;
                struct gui_layout layout;

                if ( scroll_graph_by ( window, 1,
                                       wparam == VK_RIGHT ? scale_ui ( 72 ) : -scale_ui ( 72 ) ) )
                {
                    get_window_layout ( window, & client, & layout );
                    InvalidateRect ( window, & layout.graph_viewport, FALSE );
                }
            }
            else if ( wparam == VK_LEFT || wparam == VK_RIGHT )
            {
                int group = active_group + ( wparam == VK_RIGHT ? 1 : -1 );
                activate_group ( window, group );
            }
            else if ( wparam == VK_UP || wparam == VK_DOWN ||
                      wparam == VK_HOME || wparam == VK_END ||
                      wparam == VK_PRIOR || wparam == VK_NEXT )
            {
                RECT client;
                struct gui_layout layout;

                if ( wparam == VK_HOME )
                    selected_sentence = 0;
                else if ( wparam == VK_END )
                    selected_sentence = sentence_counts [ active_group ] ? sentence_counts [ active_group ] - 1 : 0;
                else if ( wparam == VK_PRIOR )
                    selected_sentence -= 10;
                else if ( wparam == VK_NEXT )
                    selected_sentence += 10;
                else
                {
                    selected_sentence += wparam == VK_DOWN ? 1 : -1;
                }
                graph_scroll_x = graph_scroll_y = 0;
                hovered_sentence = -1;
                ensure_selected_sentence_visible ( window );
                get_window_layout ( window, & client, & layout );
                InvalidateRect ( window, & layout.list_viewport, FALSE );
                InvalidateRect ( window, & layout.right_panel, FALSE );
            }
            return 0;

        case WM_GETMINMAXINFO:
            ( ( MINMAXINFO * ) lparam ) -> ptMinTrackSize.x = scale_ui ( 980 );
            ( ( MINMAXINFO * ) lparam ) -> ptMinTrackSize.y = scale_ui ( 620 );
            return 0;

        case WM_DESTROY:
            capturing_item = NULL;
            set_sentence_observer ( NULL );
            set_print_sink ( NULL );
            if ( list_scrollbar_drag || graph_scrollbar_drag != GRAPH_SCROLLBAR_NONE )
            {
                list_scrollbar_drag = 0;
                graph_scrollbar_drag = GRAPH_SCROLLBAR_NONE;
                ReleaseCapture ( );
            }
            destroy_back_buffer ( );
            destroy_fonts ( );
            main_window = NULL;
            PostQuitMessage ( 0 );
            return 0;
    }

    return DefWindowProcA ( window, message, wparam, lparam );
}

int launch_gui ( void )
{
    WNDCLASSA window_class;
    MSG message;
    BOOL message_result;
    UINT initial_dpi;

    SetProcessDpiAwarenessContext ( DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 );
    initial_dpi = GetDpiForSystem ( );
    if ( ! initial_dpi )
        initial_dpi = 96;
    ui_dpi = initial_dpi;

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

    memset ( collected_groups, 0, sizeof ( collected_groups ) );
    ensure_group_collected ( 0 );

    main_window = CreateWindowExA ( 0, WINDOW_CLASS_NAME, "Bisection - sentence structure explorer",
                                    WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                                    MulDiv ( 1240, initial_dpi, 96 ), MulDiv ( 820, initial_dpi, 96 ),
                                    NULL, NULL, window_class.hInstance, NULL );
    if ( ! main_window )
    {
        MessageBoxA ( NULL, "Unable to create the Bisection window.", "Bisection", MB_OK | MB_ICONERROR );
        UnregisterClassA ( WINDOW_CLASS_NAME, window_class.hInstance );
        return 1;
    }

    ShowWindow ( main_window, SW_SHOW );
    UpdateWindow ( main_window );

    while ( ( message_result = GetMessageA ( & message, NULL, 0, 0 ) ) > 0 )
    {
        TranslateMessage ( & message );
        DispatchMessageA ( & message );
    }

    if ( message_result == -1 )
    {
        MessageBoxA ( NULL, "The Bisection window message loop failed.", "Bisection", MB_OK | MB_ICONERROR );
        if ( main_window )
            DestroyWindow ( main_window );
        UnregisterClassA ( WINDOW_CLASS_NAME, window_class.hInstance );
        return 1;
    }

    UnregisterClassA ( WINDOW_CLASS_NAME, window_class.hInstance );
    return ( int ) message.wParam;
}
