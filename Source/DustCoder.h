#ifndef DRAGON__DustCoder
#define DRAGON__DustCoder

/* Include */
// C
#include "DustSpecifications.h"

/* Instruction Workspace */
// pass type
typedef enum DUST__pt {
    DUST__pt__get_offsets,
    DUST__pt__write_program,
    DUST__pt__COUNT,
} DUST__pt;

// offsets
typedef ARIZONA__u64 DUST__offset;

// invalid offset placeholder
#define DUST__invalid_offset -1

// instruction creation container
typedef struct DUST__workspace {
    DUST__pt pass;
    ARIZONA__u64 current_program_offset;
    ARIZONA__address write_to;
    ARIZONA__buffer* program_buffer;
} DUST__workspace;

// setup workspace
DUST__workspace DUST__setup__workspace(ARIZONA__buffer* program_buffer_destination) {
    DUST__workspace output;

    // setup output
    output.pass = DUST__pt__get_offsets;
    output.current_program_offset = 0;
    output.write_to = (*program_buffer_destination).start;
    output.program_buffer = program_buffer_destination;

    return output;
}

// create an offset
DUST__offset DUST__get__offset(DUST__workspace* workspace) {
    // return current offset
    return (*workspace).current_program_offset;
}

// setup pass
void DUST__setup__pass(DUST__workspace* workspace, DUST__pt pass) {
    // setup pass in workspace
    (*workspace).pass = pass;

    // do stuff
    switch ((*workspace).pass) {
    case DUST__pt__get_offsets:
        (*workspace).current_program_offset = 0;
        
        break;
    case DUST__pt__write_program:
        // allocate program buffer
        (*(*workspace).program_buffer) = ARIZONA__open__buffer((*workspace).current_program_offset);

        // setup pass
        (*workspace).current_program_offset = 0;
        (*workspace).write_to = (*(*workspace).program_buffer).start;

        break;
    default:
        break;
    }

    return;
}

/* Appending */
// add an offset to a list
void DUST__append__offset(ARIZONA__list* list, DUST__offset offset, ARIZONA__bt* memory_error_occured) {
    // request space
    ARIZONA__list__request__space(list, sizeof(DUST__offset), memory_error_occured);

    // append data
    (*(DUST__offset*)ARIZONA__calculate__list_current_address(list)) = offset;

    // increase fill
    (*list).filled_index += sizeof(DUST__offset);

    return;
}

/* Write Instruction Scraplets */
// write instruction ID
void DUST__write_next__instruction_ID(DUST__workspace* workspace, DUST__instruction_ID instruction_ID) {
    // write value
    if ((*workspace).pass == DUST__pt__write_program) {
        *((DUST__instruction_ID*)(*workspace).write_to) = instruction_ID;
    }

    // advance
    (*workspace).current_program_offset += sizeof(DUST__instruction_ID);
    (*workspace).write_to = (ARIZONA__address)((u64)(*workspace).write_to + sizeof(DUST__instruction_ID));

    return;
}

// write flag ID
void DUST__write_next__flag_ID(DUST__workspace* workspace, DUST__flag_ID flag_ID) {
    // write value
    if ((*workspace).pass == DUST__pt__write_program) {
        *((DUST__flag_ID*)(*workspace).write_to) = flag_ID;
    }

    // advance
    (*workspace).current_program_offset += sizeof(DUST__flag_ID);
    (*workspace).write_to = (ARIZONA__address)((u64)(*workspace).write_to + sizeof(DUST__flag_ID));

    return;
}

// write operation ID
void DUST__write_next__operation_ID(DUST__workspace* workspace, DUST__operation_ID operation_ID) {
    // write value
    if ((*workspace).pass == DUST__pt__write_program) {
        *((DUST__operation_ID*)(*workspace).write_to) = operation_ID;
    }

    // advance
    (*workspace).current_program_offset += sizeof(DUST__operation_ID);
    (*workspace).write_to = (ARIZONA__address)((u64)(*workspace).write_to + sizeof(DUST__operation_ID));

    return;
}

// write cell ID
void DUST__write_next__cell_ID(DUST__workspace* workspace, DUST__cell_ID cell_ID) {
    // write value
    if ((*workspace).pass == DUST__pt__write_program) {
        *((DUST__cell_ID*)(*workspace).write_to) = cell_ID;
    }

    // advance
    (*workspace).current_program_offset += sizeof(DUST__cell_ID);
    (*workspace).write_to = (ARIZONA__address)((u64)(*workspace).write_to + sizeof(DUST__cell_ID));

    return;
}

// write cell value
void DUST__write_next__cell(DUST__workspace* workspace, DUST__cell cell_value) {
    // write value
    if ((*workspace).pass == DUST__pt__write_program) {
        *((DUST__cell*)(*workspace).write_to) = cell_value;
    }

    // advance
    (*workspace).current_program_offset += sizeof(DUST__cell);
    (*workspace).write_to = (ARIZONA__address)((u64)(*workspace).write_to + sizeof(DUST__cell));

    return;
}

