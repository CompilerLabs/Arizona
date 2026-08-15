#ifndef ARIZONA__compiler__lexer
#define ARIZONA__compiler__lexer

/* Include */
#include "CompilerSpecifications.h"

/* Lexer */
// lexing types
typedef BASIC__U8 COMPILER__lexling_type;
typedef BASIC__Address COMPILER__lexling_address;
typedef COMPILER__lexling_address COMPILER__lexling_start;
typedef COMPILER__lexling_address COMPILER__lexling_end;
typedef BASIC__U64 COMPILER__lexling_index;
typedef COMPILER__lexling_index COMPILER__lexling_count;
typedef BASIC__U64 COMPILER__lexling_depth; // used for comments and strings

// lexling types
typedef enum COMPILER__lt {
    COMPILER__lt__invalid,
    COMPILER__lt__left_parenthesis,
    COMPILER__lt__right_parenthesis,
    COMPILER__lt__left_curly_bracket,
    COMPILER__lt__right_curly_bracket,
    COMPILER__lt__name,
    COMPILER__lt__colon,
    COMPILER__lt__comma,
    COMPILER__lt__at,
    COMPILER__lt__equals,
    COMPILER__lt__exclamation_point,
    COMPILER__lt__hashtag,
    COMPILER__lt__string_literal,
    COMPILER__lt__end_of_file,
    COMPILER__lt__end_of_files,
    COMPILER__lt__COUNT,
} COMPILER__lt;

// lexling type
typedef struct COMPILER__lexling {
    COMPILER__lexling_type type;
    BASIC__Buffer value;
    COMPILER__character_location location;
} COMPILER__lexling;

// create custom lexling
COMPILER__lexling COMPILER__create__lexling(COMPILER__lexling_type type, BASIC__Buffer value, COMPILER__character_location location) {
    COMPILER__lexling output;

    // setup output
    output.type = type;
    output.value = value;
    output.location = location;

    return output;
}

// create null lexling
COMPILER__lexling COMPILER__create_null__lexling() {
    // return empty
    return COMPILER__create__lexling(COMPILER__lt__invalid, BASIC__CreateNull__Buffer(), COMPILER__create_null__character_location());
}

// open lexling from string
COMPILER__lexling COMPILER__open__lexling_from_string(const char* string, COMPILER__lexling_type type, COMPILER__character_location location) {
    COMPILER__lexling output = COMPILER__create_null__lexling();

    // setup value
    output.value = BASIC__Open__BufferFromString((BASIC__U8*)string, BASIC__BT__False, BASIC__BT__False);

    // setup type
    output.type = type;

    // setup location
    output.location = location;

    return output;
}

// lexlings
typedef struct COMPILER__lexlings {
    BASIC__CountedList data;
} COMPILER__lexlings;

// create custom lexlings
COMPILER__lexlings COMPILER__create__lexlings(BASIC__CountedList list) {
    COMPILER__lexlings output;

    // setup output
    output.data = list;

    return output;
}

// create null lexlings
COMPILER__lexlings COMPILER__create_null__lexlings() {
    // return empty
    return COMPILER__create__lexlings(BASIC__CreateNull__CountedList());
}

// close lexlings
void COMPILER__close__lexlings(COMPILER__lexlings lexlings) {
    // close buffer
    BASIC__Close__CountedList(lexlings.data);

    return;
}

// append a lexling to the list
void COMPILER__append__lexling(BASIC__List* list, COMPILER__lexling lexling, COMPILER__error* error) {
    // request space
    BASIC__List__Request__Space(list, sizeof(COMPILER__lexling), &(*error).memory_error_occured);

    // append data
    (*(COMPILER__lexling*)BASIC__Calculate__ListCurrentAddress(list)) = lexling;

    // increase fill
    (*list).filled_index += sizeof(COMPILER__lexling);

    return;
}

// get lexling by index
COMPILER__lexling COMPILER__get__lexling_by_index(BASIC__CountedList lexlings, COMPILER__lexling_index index) {
    return ((COMPILER__lexling*)lexlings.list.buffer.start)[index];
}

// append a lexlings to the list
void COMPILER__append__lexlings(BASIC__List* list, COMPILER__lexlings lexlings, COMPILER__error* error) {
    // request space
    BASIC__List__Request__Space(list, sizeof(COMPILER__lexlings), &(*error).memory_error_occured);

    // append data
    (*(COMPILER__lexlings*)BASIC__Calculate__ListCurrentAddress(list)) = lexlings;

    // increase fill
    (*list).filled_index += sizeof(COMPILER__lexlings);

    return;
}

// read a lexling from an address
COMPILER__lexling COMPILER__read__lexling_from_current(BASIC__Current current) {
    // return struct
    return *(COMPILER__lexling*)current.start;
}

