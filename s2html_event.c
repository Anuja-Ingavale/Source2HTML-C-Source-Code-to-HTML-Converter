
#include <stdio.h>
#include <string.h>
#include "s2html_event.h"

#define SIZE_OF_SYMBOLS (sizeof(symbols))
#define SIZE_OF_OPERATORS (sizeof(operators))
#define WORD_BUFF_SIZE 100

/********** Internal states and event of parser **********/
typedef enum
{
    PSTATE_IDLE,
    PSTATE_PREPROCESSOR_DIRECTIVE,
    PSTATE_SUB_PREPROCESSOR_MAIN,
    PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD,
    PSTATE_SUB_PREPROCESSOR_ASCII_CHAR,
    PSTATE_HEADER_FILE,
    PSTATE_RESERVE_KEYWORD,
    PSTATE_NUMERIC_CONSTANT,
    PSTATE_STRING,
    PSTATE_SINGLE_LINE_COMMENT,
    PSTATE_MULTI_LINE_COMMENT,
    PSTATE_ASCII_CHAR
} pstate_e;

/********** global variables **********/

/* parser state variable */
static pstate_e state = PSTATE_IDLE;

/* sub state is used only in preprocessor state */
static pstate_e state_sub = PSTATE_SUB_PREPROCESSOR_MAIN;

/* event variable to store event and related properties */
static pevent_t pevent_data;
static int event_data_idx = 0;

// Buffer used to temporarily store a word during parsing
static char word[WORD_BUFF_SIZE];
static int word_idx = 0;

// C keywords used for data types and storage class/type qualifiers
static char *res_kwords_data[] = {"const", "volatile", "extern", "auto", "register",
                                  "static", "signed", "unsigned", "short", "long",
                                  "double", "char", "int", "float", "struct",
                                  "union", "enum", "void", "typedef", ""};

// C keywords used for control statements and other operations
static char *res_kwords_non_data[] = {"goto", "return", "continue", "break",
                                      "if", "else", "for", "while", "do",
                                      "switch", "case", "default", "sizeof", ""};

// Arithmetic, relational, logical, assignment and bitwise operators
static char operators[] = {'/', '+', '*', '-', '%', '=', '<', '>', '~', '&', ',', '!', '^', '|'};

// Special symbols used in C syntax
static char symbols[] = {'(', ')', '{', '}', '[', ']', ';', ',', ':'};

/********** state handlers **********/
pevent_t *pstate_idle_handler(FILE *fd, int ch);
pevent_t *pstate_single_line_comment_handler(FILE *fd, int ch);
pevent_t *pstate_multi_line_comment_handler(FILE *fd, int ch);
pevent_t *pstate_numeric_constant_handler(FILE *fd, int ch);
pevent_t *pstate_string_handler(FILE *fd, int ch);
pevent_t *pstate_header_file_handler(FILE *fd, int ch);
pevent_t *pstate_ascii_char_handler(FILE *fd, int ch);
pevent_t *pstate_reserve_keyword_handler(FILE *fd, int ch);
pevent_t *pstate_preprocessor_directive_handler(FILE *fd, int ch);
pevent_t *pstate_sub_preprocessor_main_handler(FILE *fd, int ch);

/********** Utility functions **********/

/* function to check if given word is reserved key word */
static int is_reserved_keyword(char *word)
{
    int idx = 0;

    /* search for data type reserved keyword */
    while (*res_kwords_data[idx])
    {
        if (strcmp(res_kwords_data[idx++], word) == 0)
            return RES_KEYWORD_DATA;
    }

    idx = 0; // reset index
    /* search for non data type reserved key word */
    while (*res_kwords_non_data[idx])
    {
        if (strcmp(res_kwords_non_data[idx++], word) == 0)
            return RES_KEYWORD_NON_DATA;
    }

    return 0; // word did not match, return false
}

/* Function to check whether a character is a symbol */
static int is_symbol(char c)
{
    int idx;
    for (idx = 0; idx < SIZE_OF_SYMBOLS; idx++)
    {
        if (symbols[idx] == c)
            return 1; // Symbol found
    }

    return 0; // Symbol not found
}

/* function to check operator */
static int is_operator(char c)
{
    int idx;
    for (idx = 0; idx < SIZE_OF_OPERATORS; idx++)
    {
        if (operators[idx] == c)
            return 1; // Operator found
    }

    return 0; // Operator not found
}

/* to set parser event */
static void set_parser_event(pstate_e s, pevent_e e)
{
    pevent_data.data[event_data_idx] = '\0'; // Terminate the collected data
    pevent_data.length = event_data_idx;     // Store the event data length

    event_data_idx = 0; // Reset buffer index for next event
    state = s;          // Update parser state

    pevent_data.type = e; // Set the generated event type
}