// write buffer
void DUST__write_next__buffer(DUST__workspace* workspace, ARIZONA__buffer buffer) {
    ARIZONA__length buffer_length;

    // set buffer length
    buffer_length = ARIZONA__calculate__buffer_length(buffer);

    // write buffer
    if ((*workspace).pass == DUST__pt__write_program) {
        // write buffer length
        ARIZONA__write__buffer(buffer_length, sizeof(ARIZONA__length), (*workspace).write_to);

        // copy buffer
        for (ARIZONA__length byte_index = 0; byte_index < buffer_length; byte_index++) {
            // copy character
            ((ARIZONA__u8*)(*workspace).write_to)[byte_index + sizeof(ARIZONA__length)] = ((ARIZONA__u8*)buffer.start)[byte_index];
        }
    }

    // advance
    (*workspace).current_program_offset += buffer_length + sizeof(ARIZONA__length);
    (*workspace).write_to = (ARIZONA__address)((ARIZONA__u64)(*workspace).write_to + buffer_length + sizeof(ARIZONA__length));

    return;
}

/* Write Instructions */
// write buffer data
void DUST__code__buffer(DUST__workspace* workspace, ARIZONA__buffer buffer) {
    // write data
    DUST__write_next__buffer(workspace, buffer);

    return;
}

// write stop instruction
void DUST__code__stop(DUST__workspace* workspace) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__stop);

    return;
}

// write write cell instruction
void DUST__code__write_cell(DUST__workspace* workspace, DUST__cell value, DUST__cell_ID value_destination) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__write_cell);
    DUST__write_next__cell(workspace, value);
    DUST__write_next__cell_ID(workspace, value_destination);

    return;
}

// write operate instruction
void DUST__code__operate(DUST__workspace* workspace, DUST__flag_ID flag_ID, DUST__operation_ID operation_ID, DUST__cell_ID input_0, DUST__cell_ID input_1, DUST__cell_ID input_2, DUST__cell_ID output_0) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__operate);
    DUST__write_next__flag_ID(workspace, flag_ID);
    DUST__write_next__operation_ID(workspace, operation_ID);
    DUST__write_next__cell_ID(workspace, input_0);
    DUST__write_next__cell_ID(workspace, input_1);
    DUST__write_next__cell_ID(workspace, input_2);
    DUST__write_next__cell_ID(workspace, output_0);

    return;
}

// write request memory instruction
void DUST__code__request_memory(DUST__workspace* workspace, DUST__cell_ID allocation_size, DUST__cell_ID allocation_start, DUST__cell_ID allocation_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__request_memory);
    DUST__write_next__cell_ID(workspace, allocation_size);
    DUST__write_next__cell_ID(workspace, allocation_start);
    DUST__write_next__cell_ID(workspace, allocation_end);

    return;
}

// write return memory instruction
void DUST__code__return_memory(DUST__workspace* workspace, DUST__cell_ID allocation_start, DUST__cell_ID allocation_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__return_memory);
    DUST__write_next__cell_ID(workspace, allocation_start);
    DUST__write_next__cell_ID(workspace, allocation_end);

    return;
}

// write address to cell instruction
void DUST__code__address_to_cell(DUST__workspace* workspace, DUST__flag_ID flag_ID, DUST__cell_ID source_address, DUST__cell_ID byte_count, DUST__cell_ID destination_cell) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__address_to_cell);
    DUST__write_next__flag_ID(workspace, flag_ID);
    DUST__write_next__cell_ID(workspace, source_address);
    DUST__write_next__cell_ID(workspace, byte_count);
    DUST__write_next__cell_ID(workspace, destination_cell);

    return;
}

// write cell to address instruction
void DUST__code__cell_to_address(DUST__workspace* workspace, DUST__flag_ID flag_ID, DUST__cell_ID source_cell, DUST__cell_ID byte_count, DUST__cell_ID destination_address) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__cell_to_address);
    DUST__write_next__flag_ID(workspace, flag_ID);
    DUST__write_next__cell_ID(workspace, source_cell);
    DUST__write_next__cell_ID(workspace, byte_count);
    DUST__write_next__cell_ID(workspace, destination_address);

    return;
}

// write file to buffer instruction
void DUST__code__file_to_buffer(DUST__workspace* workspace, DUST__cell_ID file_name_start, DUST__cell_ID file_name_end, DUST__cell_ID file_data_start, DUST__cell_ID file_data_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__file_to_buffer);
    DUST__write_next__cell_ID(workspace, file_name_start);
    DUST__write_next__cell_ID(workspace, file_name_end);
    DUST__write_next__cell_ID(workspace, file_data_start);
    DUST__write_next__cell_ID(workspace, file_data_end);

    return;
}

// write buffer to file instruction
void DUST__code__buffer_to_file(DUST__workspace* workspace, DUST__cell_ID file_data_start, DUST__cell_ID file_data_end, DUST__cell_ID file_name_start, DUST__cell_ID file_name_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__buffer_to_file);
    DUST__write_next__cell_ID(workspace, file_data_start);
    DUST__write_next__cell_ID(workspace, file_data_end);
    DUST__write_next__cell_ID(workspace, file_name_start);
    DUST__write_next__cell_ID(workspace, file_name_end);

    return;
}

// write delete file instruction
void DUST__code__delete_file(DUST__workspace* workspace, DUST__cell_ID file_path_start, DUST__cell_ID file_path_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__delete_file);
    DUST__write_next__cell_ID(workspace, file_path_start);
    DUST__write_next__cell_ID(workspace, file_path_end);

    return;
}