// check one character
BASIC__BT COMPILER__calculate__valid_character_range(BASIC__Current current, BASIC__Character start, BASIC__Character end) {
    // perform calculation
    return (BASIC__BT)((*(BASIC__Character*)(current.start) >= start) && (*(BASIC__Character*)(current.start) <= end));
}

// check one character for a name character
BASIC__BT COMPILER__calculate__valid_name_character(BASIC__Current current) {
    return (COMPILER__calculate__valid_character_range(current, 'a', 'z') || COMPILER__calculate__valid_character_range(current, 'A', 'Z') || COMPILER__calculate__valid_character_range(current, '0', '9') || COMPILER__calculate__valid_character_range(current, '_', '_') || COMPILER__calculate__valid_character_range(current, '.', '.'));
}

// calculate character index
BASIC__CharacterIndex COMPILER__calculate__character_index(BASIC__Buffer main_buffer, BASIC__Buffer current) {
    return (BASIC__CharacterIndex)(current.start - main_buffer.start);
}

void COMPILER__compile__lex_one_buffer(COMPILER__lexlings* lexlings, BASIC__Buffer user_code, BASIC__FileIndex file_index, COMPILER__error* error) {
    COMPILER__lexling_start temp_start;
    COMPILER__lexling_end temp_end;

    // setup metadata
    BASIC__LineNumber current_line_number = 1;

    // setup current character
    BASIC__Current current = user_code;

    // lex program
    while (BASIC__Check__CurrentWithinRange(current)) {
        // skip comments and whitespace
        while (BASIC__Check__CurrentWithinRange(current) && (COMPILER__calculate__valid_character_range(current, 0, 32) || COMPILER__calculate__valid_character_range(current, '[', '['))) {
            // skip whitespace
            while (BASIC__Check__CurrentWithinRange(current) && COMPILER__calculate__valid_character_range(current, 0, 32)) {
                // check for new line
                if (COMPILER__calculate__valid_character_range(current, '\n', '\n') || COMPILER__calculate__valid_character_range(current, '\r', '\r')) {
                    // next line
                    current_line_number++;
                }

                // next character
                current.start += sizeof(BASIC__Character);
            }

            // skip comments
            if (BASIC__Check__CurrentWithinRange(current) && COMPILER__calculate__valid_character_range(current, '[', '[')) {
                COMPILER__lexling_depth depth = 1;

                // next character
                current.start += sizeof(BASIC__Character);

                // skip past characters
                while (BASIC__Check__CurrentWithinRange(current) && depth > 0) {
                    // check for new line
                    if (COMPILER__calculate__valid_character_range(current, '\n', '\n') || COMPILER__calculate__valid_character_range(current, '\r', '\r')) {
                        // next line
                        current_line_number++;
                    }
                    // check for opening comment
                    if (COMPILER__calculate__valid_character_range(current, '[', '[')) {
                        // increase depth
                        depth++;
                    }
                    // check for closing comment
                    if (COMPILER__calculate__valid_character_range(current, ']', ']')) {
                        // decrease depth
                        depth--;
                    }

                    // next character
                    current.start += sizeof(BASIC__Character);
                }

                // check for unfinished comment
                if (depth > 0) {
                    // set error
                    *error = COMPILER__open__error("Lexing Error: Comment ended with end of file instead of proper closing.", COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current)));

                    goto quit;
                }
            }
        }

        // check for out of range
        if (BASIC__Check__CurrentWithinRange(current) == BASIC__BT__False) {
            break;
        }

        // check for lexlings
        if (COMPILER__calculate__valid_character_range(current, '(', '(')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__left_parenthesis, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, ')', ')')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__right_parenthesis, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '{', '{')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__left_curly_bracket, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '}', '}')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__right_curly_bracket, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_name_character(current)) {
            // get lexling start and setup temp end
            temp_start = current.start;
            temp_end = temp_start - 1;

            // get lexling size
            while (BASIC__Check__CurrentWithinRange(current) && COMPILER__calculate__valid_name_character(current)) {
                // next character
                current.start += sizeof(BASIC__Character);
                temp_end += sizeof(BASIC__Character);
            }

            // record lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__name, BASIC__Create__Buffer(temp_start, temp_end), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, BASIC__Create__Buffer(temp_start, temp_end)))), error);
            (*lexlings).data.count++;
        } else if (COMPILER__calculate__valid_character_range(current, ':', ':')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__colon, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, ',', ',')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__comma, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '@', '@')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__at, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '=', '=')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__equals, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '!', '!')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__exclamation_point, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '#', '#')) {
            // add lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__hashtag, BASIC__Create__Buffer(current.start, current.start), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        } else if (COMPILER__calculate__valid_character_range(current, '"', '"')) {
            BASIC__Buffer data;

            // get string start
            data.start = current.start;

            // advance current
            current.start += sizeof(BASIC__Character);

            // search for string end
            while (BASIC__Check__CurrentWithinRange(current) && COMPILER__calculate__valid_character_range(current, '\"', '\"') == BASIC__BT__False) {
                // next character
                current.start += sizeof(BASIC__Character);
            }

            // check for end of file
            if (BASIC__Check__CurrentWithinRange(current) == BASIC__BT__False) {
                // string ended abruptly
                *error = COMPILER__open__error("Lexical Error: String ended at the end of a file and not with a (\").", COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current)));

                goto quit;
            }

            // finish string data
            data.end = current.start;

            // append lexling
            COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__string_literal, data, COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, data))), error);
            (*lexlings).data.count++;

            // next character
            current.start += sizeof(BASIC__Character);
        // no lexling found
        } else {
            // open error
            *error = COMPILER__open__error("Lexical Error: Invalid character.", COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current)));

            // quit
            goto quit;
        }

        // check for error
        if (COMPILER__check__error_occured(error)) {
            // return lexlings as they are
            goto quit;
        }
    }

    // append eof lexling
    COMPILER__append__lexling(&(*lexlings).data.list, COMPILER__create__lexling(COMPILER__lt__end_of_file, BASIC__Open__BufferFromString((BASIC__U8*)"[EOF]", BASIC__BT__False, BASIC__BT__False), COMPILER__create__character_location(file_index, current_line_number, COMPILER__calculate__character_index(user_code, current))), error);

    // quit
    quit:

    return;
}

