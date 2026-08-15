#ifndef DRAGON__Compiler
#define DRAGON__Compiler

/* Include */
// compiler subparts
#include "Lexer.h"
#include "Parser.h"
#include "Accounter.h"
#include "Generator.h"
#include "Standard.h"

/* Compilation Unit */
// one compiled object across multiple stages
typedef struct COMPILER__compilation_unit {
    BASIC__Buffer user_codes;
    BASIC__List standard_files;
    COMPILER__lexlings lexlings;
    COMPILER__parsling_program parslings;
    COMPILER__accountling_program accountlings;
    COMPILER__pst stages_completed;
} COMPILER__compilation_unit;

// close a compilation unit
void COMPILER__close__compilation_unit(COMPILER__compilation_unit unit, COMPILER__error* error) {
    // check for standard include files
    if (BASIC__Check__EmptyList(unit.standard_files) == BASIC__BT__False) {
        // close list
        BASIC__Close__List(unit.standard_files);
    }

    // close lexling buffer
    if (unit.stages_completed > COMPILER__pst__invalid) {
        COMPILER__close__lexlings(unit.lexlings);
    }

    // close parsling buffer
    if (unit.stages_completed > COMPILER__pst__lexing) {
        COMPILER__close__parsling_program(unit.parslings);
    }

    // close accountling data
    if (unit.stages_completed > COMPILER__pst__parsing) {
        COMPILER__close__accountling_program(unit.accountlings, error);
    }

    return;
}

/* Generate Debug */
// append a string
void COMPILER__generate__debug_information__string(BASIC__List* json, char* string_data, COMPILER__error* error) {
    // append string
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)string_data, BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);

    return;
}

// append tab depth
void COMPILER__generate__debug_information__tabs(BASIC__List* json, BASIC__TabCount tab_depth, COMPILER__error* error) {
    // append tabs
    for (BASIC__TabCount index = 0; index < tab_depth; index++) {
        // append tab
        COMPILER__generate__debug_information__string(json, "\t", error);
        if (COMPILER__check__error_occured(error)) {
            return;
        }
    }

    return;
}