// write buffer to buffer instruction
void DUST__code__buffer_to_buffer__low_to_high(DUST__workspace* workspace, DUST__cell_ID source_start, DUST__cell_ID source_end, DUST__cell_ID destination_start, DUST__cell_ID destination_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__buffer_to_buffer__low_to_high);
    DUST__write_next__cell_ID(workspace, source_start);
    DUST__write_next__cell_ID(workspace, source_end);
    DUST__write_next__cell_ID(workspace, destination_start);
    DUST__write_next__cell_ID(workspace, destination_end);

    return;
}

// write buffer to buffer instruction
void DUST__code__buffer_to_buffer__high_to_low(DUST__workspace* workspace, DUST__cell_ID source_start, DUST__cell_ID source_end, DUST__cell_ID destination_start, DUST__cell_ID destination_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__buffer_to_buffer__high_to_low);
    DUST__write_next__cell_ID(workspace, source_start);
    DUST__write_next__cell_ID(workspace, source_end);
    DUST__write_next__cell_ID(workspace, destination_start);
    DUST__write_next__cell_ID(workspace, destination_end);

    return;
}

// write compile instruction
void DUST__code__compile(DUST__workspace* workspace, DUST__cell_ID user_codes_buffers_buffer_start, DUST__cell_ID user_codes_buffers_buffer_end, DUST__cell_ID include_standard, DUST__cell_ID debug_enabled, DUST__cell_ID generate_kickstarter, DUST__cell_ID output_program_start, DUST__cell_ID output_program_end, DUST__cell_ID output_debug_start, DUST__cell_ID output_debug_end, DUST__cell_ID error__error_occured, DUST__cell_ID error__message_start, DUST__cell_ID error__message_end, DUST__cell_ID error__character_location__file_index, DUST__cell_ID error__character_location__line_number, DUST__cell_ID error__character_location__character_index) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__compile);
    DUST__write_next__cell_ID(workspace, user_codes_buffers_buffer_start);
    DUST__write_next__cell_ID(workspace, user_codes_buffers_buffer_end);
    DUST__write_next__cell_ID(workspace, include_standard);
    DUST__write_next__cell_ID(workspace, debug_enabled);
    DUST__write_next__cell_ID(workspace, generate_kickstarter);
    DUST__write_next__cell_ID(workspace, output_program_start);
    DUST__write_next__cell_ID(workspace, output_program_end);
    DUST__write_next__cell_ID(workspace, output_debug_start);
    DUST__write_next__cell_ID(workspace, output_debug_end);
    DUST__write_next__cell_ID(workspace, error__error_occured);
    DUST__write_next__cell_ID(workspace, error__message_start);
    DUST__write_next__cell_ID(workspace, error__message_end);
    DUST__write_next__cell_ID(workspace, error__character_location__file_index);
    DUST__write_next__cell_ID(workspace, error__character_location__line_number);
    DUST__write_next__cell_ID(workspace, error__character_location__character_index);

    return;
}

// write run instruction
void DUST__code__run(DUST__workspace* workspace, DUST__cell_ID context_buffer_start, DUST__cell_ID context_buffer_end, DUST__cell_ID instruction_count) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__run);
    DUST__write_next__cell_ID(workspace, context_buffer_start);
    DUST__write_next__cell_ID(workspace, context_buffer_end);
    DUST__write_next__cell_ID(workspace, instruction_count);

    return;
}

// get time instruction
void DUST__code__get_time(DUST__workspace* workspace, DUST__cell_ID time_in_seconds, DUST__cell_ID time_in_nanoseconds) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__get_time);
    DUST__write_next__cell_ID(workspace, time_in_seconds);
    DUST__write_next__cell_ID(workspace, time_in_nanoseconds);

    return;
}

// write debug putchar instruction
void DUST__code__debug__putchar(DUST__workspace* workspace, DUST__cell_ID printing_cell_ID) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__putchar);
    DUST__write_next__cell_ID(workspace, printing_cell_ID);

    return;
}

// write debug fgets instruction
void DUST__code__debug__fgets(DUST__workspace* workspace, DUST__cell_ID buffer_start_ID, DUST__cell_ID buffer_end_ID) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__fgets);
    DUST__write_next__cell_ID(workspace, buffer_start_ID);
    DUST__write_next__cell_ID(workspace, buffer_end_ID);

    return;
}

// write debug mark data section instruction
void DUST__code__debug__mark_data_section(DUST__workspace* workspace, DUST__cell buffer_length) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__mark_data_section);
    DUST__write_next__cell(workspace, buffer_length);

    return;
}

// write debug mark code section instruction
void DUST__code__debug__mark_code_section(DUST__workspace* workspace, DUST__cell code_buffer_length) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__mark_code_section);
    DUST__write_next__cell(workspace, code_buffer_length);

    return;
}

// write debug get current context instruction
void DUST__code__debug__get_current_context(DUST__workspace* workspace, DUST__cell_ID buffer_start, DUST__cell_ID buffer_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__get_current_context);
    DUST__write_next__cell_ID(workspace, buffer_start);
    DUST__write_next__cell_ID(workspace, buffer_end);

    return;
}