// lex a program
COMPILER__lexlings COMPILER__compile__lex(BASIC__Buffer included_files, BASIC__BT include_standard_files, BASIC__Buffer user_codes, COMPILER__error* error) {
    COMPILER__lexlings output;
    BASIC__Current current_file;
    BASIC__FileIndex file_index;

    // setup output
    output.data = COMPILER__open__counted_list_with_error(sizeof(COMPILER__lexling) * 2048, error);

    // check for error
    if (COMPILER__check__error_occured(error)) {
        // return empty
        return COMPILER__create_null__lexlings();
    }

    // setup file index
    file_index = 0;

    // if standard files are included
    if (include_standard_files == BASIC__BT__True) {
        // lex those files
        // setup current
        current_file = included_files;

        // lex each file
        while (BASIC__Check__CurrentWithinRange(current_file)) {
            // setup buffer
            BASIC__Buffer included_code = *(BASIC__Buffer*)current_file.start;

            // lex buffer
            COMPILER__compile__lex_one_buffer(&output, included_code, -1, error);
            if (COMPILER__check__error_occured(error)) {
                goto quit;
            }

            // next lexling buffer
            current_file.start += sizeof(BASIC__Buffer);
        }
    }

    // setup current
    current_file = user_codes;

    // for each file made by the user
    while (BASIC__Check__CurrentWithinRange(current_file)) {
        // setup user code
        BASIC__Buffer user_code = *(BASIC__Buffer*)current_file.start;

        // lex buffer
        COMPILER__compile__lex_one_buffer(&output, user_code, file_index, error);
        if (COMPILER__check__error_occured(error)) {
            goto quit;
        }

        // next lexling buffer
        current_file.start += sizeof(BASIC__Buffer);
        file_index++;
    }

    // quit
    quit:

    // append eofs lexling
    COMPILER__append__lexling(&output.data.list, COMPILER__create__lexling(COMPILER__lt__end_of_files, BASIC__Open__BufferFromString((BASIC__U8*)"[EOFS]", BASIC__BT__False, BASIC__BT__False), COMPILER__create__character_location(file_index, -1, -1)), error);

    return output;
}

// print lexlings
void COMPILER__debug__print_lexlings(COMPILER__lexlings lexlings) {
    BASIC__Current current;
    COMPILER__lexling temp;

    // setup current
    current = lexlings.data.list.buffer;

    // print header
    printf("Lexlings:\n");

    // print each lexling
    while (current.start < lexlings.data.list.buffer.start + lexlings.data.list.filled_index) {
        // get lexling
        temp = COMPILER__read__lexling_from_current(current);

        // next lexling
        current.start += sizeof(COMPILER__lexling);

        // print lexling type
        BASIC__Print__Tabs(1);
        printf("%lu [ %lu, %lu ] [ file_index: %lu, line_number: %lu, character_index: %lu ] : ", (BASIC__U64)temp.type, (BASIC__U64)temp.value.start, (BASIC__U64)temp.value.end, temp.location.file_index, (BASIC__U64)temp.location.line_number, (BASIC__U64)temp.location.character_index);
        fflush(stdout);

        // print lexling string
        BASIC__Print__Buffer(temp.value);

        // print new line
        printf("\n");
    }

    return;
}

#endif