// write string to list
void COMPILER__generate__debug_information__buffer_as_string(BASIC__List* json, BASIC__Buffer string_data, COMPILER__error* error) {
    // append starting quote
    COMPILER__generate__debug_information__string(json, "\"", error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // append string data quote
    BASIC__List__Append__BufferData(json, string_data, &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        return;
    }
    
    // append ending quote
    COMPILER__generate__debug_information__string(json, "\"", error);

    return;
}

// write a value as an integer to a list
void COMPILER__generate__debug_information__integer_literal(BASIC__List* json, BASIC__U64 value, COMPILER__error* error) {
    // generate the integer
    BASIC__Buffer string_value = BASIC__Cast__IntegerToUnsignedBase10(value);

    // write value
    BASIC__List__Append__BufferData(json, string_value, &(*error).memory_error_occured);

    // deallocate string
    BASIC__Close__Buffer(string_value);

    return;
}

// generate and write variable header to list
void COMPILER__generate__debug_information__json_variable_header(BASIC__List* json, BASIC__Buffer variable_name, COMPILER__error* error) {
    // print string
    COMPILER__generate__debug_information__buffer_as_string(json, variable_name, error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // print colon
    COMPILER__generate__debug_information__string(json, ": ", error);

    return;
}

// generate an integer value with a variable header
void COMPILER__generate__debug_information__integer_variable(BASIC__List* json, const char* variable_name, BASIC__U64 value, COMPILER__error* error) {
    // append header
    COMPILER__generate__debug_information__json_variable_header(json, BASIC__Open__BufferFromString((BASIC__U8*)variable_name, BASIC__BT__False, BASIC__BT__False), error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // append value
    COMPILER__generate__debug_information__integer_literal(json, value, error);

    return;
}

// generate one lexling's debug information
void COMPILER__generate__debug_information__lexling(BASIC__List* json, COMPILER__lexling lexling, BASIC__BT is_last, BASIC__TabCount tabs, COMPILER__error* error) {
    // print tabs
    COMPILER__generate__debug_information__tabs(json, tabs, error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // print lexling
    // print opener
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)"{ ", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // setup separator
    BASIC__Buffer separator = BASIC__Open__BufferFromString((BASIC__U8*)", ", BASIC__BT__False, BASIC__BT__False);

    // print values & separators
    COMPILER__generate__debug_information__integer_variable(json, "type", (BASIC__U64)lexling.type, error);
    BASIC__List__Append__BufferData(json, separator, &(*error).memory_error_occured);
    COMPILER__generate__debug_information__integer_variable(json, "value.start", (BASIC__U64)lexling.value.start, error);
    BASIC__List__Append__BufferData(json, separator, &(*error).memory_error_occured);
    COMPILER__generate__debug_information__integer_variable(json, "value.end", (BASIC__U64)lexling.value.end, error);
    BASIC__List__Append__BufferData(json, separator, &(*error).memory_error_occured);
    COMPILER__generate__debug_information__integer_variable(json, "location.file_index", (BASIC__U64)lexling.location.file_index, error);
    BASIC__List__Append__BufferData(json, separator, &(*error).memory_error_occured);
    COMPILER__generate__debug_information__integer_variable(json, "location.line_number", (BASIC__U64)lexling.location.line_number, error);
    BASIC__List__Append__BufferData(json, separator, &(*error).memory_error_occured);
    COMPILER__generate__debug_information__integer_variable(json, "location.character_index", (BASIC__U64)lexling.location.character_index, error);

    // print close
    if (is_last == BASIC__BT__False) {
        BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)" },\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    } else {
        BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)" }\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    }

    return;
}

// generate all lexlings information
void COMPILER__generate__debug_information__lexlings(BASIC__List* json, COMPILER__lexlings lexlings, BASIC__TabCount tabs, COMPILER__error* error) {
    // print header tabs
    COMPILER__generate__debug_information__tabs(json, tabs, error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // print lexlings name
    COMPILER__generate__debug_information__buffer_as_string(json, BASIC__Open__BufferFromString((BASIC__U8*)"lexlings", BASIC__BT__False, BASIC__BT__False), error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // print value setting
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)": [\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // for each lexling
    for (COMPILER__lexling_index index = 0; index < lexlings.data.count; index++) {
        // print lexling
        COMPILER__generate__debug_information__lexling(json, COMPILER__get__lexling_by_index(lexlings.data, index), index == lexlings.data.count - 1, tabs + 1, error);
        if (COMPILER__check__error_occured(error)) {
            return;
        }
    }

    // print closer
    // print footer tabs
    COMPILER__generate__debug_information__tabs(json, tabs, error);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    // print end
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)"]\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        return;
    }

    return;
}

// serialize debug information to json
BASIC__Buffer COMPILER__generate__debug_information(COMPILER__compilation_unit unit, BASIC__TabCount tabs, COMPILER__error* error) {
    // setup list
    BASIC__List json_data = COMPILER__open__list_with_error(sizeof(BASIC__Character) * 65536, error);
    BASIC__List* json = &json_data;
    if (COMPILER__check__error_occured(error)) {
        return BASIC__CreateNull__Buffer();
    }

    // setup master opening bracket
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)"{\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        goto bufferify;
    }

    // serialize json for lexer
    COMPILER__generate__debug_information__lexlings(json, unit.lexlings, tabs + 1, error);

    // setup master closing bracket
    BASIC__List__Append__BufferData(json, BASIC__Open__BufferFromString((BASIC__U8*)"}\n", BASIC__BT__False, BASIC__BT__False), &(*error).memory_error_occured);
    if (COMPILER__check__error_occured(error)) {
        goto bufferify;
    }

    // turn list into new buffer and return
    bufferify: json = json;
    BASIC__Buffer json_buffer_temp = BASIC__Calculate__ListCurrentBuffer(json);
    BASIC__Buffer output = BASIC__Open__Buffer(BASIC__Calculate__BufferLength(json_buffer_temp));
    BASIC__Copy__Buffer(json_buffer_temp, output, &(*error).memory_error_occured);

    // deallocate old list
    BASIC__Close__List(json_data);

    // return buffer
    return output;
}