// write debug search for allocation instruction
void DUST__code__debug__search_for_allocation(DUST__workspace* workspace, DUST__cell_ID source_buffer_start, DUST__cell_ID source_buffer_end, DUST__cell_ID was_found, DUST__cell_ID found_buffer_start, DUST__cell_ID found_buffer_end) {
    // write instruction
    DUST__write_next__instruction_ID(workspace, DUST__it__debug__search_for_allocation);
    DUST__write_next__cell_ID(workspace, source_buffer_start);
    DUST__write_next__cell_ID(workspace, source_buffer_end);
    DUST__write_next__cell_ID(workspace, was_found);
    DUST__write_next__cell_ID(workspace, found_buffer_start);
    DUST__write_next__cell_ID(workspace, found_buffer_end);

    return;
}

/* Stack ABI Defines */
// types
typedef u64 DUST__preserve;
typedef DUST__preserve DUST__preserve__start;
typedef DUST__preserve DUST__preserve__end;

// stack cell types
typedef enum DUST__srt {
    // start of cells
    DUST__srt__START = DUST__rt__END,

    // constant cells
    DUST__srt__constant__0 = DUST__srt__START,
    DUST__srt__constant__1,
    DUST__srt__constant__2,
    DUST__srt__constant__3,
    DUST__srt__constant__4,
    DUST__srt__constant__5,
    DUST__srt__constant__6,
    DUST__srt__constant__7,
    DUST__srt__constant__8,
    DUST__srt__constant__16,
    DUST__srt__constant__32,
    DUST__srt__constant__64,
    DUST__srt__constant__cell_byte_size,
    DUST__srt__constant__context_byte_size,
    DUST__srt__constant__return_address_offset_creation_size,

    // context io cells
    DUST__srt__input_buffer_start,
    DUST__srt__input_buffer_end,
    DUST__srt__output_result_buffer_start,
    DUST__srt__output_result_buffer_end,
    DUST__srt__output_error_buffer_start,
    DUST__srt__output_error_buffer_end,

    // stack cells
    DUST__srt__stack__start_address,
    DUST__srt__stack__end_address,
    DUST__srt__stack__current_address,

    // control flow cells
    DUST__srt__return_address,
    DUST__srt__always_run__flag_ID,
    DUST__srt__never_run__flag_ID,

    // anvil data cells
    DUST__srt__anvil_scraplet__instruction_ID__byte_size,
    DUST__srt__anvil_scraplet__flag_ID__byte_size,
    DUST__srt__anvil_scraplet__operation_ID__byte_size,
    DUST__srt__anvil_scraplet__cell_ID__byte_size,
    DUST__srt__anvil_scraplet__cell__byte_size,
    DUST__srt__anvil_scraplet__operation_ID_value__START,
    DUST__srt__anvil_scraplet__operation_ID_value__END = DUST__srt__anvil_scraplet__operation_ID_value__START + DUST__ot__COUNT,

    // temporary cells
    DUST__srt__temp__write = DUST__srt__anvil_scraplet__operation_ID_value__END,
    DUST__srt__temp__offset,
    DUST__srt__temp__address,
    DUST__srt__temp__flag,
    DUST__srt__temp__flag_ID_0,
    DUST__srt__temp__flag_ID_1,
    DUST__srt__temp__flag_ID_2,
    DUST__srt__temp__byte_count,
    DUST__srt__temp__length,
    DUST__srt__temp__buffer_0__start,
    DUST__srt__temp__buffer_0__end,
    DUST__srt__temp__buffer_1__start,
    DUST__srt__temp__buffer_1__end,
    DUST__srt__temp__cell_ID,

    // end of cells
    DUST__srt__END,

    // aliases
    DUST__srt__constant__true = DUST__srt__constant__1,
    DUST__srt__constant__false = DUST__srt__constant__0,
    DUST__srt__constant__always_run__value = DUST__srt__constant__true,
    DUST__srt__constant__never_run__value = DUST__srt__constant__false,
    DUST__srt__constant__bits_in_byte = DUST__srt__constant__8,
    DUST__srt__constant__ascii_character_byte_size = DUST__srt__constant__1,

    // locations
    DUST__srt__start__workspace = 8192,
    DUST__srt__start__function_io = DUST__rt__TOTAL_COUNT - 8192,

    // count
    DUST__srt__COUNT = DUST__srt__END - DUST__srt__START,
    DUST__srt__workspace__COUNT = DUST__srt__start__function_io - DUST__srt__start__workspace,
} DUST__srt;

// stack instruction types
typedef enum DUST__sit {
    // start
    DUST__sit__START = DUST__it__END,

    // instructions
    DUST__sit__cell_to_cell = DUST__sit__START,
    DUST__sit__push_cell,
    DUST__sit__pop_cell,
    DUST__sit__calculate_dynamically__offset_address,
    DUST__sit__calculate_statically__offset_address,
    DUST__sit__jump__explicit,
    DUST__sit__jump__static,
    DUST__sit__create_return_address__directly_after_jump,
    DUST__sit__call__explicit,
    DUST__sit__call__static,
    DUST__sit__start,
    DUST__sit__preserve_workspace,
    DUST__sit__restore_workspace,
    DUST__sit__operate__flag,
    DUST__sit__operate__jump__explicit,
    DUST__sit__operate__jump__dynamic,
    DUST__sit__operate__jump__static,
    DUST__sit__setup__context,

    // end
    DUST__sit__END,

    // counts
    DUST__sit__COUNT = DUST__sit__END - DUST__sit__START,
    DUST__sit__TOTAL_COUNT = DUST__sit__END - DUST__it__START,
} DUST__sit;

