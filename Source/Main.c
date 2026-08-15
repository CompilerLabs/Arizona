// anvil
#include "Dust.h"

// c
#include <stdio.h>

// print context
void MAIN__print__context(DUST__context* context) {
    BASIC__U64 cell_index;
    BASIC__U64 row_items;

    // setup variables
    cell_index = 0;

    // print program size
    printf("Program Size: [ %lu ]\n", ((BASIC__U64)(*context).cells[DUST__rt__program_end_address] - (BASIC__U64)(*context).cells[DUST__rt__program_start_address]));

    // print cells section header
    printf("Cells:\n");

    // print rows
    while (cell_index < DUST__rt__TOTAL_COUNT) {
        // set row items
        row_items = 0;

        // print padding
        printf("\t%lu: [", (BASIC__U64)cell_index);

        // print columns
        while (cell_index < DUST__rt__TOTAL_COUNT && row_items < 8) {
            // print cell value
            printf(" %lu", (BASIC__U64)(*context).cells[cell_index]);

            // next
            cell_index++;
            row_items++;
        }

        // print padding
        printf(" ]\n");
    }

    // print final padding
    printf("----------\n");

    return;
}

// entry point
int main(int argc, char** argv) {
    BASIC__List files;
    BASIC__BT debug_mode = BASIC__BT__False;
    BASIC__U64 current_argument = 1;
    COMPILER__error error;

    // init error
    error = COMPILER__create_null__error();

    // open files list
    files = COMPILER__open__list_with_error(sizeof(BASIC__Buffer) * 32, &error);
    if (COMPILER__check__error_occured(&error)) {
        printf("Error, could not open files list.\n");

        return 1;
    }

    // check if there are enough arguments
    if (argc > 1) {
        // check for debug mode
        if (BASIC__Calculate__BufferContentsEqual(BASIC__Open__BufferFromString((BASIC__U8*)"--debug", BASIC__BT__False, BASIC__BT__False), BASIC__Open__BufferFromString((BASIC__U8*)argv[current_argument], BASIC__BT__False, BASIC__BT__False))) {
            // enable debug mode
            debug_mode = BASIC__BT__True;

            // skip to next input
            current_argument++;
        }

        // load files
        while (current_argument < (BASIC__U64)argc) {
            // get file
            BASIC__Buffer file = BASIC__Move__FileToBuffer(BASIC__Open__BufferFromString((BASIC__U8*)argv[current_argument], BASIC__BT__False, BASIC__BT__True));

            // check for blank file
            if (BASIC__Check__EmptyBuffer(file)) {
                // file could no be opened
                printf("Error, file \"%s\" could not be opened.\n", (char*)BASIC__Open__BufferFromString((BASIC__U8*)argv[current_argument], BASIC__BT__False, BASIC__BT__True).start);

                goto clean_up;
            }

            // add file
            COMPILER__append__buffer_with_error(&files, file, &error);
            if (COMPILER__check__error_occured(&error) == BASIC__BT__True) {
                printf("Error, could not add buffer to inputs list.");

                goto clean_up;
            }

            // next argument
            current_argument++;
        }

        // if files were passed
        if (BASIC__Check__CurrentWithinRange(BASIC__Calculate__CurrentFromListFilledIndex(&files)) == BASIC__BT__True) {
            // setup output
            BASIC__Buffer program = BASIC__CreateNull__Buffer();
            BASIC__Buffer debug_information = BASIC__CreateNull__Buffer();

            // run compiler
            COMPILER__compile__files(BASIC__Calculate__ListCurrentBuffer(&files), BASIC__BT__True, BASIC__BT__True, debug_mode, BASIC__BT__True, &program, &debug_information, &error);

            // if error
            if (COMPILER__check__error_occured(&error)) {
                // setup json error
                BASIC__BT json_error_occured = BASIC__BT__False;

                // get message
                BASIC__Buffer error_json = COMPILER__serialize__error_json(error, &json_error_occured);
                if (json_error_occured) {
                    printf("Failed to serialize json error, oops.\n");

                    goto clean_up;
                }

                // print error
                fflush(stdout);
                BASIC__Print__Buffer(error_json);

                // deallocate error message
                BASIC__Close__Buffer(error_json);
            // no error occured, run code
            } else {
                BASIC__BT memory_error_occured = BASIC__BT__False;

                // setup allocations
                DUST__allocations allocations = DUST__open__allocations(&memory_error_occured);
                if (memory_error_occured) {
                    printf("Internal Error: Program built successfully, but allocations failed to open.\n");

                    goto close_debug_information;
                }

                // add allocations
                DUST__remember__allocation(&allocations, program, &memory_error_occured);
                if (memory_error_occured) {
                    printf("Internal Error: Program built successfully, but program allocations failed to append.\n");

                    goto close_debug_information;
                }
                DUST__remember__allocation(&allocations, debug_information, &memory_error_occured);
                if (memory_error_occured) {
                    printf("Internal Error: Program built successfully, but debug allocations failed to append.\n");

                    goto close_allocations;
                }

                // setup context
                BASIC__Buffer context_buffer = BASIC__Open__Buffer(sizeof(DUST__context));
                *(DUST__context*)context_buffer.start = DUST__setup__context(program);
                DUST__remember__allocation(&allocations, context_buffer, &memory_error_occured);
                if (memory_error_occured) {
                    printf("Internal Error: Program built successfully, but allocations failed to append.\n");
                
                    goto close_context;
                }

                // print debug
                if (debug_mode == BASIC__BT__True) {
                    // print error json
                    BASIC__Print__Buffer(debug_information);
                
                    // print header
                    printf("Running program...\n------------------\n");
                }

                // run code
                DUST__run__context(&allocations, (DUST__context*)context_buffer.start, DUST__define__run_forever);

                // print debug
                if (debug_mode == BASIC__BT__True) {
                    printf("\n");
                }

                // close program
                BASIC__Close__Buffer(program);

                // close context
                close_context:
                BASIC__Close__Buffer(context_buffer);

                // close allocations
                close_allocations:
                DUST__close__allocations(&allocations);
            }

            // close debug information
            close_debug_information:
            BASIC__Close__Buffer(debug_information);
        // if no files
        } else {
            printf("Error, no file paths were passed.\n");
        }

        // clean up
        clean_up:
        if (error.occured == BASIC__BT__True) {
            COMPILER__close__error(error);
        }
        BASIC__Current current_file = BASIC__Calculate__CurrentFromListFilledIndex(&files);
        while (BASIC__Check__CurrentWithinRange(current_file)) {
            BASIC__Close__Buffer(*(BASIC__Buffer*)current_file.start);
            current_file.start += sizeof(BASIC__Buffer);
        }
        BASIC__Close__List(files);
    // not enough args
    } else {
        printf("Error, no arguments were passed.\n");

        return 1;
    }

    // exit
    return 0;
}
