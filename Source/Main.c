// anvil
#include "Dust.h"

// c
#include <stdio.h>

// print context
void MAIN__print__context(DUST__context* context) {
    u64 cell_index;
    u64 row_items;

    // setup variables
    cell_index = 0;

    // print program size
    printf("Program Size: [ %lu ]\n", ((ARIZONA__u64)(*context).cells[DUST__rt__program_end_address] - (ARIZONA__u64)(*context).cells[DUST__rt__program_start_address]));

    // print cells section header
    printf("Cells:\n");

    // print rows
    while (cell_index < DUST__rt__TOTAL_COUNT) {
        // set row items
        row_items = 0;

        // print padding
        printf("\t%lu: [", (ARIZONA__u64)cell_index);

        // print columns
        while (cell_index < DUST__rt__TOTAL_COUNT && row_items < 8) {
            // print cell value
            printf(" %lu", (ARIZONA__u64)(*context).cells[cell_index]);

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
    ARIZONA__list files;
    ARIZONA__bt debug_mode = ARIZONA__bt__false;
    ARIZONA__u64 current_argument = 1;
    COMPILER__error error;

    // init error
    error = COMPILER__create_null__error();

    // open files list
    files = COMPILER__open__list_with_error(sizeof(ARIZONA__buffer) * 32, &error);
    if (COMPILER__check__error_occured(&error)) {
        printf("Error, could not open files list.\n");

        return 1;
    }

    // check if there are enough arguments
    if (argc > 1) {
        // check for debug mode
        if (ARIZONA__calculate__buffer_contents_equal(ARIZONA__open__buffer_from_string((u8*)"--debug", ARIZONA__bt__false, ARIZONA__bt__false), ARIZONA__open__buffer_from_string((u8*)argv[current_argument], ARIZONA__bt__false, ARIZONA__bt__false))) {
            // enable debug mode
            debug_mode = ARIZONA__bt__true;

            // skip to next input
            current_argument++;
        }

        // load files
        while (current_argument < (ARIZONA__u64)argc) {
            // get file
            ARIZONA__buffer file = ARIZONA__move__file_to_buffer(ARIZONA__open__buffer_from_string((u8*)argv[current_argument], ARIZONA__bt__false, ARIZONA__bt__true));

            // check for blank file
            if (ARIZONA__check__empty_buffer(file)) {
                // file could no be opened
                printf("Error, file \"%s\" could not be opened.\n", (char*)ARIZONA__open__buffer_from_string((u8*)argv[current_argument], ARIZONA__bt__false, ARIZONA__bt__true).start);

                goto clean_up;
            }

            // add file
            COMPILER__append__buffer_with_error(&files, file, &error);
            if (COMPILER__check__error_occured(&error) == ARIZONA__bt__true) {
                printf("Error, could not add buffer to inputs list.");

                goto clean_up;
            }

            // next argument
            current_argument++;
        }

        // if files were passed
        if (ARIZONA__check__current_within_range(ARIZONA__calculate__current_from_list_filled_index(&files)) == ARIZONA__bt__true) {
            // setup output
            ARIZONA__buffer program = ARIZONA__create_null__buffer();
            ARIZONA__buffer debug_information = ARIZONA__create_null__buffer();

            // run compiler
            COMPILER__compile__files(ARIZONA__calculate__list_current_buffer(&files), ARIZONA__bt__true, ARIZONA__bt__true, debug_mode, ARIZONA__bt__true, &program, &debug_information, &error);

            // if error
            if (COMPILER__check__error_occured(&error)) {
                // setup json error
                ARIZONA__bt json_error_occured = ARIZONA__bt__false;

                // get message
                ARIZONA__buffer error_json = COMPILER__serialize__error_json(error, &json_error_occured);
                if (json_error_occured) {
                    printf("Failed to serialize json error, oops.\n");

                    goto clean_up;
                }

                // print error
                fflush(stdout);
                ARIZONA__print__buffer(error_json);

                // deallocate error message
                ARIZONA__close__buffer(error_json);
            // no error occured, run code
            } else {
                ARIZONA__bt memory_error_occured = ARIZONA__bt__false;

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
                ARIZONA__buffer context_buffer = ARIZONA__open__buffer(sizeof(DUST__context));
                *(DUST__context*)context_buffer.start = DUST__setup__context(program);
                DUST__remember__allocation(&allocations, context_buffer, &memory_error_occured);
                if (memory_error_occured) {
                    printf("Internal Error: Program built successfully, but allocations failed to append.\n");
                
                    goto close_context;
                }

                // print debug
                if (debug_mode == ARIZONA__bt__true) {
                    // print error json
                    ARIZONA__print__buffer(debug_information);
                
                    // print header
                    printf("Running program...\n------------------\n");
                }

                // run code
                DUST__run__context(&allocations, (DUST__context*)context_buffer.start, DUST__define__run_forever);

                // print debug
                if (debug_mode == ARIZONA__bt__true) {
                    printf("\n");
                }

                // close program
                ARIZONA__close__buffer(program);

                // close context
                close_context:
                ARIZONA__close__buffer(context_buffer);

                // close allocations
                close_allocations:
                DUST__close__allocations(&allocations);
            }

            // close debug information
            close_debug_information:
            ARIZONA__close__buffer(debug_information);
        // if no files
        } else {
            printf("Error, no file paths were passed.\n");
        }

        // clean up
        clean_up:
        if (error.occured == ARIZONA__bt__true) {
            COMPILER__close__error(error);
        }
        ARIZONA__current current_file = ARIZONA__calculate__current_from_list_filled_index(&files);
        while (ARIZONA__check__current_within_range(current_file)) {
            ARIZONA__close__buffer(*(ARIZONA__buffer*)current_file.start);
            current_file.start += sizeof(ARIZONA__buffer);
        }
        ARIZONA__close__list(files);
    // not enough args
    } else {
        printf("Error, no arguments were passed.\n");

        return 1;
    }

    // exit
    return 0;
}