// stack instruction length types
typedef enum DUST__silt {
    DUST__silt__cell_to_cell = DUST__ilt__operate,
    DUST__silt__push_cell = DUST__ilt__cell_to_address + DUST__ilt__operate,
    DUST__silt__pop_cell = DUST__ilt__operate + DUST__ilt__address_to_cell,
    DUST__silt__calculate_dynamically__offset_address = DUST__ilt__operate,
    DUST__silt__calculate_statically__offset_address = DUST__ilt__write_cell + DUST__silt__calculate_dynamically__offset_address,
    DUST__silt__jump__explicit = DUST__silt__cell_to_cell,
    DUST__silt__jump__static = DUST__silt__calculate_statically__offset_address + DUST__silt__jump__explicit,
} DUST__silt;

// stack flag types
typedef enum DUST__sft {
    // start of flags
    DUST__sft__START = 0,

    // flags
    DUST__sft__always_run = DUST__sft__START,
    DUST__sft__never_run,
    DUST__sft__temp_0,
    ANIVL__sft__temp_1,
    ANIVL__sft__temp_2,

    // end of stack flags
    DUST__sft__END,
} DUST__sft;

// stack size
typedef u64 DUST__stack_size;

/* Context IO */
// pass input
void DUST__set__input(DUST__context* context, ARIZONA__buffer input) {
    // write data to cells
    (*context).cells[DUST__srt__input_buffer_start] = (DUST__cell)input.start;
    (*context).cells[DUST__srt__input_buffer_end] = (DUST__cell)input.end;

    return;
}

/* Stack ABI Code */
// move one cell to the next
void DUST__code__cell_to_cell(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID source, DUST__cell_ID destination) {
    // write code
    DUST__code__operate(workspace, flag, DUST__ot__cell_to_cell, source, DUST__unused_cell_ID, DUST__unused_cell_ID, destination);

    return;
}

// push a cell onto the stack
void DUST__code__push_cell(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID source_cell) {
    // write data to stack
    DUST__code__cell_to_address(workspace, flag, source_cell, DUST__srt__constant__cell_byte_size, DUST__srt__stack__current_address);

    // increase stack pointer
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__srt__stack__current_address, DUST__srt__constant__cell_byte_size, DUST__unused_cell_ID, DUST__srt__stack__current_address);

    return;
}

// pop a cell from the stack
void DUST__code__pop_cell(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID destination_cell) {
    // decrease stack pointer
    DUST__code__operate(workspace, flag, DUST__ot__integer_subtract, DUST__srt__stack__current_address, DUST__srt__constant__cell_byte_size, DUST__unused_cell_ID, DUST__srt__stack__current_address);

    // read data from stack
    DUST__code__address_to_cell(workspace, flag, DUST__srt__stack__current_address, DUST__srt__constant__cell_byte_size, destination_cell);

    return;
}

// calculate a buffer's length
void DUST__code__calculate__buffer_length(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID buffer_start, DUST__cell_ID buffer_end, DUST__cell_ID buffer_length) {
    // subtract end and start
	DUST__code__operate(workspace, flag, DUST__ot__integer_subtract, buffer_end, buffer_start, DUST__unused_cell_ID, buffer_length);

    // convert difference to length
	DUST__code__operate(workspace, flag, DUST__ot__integer_add, buffer_length, DUST__srt__constant__1, DUST__unused_cell_ID, buffer_length);

    return;
}

// calculate a buffers end address from the start and length
void DUST__code__calculate__buffer_end_address(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID buffer_start, DUST__cell_ID buffer_length, DUST__cell_ID buffer_end) {
    // add length to value
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, buffer_start, buffer_length, DUST__unused_cell_ID, buffer_end);

    // adjust length to buffer end pointer
    DUST__code__operate(workspace, flag, DUST__ot__integer_subtract, buffer_end, DUST__srt__constant__1, DUST__unused_cell_ID, buffer_end);

    return;
}

// calculate an address from the program start and an offset cell
void DUST__code__calculate_dynamically__offset_address(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID offset_cell, DUST__cell_ID destination) {
    // calculate address
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__rt__program_start_address, offset_cell, DUST__unused_cell_ID, destination);

    return;
}

// calculate an address from the program start and an offset
void DUST__code__calculate_statically__offset_address(DUST__workspace* workspace, DUST__flag_ID flag, DUST__offset offset, DUST__cell_ID destination) {
    // write temp
    DUST__code__write_cell(workspace, (DUST__cell)offset, DUST__srt__temp__offset);

    // calculate address
    DUST__code__calculate_dynamically__offset_address(workspace, flag, DUST__srt__temp__offset, destination);

    return;
}

// jump to a specific address
void DUST__code__jump__explicit(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID address) {
    // jump
    DUST__code__cell_to_cell(workspace, flag, address, DUST__rt__program_current_address);

    return;
}

// jump to an offset calculated address
void DUST__code__jump__static(DUST__workspace* workspace, DUST__flag_ID flag, DUST__offset offset) {
    // calculate offset
    DUST__code__calculate_statically__offset_address(workspace, flag, offset, DUST__srt__temp__address);

    // jump
    DUST__code__jump__explicit(workspace, flag, DUST__srt__temp__address);

    return;
}