/* Compile */
// compile a program
void COMPILER__compile__files(BASIC__Buffer user_codes, BASIC__BT include_standard_files, BASIC__BT generate_kickstarter, BASIC__BT print_debug, BASIC__BT generate_debug, BASIC__Buffer* final_program, BASIC__Buffer* debug_information, COMPILER__error* error) {
    COMPILER__compilation_unit compilation_unit;

    // setup blank error
    *error = COMPILER__create_null__error();

    // check for empty buffer
    if (BASIC__Check__EmptyBuffer(user_codes)) {
        // set error
        *error = COMPILER__open__error("Compilation Error: No source files were passed.", COMPILER__create_null__character_location());

        goto quit;
    }

    // setup compilation unit
    compilation_unit.user_codes = user_codes;
    compilation_unit.stages_completed = COMPILER__pst__invalid;

    // setup preincluded files buffer
    BASIC__Buffer standard_files = BASIC__CreateNull__Buffer();

    // setup standard files
    if (include_standard_files == BASIC__BT__True) {
        // create list
        compilation_unit.standard_files = BASIC__Open__List(sizeof(BASIC__Buffer) * 16, &(*error).memory_error_occured);
        if (COMPILER__check__error_occured(error)) {
            goto quit;
        }

        // append files
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_print_df, __Source_Arizona_Standard_print_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_cast_df, __Source_Arizona_Standard_cast_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_buffer_df, __Source_Arizona_Standard_buffer_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_current_df, __Source_Arizona_Standard_current_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_list_df, __Source_Arizona_Standard_list_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_context_df, __Source_Arizona_Standard_context_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_check_df, __Source_Arizona_Standard_check_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_error_df, __Source_Arizona_Standard_error_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_json_df, __Source_Arizona_Standard_json_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_time_df, __Source_Arizona_Standard_time_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_anvil_df, __Source_Arizona_Standard_anvil_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_compile_df, __Source_Arizona_Standard_compile_df_len), &(*error).memory_error_occured);
        BASIC__List__Append__Buffer(&compilation_unit.standard_files, STANDARD__bufferify__any_file(__Source_Arizona_Standard_just_run_df, __Source_Arizona_Standard_just_run_df_len), &(*error).memory_error_occured);

        // create content buffer
        standard_files = BASIC__Calculate__ListCurrentBuffer(&compilation_unit.standard_files);
    // standard files are not included
    } else {
        compilation_unit.standard_files = BASIC__CreateNull__List();
    }

    // print compilation message
    if (print_debug) {
        printf("Compiling Files.\n");
    }

    // lex file
    compilation_unit.lexlings = COMPILER__compile__lex(standard_files, include_standard_files, compilation_unit.user_codes, error);
    compilation_unit.stages_completed = COMPILER__pst__lexing;

    // print lexlings
    if (print_debug) {
        COMPILER__debug__print_lexlings(compilation_unit.lexlings);
    }
    // check for error
    if (COMPILER__check__error_occured(error)) {
        goto quit;
    }

    // parse
    compilation_unit.parslings = COMPILER__parse__program(compilation_unit.lexlings, error);
    compilation_unit.stages_completed = COMPILER__pst__parsing;

    // print parslings
    if (print_debug) {
        COMPILER__print__parsed_program(compilation_unit.parslings);
    }
    // check for error
    if (COMPILER__check__error_occured(error)) {
        goto quit;
    }

    // account
    compilation_unit.accountlings = COMPILER__account__program(compilation_unit.parslings, error);
    compilation_unit.stages_completed = COMPILER__pst__accounting;

    // check for errors
    if (COMPILER__check__error_occured(error)) {
        goto quit;
    }

    // print accountlings
    if (print_debug) {
        COMPILER__print__accountling_program(compilation_unit.accountlings);
    }

    // inform user of code generation
    if (print_debug) {
        printf("Generating code...\n");
    }

    // generate program
    COMPILER__generate__program(final_program, compilation_unit.accountlings, generate_kickstarter, 65536, error);

    // quit label
    quit:

    // generate debug information
    if (generate_debug) {
        // setup temp error
        COMPILER__error json_generation_error = COMPILER__create_null__error();

        // generate debug json
        *debug_information = COMPILER__generate__debug_information(compilation_unit, 0, &json_generation_error);

        // if error occured with json serialization, return failure buffer
        if (COMPILER__check__error_occured(&json_generation_error)) {
            // check for allocated buffer
            if (BASIC__Check__EmptyBuffer(*debug_information) == BASIC__BT__False) {
                // close buffer
                BASIC__Close__Buffer(*debug_information);
            }

            // setup dummy string
            *debug_information = BASIC__Open__BufferFromString((BASIC__U8*)"\"message\": \"Debug information failed to serialize. Oops...\"", BASIC__BT__True, BASIC__BT__False);
        }
    // otherwise, generate blank debug info
    } else {
        // setup no information
        *debug_information = BASIC__CreateNull__Buffer();
    }

    // clean up
    // setup clean up error
    COMPILER__error closing_error = COMPILER__create_null__error();
    COMPILER__close__compilation_unit(compilation_unit, &closing_error);

    return;
}

#endif