/************ Event functions **********/

/* This function parses the source file and generate
 * event based on parsed characters and string
 */
pevent_t *get_parser_event(FILE *fd)
{
    int ch, pre_ch;
    pevent_t *evptr = NULL;

    /* Read characters from the source file until EOF */
    while ((ch = fgetc(fd)) != EOF)
    {
#ifdef DEBUG
        //	putchar(ch);
#endif

        /* Call the respective handler based on the current parser state */
        switch (state)
        {
        case PSTATE_IDLE:
            if ((evptr = pstate_idle_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_SINGLE_LINE_COMMENT:
            if ((evptr = pstate_single_line_comment_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_MULTI_LINE_COMMENT:
            if ((evptr = pstate_multi_line_comment_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_PREPROCESSOR_DIRECTIVE:
            if ((evptr = pstate_preprocessor_directive_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_RESERVE_KEYWORD:
            if ((evptr = pstate_reserve_keyword_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_NUMERIC_CONSTANT:
            if ((evptr = pstate_numeric_constant_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_STRING:
            if ((evptr = pstate_string_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_HEADER_FILE:
            if ((evptr = pstate_header_file_handler(fd, ch)) != NULL)
                return evptr;
            break;

        case PSTATE_ASCII_CHAR:
            if ((evptr = pstate_ascii_char_handler(fd, ch)) != NULL)
                return evptr;
            break;

        default:
            printf("unknown state\n");
            state = PSTATE_IDLE;
            break;
        }
    }

    /* Set the parser state to idle and generate the EOF event */
    set_parser_event(PSTATE_IDLE, PEVENT_EOF);

    return &pevent_data; // return final event
}

/********** IDLE state Handler **********
 * Idle state handler identifies
 ****************************************/

/*
 * Function to identify different elements in the source code
 * while the parser is in the idle state.
 */
pevent_t *pstate_idle_handler(FILE *fd, int ch)
{
    /* Check whether the current character is a symbol */
    if (is_symbol(ch))
    {
        /* Process pending regular expression data first */
        if (event_data_idx > 0)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }

        /* Store the symbol and generate a symbol event */
        pevent_data.data[event_data_idx++] = ch;
        set_parser_event(PSTATE_IDLE, PEVENT_SYMBOL);
        return &pevent_data;
    }

    int pre_ch;

    switch (ch)
    {
    case '\'':
        /* If regular data is pending, process it before the character literal */
        if (event_data_idx)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        else
        {
            /* Switch to character literal state */
            state = PSTATE_ASCII_CHAR;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    case '/':
        pre_ch = ch;

        /* Check whether the current character starts a comment */
        if ((ch = fgetc(fd)) == '*') // multi line comment
        {
            if (event_data_idx) // we have regular exp in buffer first process that
            {
                fseek(fd, -2L, SEEK_CUR); // unget chars
                set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
                return &pevent_data;
            }
            else // multi line comment begin
            {
#ifdef DEBUG
                printf("Multi line comment Begin : /*\n");
#endif
                state = PSTATE_MULTI_LINE_COMMENT;
                pevent_data.data[event_data_idx++] = pre_ch;
                pevent_data.data[event_data_idx++] = ch;
            }
        }
        else if (ch == '/') // single line comment
        {
            if (event_data_idx) // we have regular exp in buffer first process that
            {
                fseek(fd, -2L, SEEK_CUR); // unget chars
                set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
                return &pevent_data;
            }
            else // single line comment begin
            {
#ifdef DEBUG
                printf("Single line comment Begin : //\n");
#endif
                state = PSTATE_SINGLE_LINE_COMMENT;
                pevent_data.data[event_data_idx++] = pre_ch;
                pevent_data.data[event_data_idx++] = ch;
            }
        }
        else // it is regular exp
        {
            /* Store '/' and the character read after it */
            pevent_data.data[event_data_idx++] = pre_ch;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    case '#':
        /* Process pending regular data before a preprocessor directive */
        if (event_data_idx)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        else
        {
#ifdef DEBUG
            // printf("preprocessor directive begin");
#endif
            /* Switch to preprocessor directive state */
            state = PSTATE_PREPROCESSOR_DIRECTIVE;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    case '"':
        /* Process pending regular data before starting a string */
        if (event_data_idx)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        else
        {
            /* Switch to string state */
            state = PSTATE_STRING;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    case '0' ... '9': // detect numeric constant
        /* Process pending regular data before starting a numeric constant */
        if (event_data_idx)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        else
        {
            /* Switch to numeric constant state */
            state = PSTATE_NUMERIC_CONSTANT;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    case 'a' ... 'z': // could be reserved key word
        /* Process pending regular data before starting a keyword */
        if (event_data_idx)
        {
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        else
        {
            /* Switch to reserved keyword state */
            state = PSTATE_RESERVE_KEYWORD;
            pevent_data.data[event_data_idx++] = ch;
        }
        break;

    default: // Assuming common text starts by default.
        /* Store characters that do not require a separate parser state */
        pevent_data.data[event_data_idx++] = ch;
        break;
    }

    return NULL;
}

/*
 * Function to handle preprocessor directives based on the current sub-state.
 */
pevent_t *pstate_preprocessor_directive_handler(FILE *fd, int ch)
{
    int tch;

    switch (state_sub)
    {
    case PSTATE_SUB_PREPROCESSOR_MAIN:
        /* Handle the main part of the preprocessor directive */
        return pstate_sub_preprocessor_main_handler(fd, ch);

    case PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD:
        /* Handle reserved keywords inside the preprocessor directive */
        return pstate_reserve_keyword_handler(fd, ch);

    case PSTATE_SUB_PREPROCESSOR_ASCII_CHAR:
        /* Handle character literals inside the preprocessor directive */
        return pstate_ascii_char_handler(fd, ch);

    default:
        /* Handle an unknown preprocessor sub-state */
        printf("unknown state\n");
        state = PSTATE_IDLE;
    }

    return NULL;
}

/*
 * Function to handle the main part of a preprocessor directive.
 * Identifies header files, keywords, spaces and the end of the directive.
 */
pevent_t *pstate_sub_preprocessor_main_handler(FILE *fd, int ch)
{
    /* Tracks whether the current character is at the beginning of a word */
    static int space = 1;

    switch (ch)
    {
    case ' ':
        /* Store spaces within the preprocessor directive */
        space = 0;
        pevent_data.data[event_data_idx++] = ch;
        break;

    case '<':
        /* Switch to header file state for system header files */
        space = 1;
        set_parser_event(PSTATE_HEADER_FILE, PEVENT_PREPROCESSOR_DIRECTIVE);
        return &pevent_data;

    case '"':
        /* Switch to header file state for user-defined header files */
        space = 1;
        fseek(fd, -1L, SEEK_CUR);
        set_parser_event(PSTATE_HEADER_FILE, PEVENT_PREPROCESSOR_DIRECTIVE);
        pevent_data.property = USER_HEADER_FILE;
        return &pevent_data;

    case '\n':
        /* End the preprocessor directive at the newline */
        set_parser_event(PSTATE_IDLE, PEVENT_PREPROCESSOR_DIRECTIVE);
        pevent_data.property = USER_HEADER_FILE;
        return &pevent_data;

    case 'a' ... 'z':
    case 'A' ... 'Z':
        /* Collect characters when starting a new word */
        if (space)
        {
            pevent_data.data[event_data_idx++] = ch;
            return NULL;
        }

        /* End the current directive event before processing the next word */
        space = 1;
        fseek(fd, -1L, SEEK_CUR);
        set_parser_event(PSTATE_IDLE, PEVENT_PREPROCESSOR_DIRECTIVE);
        return &pevent_data;

    default:
        /* Store all other characters in the directive */
        pevent_data.data[event_data_idx++] = ch;
        break;
    }

    return NULL;
}

// Function to handle the header file name
pevent_t *pstate_header_file_handler(FILE *fd, int ch)
{
    switch (ch)
    {
    case '>':
        // End the system header file name
        set_parser_event(PSTATE_IDLE, PEVENT_HEADER_FILE);
        return &pevent_data;

    case '"':
        // Reprocess the closing quote
        fseek(fd, -1L, SEEK_CUR);
        set_parser_event(PSTATE_IDLE, PEVENT_HEADER_FILE);
        return &pevent_data;

    default:
        // Store header file name characters
        pevent_data.data[event_data_idx++] = ch;
        break;
    }

    return NULL;
}

// Function to collect a word and identify whether it is a reserved keyword
pevent_t *pstate_reserve_keyword_handler(FILE *fd, int ch)
{
    int idx = 0;

    switch (ch)
    {
    case 'a' ... 'z':
    case 'A' ... 'Z':
    case '0' ... '9':
    case '_':
        // Store characters while space is available in the buffer
        if (event_data_idx < sizeof(pevent_data.data) - 1)
        {
            pevent_data.data[event_data_idx++] = ch;
        }
        else
        {
            // Reprocess the current character after ending the buffer
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
            return &pevent_data;
        }
        break;

    default:
        // Terminate the collected word and check for a reserved keyword
        pevent_data.data[event_data_idx] = '\0';
        idx = is_reserved_keyword(pevent_data.data);

        // Reprocess the character that ended the word
        fseek(fd, -1L, SEEK_CUR);

        if (idx)
        {
            // Generate a reserved keyword event
            set_parser_event(PSTATE_IDLE, PEVENT_RESERVE_KEYWORD);
            pevent_data.property = idx;
        }
        else
        {
            // Generate a regular expression event for non-keywords
            set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
        }

        return &pevent_data;
    }

    return NULL;
}

// Function to collect digits and decimal points of a numeric constant
pevent_t *pstate_numeric_constant_handler(FILE *fd, int ch)
{
    switch (ch)
    {
    case '0' ... '9':
    case '.':
        // Store digits and decimal point while buffer space is available
        if (event_data_idx < sizeof(pevent_data.data) - 1)
        {
            pevent_data.data[event_data_idx++] = ch;
        }
        else
        {
            // Reprocess the current character after ending the buffer
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT);
            return &pevent_data;
        }
        break;

    default:
        // Reprocess the character that ended the numeric constant
        fseek(fd, -1L, SEEK_CUR);
        set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT);
        return &pevent_data;
    }

    return NULL;
}

pevent_t *pstate_string_handler(FILE *fd, int ch)
{
    static int escape_pending = 0;
    if (escape_pending)
    {
        pevent_data.data[event_data_idx++] = ch;
        escape_pending = 0;
        set_parser_event(PSTATE_STRING, PEVENT_ESCAPE_SEQUENCE);
        return &pevent_data;
    }
    switch (ch)
    {
    case '"':
        pevent_data.data[event_data_idx++] = ch;
        set_parser_event(PSTATE_IDLE, PEVENT_STRING);
        return &pevent_data;

    case '\\':
    if (event_data_idx > 1)
    {
        fseek(fd, -1L, SEEK_CUR);
        set_parser_event(PSTATE_STRING, PEVENT_STRING);
        return &pevent_data;
    }

    pevent_data.data[event_data_idx++] = ch;
    escape_pending = 1;
    break;

    default:
        if (event_data_idx < sizeof(pevent_data.data) - 1)
        {
            pevent_data.data[event_data_idx++] = ch;
        }
        break;
    }
    return NULL;
}

pevent_t *pstate_single_line_comment_handler(FILE *fd, int ch)
{
    int pre_ch;
    switch (ch)
    {
    case '\n': /* single line comment ends here */
#ifdef DEBUG
        printf("\nSingle line comment end\n");
#endif
        pre_ch = ch;
        pevent_data.data[event_data_idx++] = ch;
        set_parser_event(PSTATE_IDLE, PEVENT_SINGLE_LINE_COMMENT);
        return &pevent_data;
    default: // collect single line comment chars
        pevent_data.data[event_data_idx++] = ch;
        break;
    }

    return NULL;
}
pevent_t *pstate_multi_line_comment_handler(FILE *fd, int ch)
{
    int pre_ch;
    switch (ch)
    {
    case '*': /* comment might end here */
        pre_ch = ch;
        pevent_data.data[event_data_idx++] = ch;
        if ((ch = fgetc(fd)) == '/')
        {
#ifdef DEBUG
            printf("\nMulti line comment End : */\n");
#endif
            pre_ch = ch;
            pevent_data.data[event_data_idx++] = ch;
            set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
            return &pevent_data;
        }
        else // multi line comment string still continued
        {
            pevent_data.data[event_data_idx++] = ch;
        }
        break;
    case '/':
        /* go back by two steps and read previous char */
        fseek(fd, -2L, SEEK_CUR); // move two steps back
        pre_ch = fgetc(fd);       // read a char
        fgetc(fd);                // to come back to current offset

        pevent_data.data[event_data_idx++] = ch;
        if (pre_ch == '*')
        {
            set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
            return &pevent_data;
        }
        break;
    default: // collect multi-line comment chars
        pevent_data.data[event_data_idx++] = ch;
        break;
    }

    return NULL;
}

// Function to collect character literals until the closing single quote
pevent_t *pstate_ascii_char_handler(FILE *fd, int ch)
{
    switch (ch)
    {
    case '\'':
        // Store the closing quote and generate a character event
        pevent_data.data[event_data_idx++] = ch;
        set_parser_event(PSTATE_IDLE, PEVENT_ASCII_CHAR);
        return &pevent_data;

    default:
        // Store characters inside the character literal
        if (event_data_idx < sizeof(pevent_data.data) - 1)
        {
            pevent_data.data[event_data_idx++] = ch;
        }
        break;
    }

    return NULL;
}

/**** End of file ****/