// create return address
void DUST__code__create_return_address__directly_after_jump(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID destination) {
    // create offset
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__rt__program_current_address, DUST__srt__constant__return_address_offset_creation_size, DUST__unused_cell_ID, destination);

    return;
}

// call function explicitly
void DUST__code__inner_call__explicit(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID address) {
    // preserve return address
    DUST__code__push_cell(workspace, flag, DUST__srt__return_address);

    // setup new return address
    DUST__code__create_return_address__directly_after_jump(workspace, flag, DUST__srt__return_address);

    // jump
    DUST__code__jump__explicit(workspace, flag, address);

    // restore return address
    DUST__code__pop_cell(workspace, flag, DUST__srt__return_address);

    return;
}

// call function statically
void DUST__code__inner_call__static(DUST__workspace* workspace, DUST__flag_ID flag, DUST__offset offset) {
    // calculate address
    DUST__code__calculate_statically__offset_address(workspace, flag, offset, DUST__srt__temp__address);

    // call function with offset set
    DUST__code__inner_call__explicit(workspace, flag, DUST__srt__temp__address);

    return;
}

// kickstart program (assumes program variables are set!)
void DUST__code__start(DUST__workspace* workspace, DUST__stack_size stack_size, DUST__offset jump_to) {
    // setup code marker
    DUST__code__debug__mark_code_section(workspace, 0);

    // setup error cell
    DUST__code__write_cell(workspace, (DUST__cell)DUST__et__no_error, DUST__rt__error_code);

    // setup address catcher (default is enabled)
    DUST__code__write_cell(workspace, (DUST__cell)ARIZONA__bt__true, DUST__rt__address_catch_toggle);

    // setup flag cells
    DUST__code__write_cell(workspace, (DUST__cell)1, DUST__rt__flags_0);
    DUST__code__write_cell(workspace, (DUST__cell)0, DUST__rt__flags_1);
    DUST__code__write_cell(workspace, (DUST__cell)0, DUST__rt__flags_2);
    DUST__code__write_cell(workspace, (DUST__cell)0, DUST__rt__flags_3);

    // setup constants
    DUST__code__write_cell(workspace, (DUST__cell)0, DUST__srt__constant__0);
    DUST__code__write_cell(workspace, (DUST__cell)1, DUST__srt__constant__1);
    DUST__code__write_cell(workspace, (DUST__cell)2, DUST__srt__constant__2);
    DUST__code__write_cell(workspace, (DUST__cell)3, DUST__srt__constant__3);
    DUST__code__write_cell(workspace, (DUST__cell)4, DUST__srt__constant__4);
    DUST__code__write_cell(workspace, (DUST__cell)5, DUST__srt__constant__5);
    DUST__code__write_cell(workspace, (DUST__cell)6, DUST__srt__constant__6);
    DUST__code__write_cell(workspace, (DUST__cell)7, DUST__srt__constant__7);
    DUST__code__write_cell(workspace, (DUST__cell)8, DUST__srt__constant__8);
    DUST__code__write_cell(workspace, (DUST__cell)16, DUST__srt__constant__16);
    DUST__code__write_cell(workspace, (DUST__cell)32, DUST__srt__constant__32);
    DUST__code__write_cell(workspace, (DUST__cell)64, DUST__srt__constant__64);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__cell), DUST__srt__constant__cell_byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__context), DUST__srt__constant__context_byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)DUST__silt__jump__explicit, DUST__srt__constant__return_address_offset_creation_size);
    DUST__code__write_cell(workspace, (DUST__cell)DUST__sft__always_run, DUST__srt__always_run__flag_ID);
    DUST__code__write_cell(workspace, (DUST__cell)DUST__sft__never_run, DUST__srt__never_run__flag_ID);

    // setup anvil scraplet constants
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__instruction_ID), DUST__srt__anvil_scraplet__instruction_ID__byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__flag_ID), DUST__srt__anvil_scraplet__flag_ID__byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__operation_ID), DUST__srt__anvil_scraplet__operation_ID__byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__cell_ID), DUST__srt__anvil_scraplet__cell_ID__byte_size);
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__cell), DUST__srt__anvil_scraplet__cell__byte_size);

    // generate operation ID scraplet constants
    for (DUST__cell_index operation_ID_list_start = DUST__srt__anvil_scraplet__operation_ID_value__START; operation_ID_list_start <= DUST__srt__anvil_scraplet__operation_ID_value__END; operation_ID_list_start++) {
        // write cell
        DUST__code__write_cell(workspace, (DUST__cell)(DUST__ot__START + operation_ID_list_start), operation_ID_list_start);
    }

    // setup outputs
    DUST__code__cell_to_cell(workspace, DUST__sft__always_run, DUST__srt__constant__0, DUST__srt__output_result_buffer_start);
    DUST__code__cell_to_cell(workspace, DUST__sft__always_run, DUST__srt__constant__0, DUST__srt__output_result_buffer_end);
    DUST__code__cell_to_cell(workspace, DUST__sft__always_run, DUST__srt__constant__0, DUST__srt__output_error_buffer_start);
    DUST__code__cell_to_cell(workspace, DUST__sft__always_run, DUST__srt__constant__0, DUST__srt__output_error_buffer_end);

    // setup stack
    DUST__code__write_cell(workspace, (DUST__cell)stack_size, DUST__srt__temp__write);
    DUST__code__request_memory(workspace, DUST__srt__temp__write, DUST__srt__stack__start_address, DUST__srt__stack__end_address);
    DUST__code__cell_to_cell(workspace, (DUST__flag_ID)DUST__sft__always_run, DUST__srt__stack__start_address, DUST__srt__stack__current_address);

    // jump to main
    DUST__code__inner_call__static(workspace, DUST__sft__always_run, jump_to);

    // deallocate stack
    DUST__code__return_memory(workspace, DUST__srt__stack__start_address, DUST__srt__stack__end_address);

    // quit program
    DUST__code__stop(workspace);

    return;
}

// preserve workspace
void DUST__code__preserve_workspace(DUST__workspace* workspace, DUST__flag_ID flag, DUST__preserve__start preserve_start, DUST__preserve__end preserve_end) {
    // preserve flags
    DUST__code__push_cell(workspace, flag, DUST__rt__flags_0);
    DUST__code__push_cell(workspace, flag, DUST__rt__flags_1);
    DUST__code__push_cell(workspace, flag, DUST__rt__flags_2);
    DUST__code__push_cell(workspace, flag, DUST__rt__flags_3);

    // preserve error code
    DUST__code__push_cell(workspace, flag, DUST__rt__error_code);

    // preserve workspace cells
    for (DUST__preserve i = preserve_start; i <= preserve_end; i++) {
        // preserve cell
        DUST__code__push_cell(workspace, flag, i);
    }

    return;
}

// restore workspace
void DUST__code__restore_workspace(DUST__workspace* workspace, DUST__flag_ID flag, DUST__preserve__start preserve_start, DUST__preserve__end preserve_end) {
    // restore workspace cells
    for (DUST__preserve i = preserve_end; i >= preserve_start; i--) {
        // restore cell
        DUST__code__pop_cell(workspace, flag, i);
    }

    // restore error code
    DUST__code__pop_cell(workspace, flag, DUST__rt__error_code);

    // restore flags
    DUST__code__pop_cell(workspace, flag, DUST__rt__flags_3);
    DUST__code__pop_cell(workspace, flag, DUST__rt__flags_2);
    DUST__code__pop_cell(workspace, flag, DUST__rt__flags_1);
    DUST__code__pop_cell(workspace, flag, DUST__rt__flags_0);

    return;
}

// operate boolean
void DUST__code__operate__boolean(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID lower_bound, DUST__cell_ID value, DUST__cell_ID upper_bound, DUST__flag_ID invert_result, DUST__cell_ID resulting_boolean) {
    // get comparison result set to variable
    DUST__code__operate(workspace, flag, DUST__ot__integer_within_range, lower_bound, value, upper_bound, resulting_boolean);

    // invert boolean
    DUST__code__operate(workspace, invert_result, DUST__ot__bits_xor, resulting_boolean, DUST__srt__constant__1, DUST__unused_cell_ID, resulting_boolean);

    return;
}

// operate flag
void DUST__code__operate__flag(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID lower_bound, DUST__cell_ID value, DUST__cell_ID upper_bound, DUST__flag_ID invert_result, DUST__cell_ID output_flag_ID) {
    // get comparison result set to variable
    DUST__code__operate(workspace, flag, DUST__ot__integer_within_range, lower_bound, value, upper_bound, DUST__srt__temp__flag);

    // write flag
    DUST__code__operate(workspace, flag, DUST__ot__flag_set, DUST__srt__temp__flag, DUST__unused_cell_ID, DUST__unused_cell_ID, output_flag_ID);

    // invert flag
    DUST__code__operate(workspace, invert_result, DUST__ot__flag_invert, output_flag_ID, DUST__unused_cell_ID, DUST__unused_cell_ID, output_flag_ID);

    return;
}

// operate jump explicitly
void DUST__code__operate__jump__explicit(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID lower_bound, DUST__cell_ID value, DUST__cell_ID upper_bound, DUST__flag_ID invert_result, DUST__cell_ID jump_address) {
    // setup flag temp
    DUST__code__write_cell(workspace, (DUST__cell)DUST__sft__temp_0, DUST__srt__temp__flag_ID_0);

    // perform comparison
    DUST__code__operate__flag(workspace, flag, lower_bound, value, upper_bound, invert_result, DUST__srt__temp__flag_ID_0);

    // attempt jump
    DUST__code__jump__explicit(workspace, DUST__sft__temp_0, jump_address);

    return;
}

// operate jump dynamically
void DUST__code__operate__jump__dynamic(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID lower_bound, DUST__cell_ID value, DUST__cell_ID upper_bound, DUST__flag_ID invert_result, DUST__cell_ID jump_offset_cell) {
    // calculate offset
    DUST__code__calculate_dynamically__offset_address(workspace, flag, jump_offset_cell, DUST__srt__temp__address);

    // attempt jump
    DUST__code__operate__jump__explicit(workspace, flag, lower_bound, value, upper_bound, invert_result, DUST__srt__temp__address);

    return;
}

// operate jump statically
void DUST__code__operate__jump__static(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID lower_bound, DUST__cell_ID value, DUST__cell_ID upper_bound, DUST__flag_ID invert_result, DUST__offset jump_offset) {
    // write offset to cell
    DUST__code__write_cell(workspace, (DUST__cell)jump_offset, DUST__srt__temp__offset);

    // attempt jump
    DUST__code__operate__jump__dynamic(workspace, flag, lower_bound, value, upper_bound, invert_result, DUST__srt__temp__offset);

    return;
}

// retrieve an embedded buffer
void DUST__code__retrieve_embedded_buffer(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID program_offset, DUST__cell_ID buffer_start, DUST__cell_ID buffer_end) {
    // calculate buffer start
    DUST__code__calculate_dynamically__offset_address(workspace, flag, program_offset, DUST__srt__temp__address);

    // get buffer length
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(ARIZONA__length), DUST__srt__temp__byte_count);
    DUST__code__address_to_cell(workspace, flag, DUST__srt__temp__address, DUST__srt__temp__byte_count, DUST__srt__temp__length);

    // calculate buffer data start
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__srt__temp__address, DUST__srt__constant__cell_byte_size, DUST__unused_cell_ID, buffer_start);

    // calculate buffer data end
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, buffer_start, DUST__srt__temp__length, DUST__unused_cell_ID, DUST__srt__temp__address);
    DUST__code__operate(workspace, flag, DUST__ot__integer_subtract, DUST__srt__temp__address, DUST__srt__constant__1, DUST__unused_cell_ID, buffer_end);

    return;
}

// setup context
void DUST__code__setup__context(DUST__workspace* workspace, DUST__cell_ID program_buffer_start, DUST__cell_ID program_buffer_end, DUST__cell_ID context_buffer_start, DUST__cell_ID context_buffer_end) {
    // setup allocation size
    DUST__code__write_cell(workspace, (DUST__cell)sizeof(DUST__context), DUST__srt__temp__write);

    // allocate context
    DUST__code__request_memory(workspace, DUST__srt__temp__write, context_buffer_start, context_buffer_end);

    // setup skeleton context
    // setup buffer start
    DUST__code__cell_to_cell(workspace, DUST__sft__always_run, context_buffer_start, DUST__srt__temp__address);
    DUST__code__cell_to_address(workspace, DUST__sft__always_run, program_buffer_start, DUST__srt__constant__cell_byte_size, DUST__srt__temp__address);

    // setup current address
    DUST__code__operate(workspace, DUST__sft__always_run, DUST__ot__integer_add, DUST__srt__temp__address, DUST__srt__constant__cell_byte_size, DUST__unused_cell_ID, DUST__srt__temp__address);
    DUST__code__cell_to_address(workspace, DUST__sft__always_run, program_buffer_end, DUST__srt__constant__cell_byte_size, DUST__srt__temp__address);

    // setup end address
    DUST__code__operate(workspace, DUST__sft__always_run, DUST__ot__integer_add, DUST__srt__temp__address, DUST__srt__constant__cell_byte_size, DUST__unused_cell_ID, DUST__srt__temp__address);
    DUST__code__cell_to_address(workspace, DUST__sft__always_run, program_buffer_start, DUST__srt__constant__cell_byte_size, DUST__srt__temp__address);
    
    return;
}

// calculate buffer for cell range
void DUST__code__calculate__addresses_for_cell_range_from_context(DUST__workspace* workspace, DUST__flag_ID flag, DUST__cell_ID range_start, DUST__cell_ID range_end, DUST__cell_ID buffer_start, DUST__cell_ID buffer_end) {
    // get cell address range from context
    DUST__code__debug__get_current_context(workspace, DUST__srt__temp__buffer_0__start, DUST__srt__temp__buffer_0__end);

    // setup starting address
    DUST__code__write_cell(workspace, (DUST__cell)(ARIZONA__u64)range_start, DUST__srt__temp__cell_ID);
    DUST__code__operate(workspace, flag, DUST__ot__integer_multiply, DUST__srt__constant__cell_byte_size, DUST__srt__temp__cell_ID, DUST__unused_cell_ID, DUST__srt__temp__length);
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__srt__temp__buffer_0__start, DUST__srt__temp__length, DUST__unused_cell_ID, buffer_start);

    // setup end address
    DUST__code__write_cell(workspace, (DUST__cell)(ARIZONA__u64)range_end + 1, DUST__srt__temp__cell_ID);
    DUST__code__operate(workspace, flag, DUST__ot__integer_multiply, DUST__srt__constant__cell_byte_size, DUST__srt__temp__cell_ID, DUST__unused_cell_ID, DUST__srt__temp__length);
    DUST__code__operate(workspace, flag, DUST__ot__integer_subtract, DUST__srt__temp__length, DUST__srt__constant__1, DUST__unused_cell_ID, DUST__srt__temp__length);
    DUST__code__operate(workspace, flag, DUST__ot__integer_add, DUST__srt__temp__buffer_0__start, DUST__srt__temp__length, DUST__unused_cell_ID, buffer_end);

    return;
}

// debug, print buffer inline
void DUST__code__debug__print_buffer_inline(DUST__workspace* workspace, ARIZONA__buffer buffer) {
    // print character by character
    for (ARIZONA__u64 character = 0; character < ARIZONA__calculate__buffer_length(buffer); character++) {
        // write character to cell
        DUST__code__write_cell(workspace, (DUST__cell)(ARIZONA__u64)(((ARIZONA__character*)buffer.start)[character]), DUST__srt__temp__write);

        // print character
        DUST__code__debug__putchar(workspace, DUST__srt__temp__write);
    }

    return;
}

#endif
