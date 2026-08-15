#ifndef ARIZONA__Dust
#define ARIZONA__Dust

/* Include */
#include "Arizona/Compiler/Compiler.h"

/* Allocations */
// allocations
typedef struct DUST__allocations {
    BASIC__List buffers; // BASIC__Buffer
} DUST__allocations;

// find an allocation
BASIC__ListFilledIndex DUST__find__allocation(DUST__allocations* allocations, BASIC__Buffer allocation, BASIC__BT* found) {
    BASIC__ListFilledIndex output = 0;
    BASIC__Buffer current;
    
    // setup current
    current = BASIC__Calculate__ListCurrentBuffer(&((*allocations).buffers));

    // check for valid allocation
    while (current.start <= current.end) {
        // check one allocation
        if (BASIC__Calculate__BufferAddressesEqual(*(BASIC__Buffer*)current.start, allocation)) {
            // allocation is valid
            *found = BASIC__BT__True;

            return output;
        }

        // next allocation
        current.start += sizeof(BASIC__Buffer);
        output += sizeof(BASIC__Buffer);
    }

    // not valid
    *found = BASIC__BT__False;

    return output;
}

// add a buffer
void DUST__remember__allocation(DUST__allocations* allocations, BASIC__Buffer allocation, BASIC__BT* list_error_occured) {
    // append allocation
    BASIC__List__Append__Buffer(&((*allocations).buffers), allocation, list_error_occured);

    return;
}

// remove a buffer
void DUST__forget__allocation(DUST__allocations* allocations, BASIC__Buffer allocation, BASIC__BT* buffer_did_not_exist) {
    BASIC__BT found = BASIC__BT__False;

    // find allocation index
    BASIC__ListFilledIndex start_index = DUST__find__allocation(allocations, allocation, &found);

    // if found
    if (found == BASIC__BT__True) {
        // erase from list
        BASIC__List__Erase__Space(&((*allocations).buffers), start_index, start_index + sizeof(BASIC__Buffer) - 1);

        // set error
        *buffer_did_not_exist = BASIC__BT__False;
    // not found, so not removed
    } else {
        // set error
        *buffer_did_not_exist = BASIC__BT__True;
    }

    return;
}

// search for and return a valid allocation buffer from another buffer
BASIC__Buffer DUST__search__valid_allocation_from_sub_buffer(DUST__allocations* allocations, BASIC__Buffer range, BASIC__BT* found) {
    BASIC__Buffer current;
    
    // setup current
    current = BASIC__Calculate__ListCurrentBuffer(&(*allocations).buffers);

    // check for valid allocation range
    while (current.start <= current.end) {
        // check one allocation
        if (BASIC__Calculate__BufferRangeInBufferRangeInclusive(*(BASIC__Buffer*)current.start, range)) {
            // allocation is valid
            *found = BASIC__BT__True;
            return *(BASIC__Buffer*)current.start;
        }
        
        // next allocation
        current.start += sizeof(BASIC__Buffer);
    }

    // allocation not valid
    *found = BASIC__BT__False;
    return BASIC__CreateNull__Buffer();
}

// check to see if an address is valid
BASIC__BT DUST__check__valid_address_range_in_allocations(BASIC__BT catch_addresses, DUST__allocations* allocations, BASIC__Buffer range) {
    BASIC__Buffer current;

    // check if not catching addresses
    if (catch_addresses == BASIC__BT__False) {
        return BASIC__BT__True;
    }
    
    // setup current
    current = BASIC__Calculate__ListCurrentBuffer(&(*allocations).buffers);

    // check for valid allocation range
    while (current.start <= current.end) {
        // check one allocation
        if (BASIC__Calculate__BufferRangeInBufferRangeInclusive(*(BASIC__Buffer*)current.start, range)) {
            // allocation is valid
            return BASIC__BT__True;
        }
        
        // next allocation
        current.start += sizeof(BASIC__Buffer);
    }

    return BASIC__BT__False;
}

// open allocations
DUST__allocations DUST__open__allocations(BASIC__BT* memory_error_occured) {
    DUST__allocations output;

    // setup output
    output.buffers = BASIC__Open__List(sizeof(BASIC__Buffer) * 256, memory_error_occured);

    return output;
}

// close allocations (does NOT clear actual allocations)
void DUST__close__allocations(DUST__allocations* allocations) {
    // clean up
    BASIC__Close__List((*allocations).buffers);

    return;
}

// print allocations
void DUST__print__allocations(DUST__allocations allocations) {
    // print header
    printf("Allocations:\n");

    // setup current
    BASIC__Current current_allocation = BASIC__Calculate__CurrentFromListFilledIndex(&allocations.buffers);

    // for each allocation
    while (BASIC__Check__CurrentWithinRange(current_allocation)) {
        // get allocation
        BASIC__Buffer allocation = *(BASIC__Buffer*)current_allocation.start;

        // print allocation
        printf("\t[ %lu %lu ] (%li)\n", (DUST__cell_integer_value)allocation.start, (DUST__cell_integer_value)allocation.end, (DUST__cell_integer_value)allocation.end - (DUST__cell_integer_value)allocation.start + 1);

        // next allocation
        current_allocation.start += sizeof(BASIC__Buffer);
    }

    return;
}

/* Helper Functions */
// convert instruction type to instruction length type
DUST__ilt DUST__convert__it_to_ilt(DUST__it instruction) {
    DUST__ilt lengths[] = {
        DUST__ilt__stop,
        DUST__ilt__write_cell,
        DUST__ilt__operate,
        DUST__ilt__request_memory,
        DUST__ilt__return_memory,
        DUST__ilt__address_to_cell,
        DUST__ilt__cell_to_address,
        DUST__ilt__file_to_buffer,
        DUST__ilt__buffer_to_file,
        DUST__ilt__delete_file,
        DUST__ilt__buffer_to_buffer__low_to_high,
        DUST__ilt__buffer_to_buffer__high_to_low,
        DUST__ilt__compile,
        DUST__ilt__run,
        DUST__ilt__get_time,
        DUST__ilt__debug__putchar,
        DUST__ilt__debug__fgets,
        DUST__ilt__debug__mark_data_section,
        DUST__ilt__debug__mark_code_section,
        DUST__ilt__debug__get_current_context,
        DUST__ilt__debug__search_for_allocation,
    };

    return lengths[instruction];
}

// get a pointer from a context to a cell inside that context
DUST__cell* DUST__get__cell_address_from_context(DUST__context* context, DUST__cell_ID cell_ID) {
    // return data
    return &((*context).cells[cell_ID]);
}

// get cell value from context
DUST__cell DUST__get__cell_from_context(DUST__context* context, DUST__cell_ID cell_ID) {
    // return data
    return *DUST__get__cell_address_from_context(context, cell_ID);
}

// set cell value by pointer
void DUST__set__cell_by_address(DUST__cell* destination_cell, DUST__cell value) {
    // set value
    *destination_cell = value;

    return;
}

// set value in error code cell
void DUST__set__error_code_cell(DUST__context* context, DUST__et error_code) {
    // set error
    DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, DUST__rt__error_code), (DUST__cell)error_code);

    return;
}

// get flag (value)
BASIC__BT DUST__get__flag_from_context(DUST__context* context, DUST__flag_ID flag_ID) {
    BASIC__U8 masks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

    // return bit
    return (BASIC__BT)((((BASIC__U8*)&((*context).cells[DUST__rt__flags_0]))[flag_ID / 8] & masks[flag_ID % 8]) > 0);
}

// set flag (value)
void DUST__set__flag_in_context(DUST__context* context, DUST__flag_ID flag_ID, BASIC__BT value) {
    BASIC__U8 masks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

    // clear bit
    ((((BASIC__U8*)&((*context).cells[DUST__rt__flags_0]))[flag_ID / 8] &= (~masks[flag_ID % 8])));

    // set bit
    ((BASIC__U8*)&((*context).cells[DUST__rt__flags_0]))[flag_ID / 8] |= (value << (flag_ID % 8));

    return;
}

// read item from buffer and advance read address
BASIC__U64 DUST__read_next__buffer_item(DUST__cell* address, BASIC__ByteCount byte_count) {
    BASIC__U64 output;

    // read data from buffer
    output = BASIC__Read__Buffer(*address, byte_count);

    // advance pointer
    *address = (BASIC__Address)(*((BASIC__U8**)address) + byte_count);

    // return data
    return output;
}

// get cell value and advance
DUST__cell DUST__read_next__cell(DUST__cell* address) {
    // read data
    return (DUST__cell)DUST__read_next__buffer_item(address, sizeof(DUST__cell));
}

// get instruction ID and advance
DUST__instruction_ID DUST__read_next__instruction_ID(DUST__cell* address) {
    // read data
    return (DUST__instruction_ID)DUST__read_next__buffer_item(address, sizeof(DUST__instruction_ID));
}

// get flag ID and advance
DUST__flag_ID DUST__read_next__flag_ID(DUST__cell* address) {
    // read data
    return (DUST__flag_ID)DUST__read_next__buffer_item(address, sizeof(DUST__flag_ID));
}

// get operation ID and advance
DUST__operation_ID DUST__read_next__operation_ID(DUST__cell* address) {
    // read data
    return (DUST__operation_ID)DUST__read_next__buffer_item(address, sizeof(DUST__operation_ID));
}

// get cell ID and advance
DUST__cell_ID DUST__read_next__cell_ID(DUST__cell* address) {
    // read data
    return (DUST__cell_ID)DUST__read_next__buffer_item(address, sizeof(DUST__cell_ID));
}

/* Setup Alloy Code */
// create a skeleton context
DUST__context DUST__setup__context(BASIC__Buffer program) {
    DUST__context output;

    // setup program and execution cells
    output.cells[DUST__rt__program_start_address] = (DUST__cell)program.start;
    output.cells[DUST__rt__program_end_address] = (DUST__cell)program.end;
    output.cells[DUST__rt__program_current_address] = output.cells[DUST__rt__program_start_address];

    return output;
}

/* Run Alloy Code */
// predefined run context header
void DUST__run__context(DUST__allocations* allocations, DUST__context* context, DUST__instruction_count instruction_count);

// check compiler instruction inputs
BASIC__BT COMPILER__check__valid_compilation_instruction_inputs(DUST__allocations* allocations, BASIC__BT catch_addresses, BASIC__Buffer input_buffer) {
    // don't validate if catch addresses is disabled
    if (catch_addresses == BASIC__BT__False) {
        // ignore validation
        return BASIC__BT__True;
    }

    // check for valid buffer of buffers
    // check for allocation
    if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, input_buffer) == BASIC__BT__False) {
        // invalid
        return BASIC__BT__False;
    }

    // check for valid buffer of buffers
    // check size
    if ((BASIC__Calculate__BufferLength(input_buffer) % sizeof(BASIC__Buffer)) != 0) {
        // invalid
        return BASIC__BT__False;
    }

    // check each user code buffer for address validity
    // setup current
    BASIC__Current current = input_buffer;

    // for each sub buffer
    while (BASIC__Check__CurrentWithinRange(current) == BASIC__BT__True) {
        // get allocation
        BASIC__Buffer temp_buffer = *(BASIC__Buffer*)current.start;

        // validate buffer
        BASIC__BT valid = DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, temp_buffer);
        if (valid == BASIC__BT__False) {
            // invalid buffer
            return BASIC__BT__False;
        }

        // next allocation
        current.start += sizeof(BASIC__Buffer);
    }

    // no issues found, validated
    return BASIC__BT__True;
}

// process operation (assumes flag was checked)
DUST__nit DUST__run__operation(DUST__context* context, DUST__ot operation_type, DUST__cell_ID input_0, DUST__cell_ID input_1, DUST__cell_ID input_2, DUST__cell_ID output_0) {
    DUST__cell_integer_value temp_input_0;
    DUST__cell_integer_value temp_input_1;
    DUST__cell_integer_value temp_input_2;
    DUST__cell_integer_value temp_result;

    // do operation based on type
    switch (operation_type) {
    // cell to cell
    case DUST__ot__cell_to_cell:
        // set value
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), DUST__get__cell_from_context(context, input_0));

        break;
    // binary or
    case DUST__ot__bits_or:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 | temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary invert
    case DUST__ot__bits_invert:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);

        // perform operation
        temp_result = ~temp_input_0;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary and
    case DUST__ot__bits_and:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 & temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary xor
    case DUST__ot__bits_xor:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 ^ temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary bit shift higher
    case DUST__ot__bits_shift_higher:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 << temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary bit shift lower
    case DUST__ot__bits_shift_lower:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 >> temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // binary overwrite bits
    case DUST__ot__bits_overwrite:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // mask (positive bits are the ones being overwritten!)
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1); // old bits
        temp_input_2 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_2); // new bits

        // perform operation
        temp_result = (~temp_input_0) & temp_input_1;
        temp_result = temp_result | (temp_input_2 & temp_input_0);

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer addition
    case DUST__ot__integer_add:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 + temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer subtraction
    case DUST__ot__integer_subtract:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 - temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer multiplication
    case DUST__ot__integer_multiply:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // perform operation
        temp_result = temp_input_0 * temp_input_1;

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer division
    case DUST__ot__integer_division:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // check if division is possible
        if (temp_input_1 != 0) {
            // compute result
            temp_result = temp_input_0 / temp_input_1;
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__divide_by_zero);

            // set blank output
            temp_result = 0;
        }

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer modulous
    case DUST__ot__integer_modulous:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0);
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1);

        // check if modulous is possible
        if (temp_input_1 != 0) {
            // compute result
            temp_result = temp_input_0 % temp_input_1;
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__modulous_by_zero);

            // set blank output
            temp_result = 0;
        }

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // integer range check
    case DUST__ot__integer_within_range:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // range start
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1); // value to be checked
        temp_input_2 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_2); // range end

        // check range
        temp_result = (DUST__cell_integer_value)((temp_input_0 <= temp_input_1) && (temp_input_1 <= temp_input_2));

        // set result cell
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)temp_result);

        break;
    // flag or
    case DUST__ot__flag_or:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // first flag
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1); // second flag
        temp_result = (DUST__cell_integer_value)DUST__get__cell_from_context(context, output_0); // output flag

        // 'or' flags into new flag
        DUST__set__flag_in_context(context, temp_result, (BASIC__BT)(DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_0) | DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_1)));

        break;
    // flag invert
    case DUST__ot__flag_invert:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // first flag
        temp_result = (DUST__cell_integer_value)DUST__get__cell_from_context(context, output_0); // output flag

        // invert flag
        DUST__set__flag_in_context(context, temp_result, (BASIC__BT)!(DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_0)));

        break;
    // flag and
    case DUST__ot__flag_and:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // first flag
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1); // second flag
        temp_result = (DUST__cell_integer_value)DUST__get__cell_from_context(context, output_0); // output flag

        // 'and' flags into new flag
        DUST__set__flag_in_context(context, temp_result, (BASIC__BT)(DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_0) & DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_1)));

        break;
    // flag xor
    case DUST__ot__flag_xor:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // first flag
        temp_input_1 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_1); // second flag
        temp_result = (DUST__cell_integer_value)DUST__get__cell_from_context(context, output_0); // output flag

        // 'xor' flags into new flag
        DUST__set__flag_in_context(context, temp_result, (BASIC__BT)(DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_0) != DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_1)));

        break;
    // flag get
    case DUST__ot__flag_get:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // flag address

        // get flag
        DUST__set__cell_by_address(DUST__get__cell_address_from_context(context, output_0), (DUST__cell)(BASIC__U64)(DUST__get__flag_from_context(context, (DUST__flag_ID)temp_input_0) > 0));

        break;
    // flag set
    case DUST__ot__flag_set:
        // get data
        temp_input_0 = (DUST__cell_integer_value)DUST__get__cell_from_context(context, input_0); // flag value
        temp_result = (DUST__cell_integer_value)DUST__get__cell_from_context(context, output_0); // destination flag ID

        // set flag
        DUST__set__flag_in_context(context, (DUST__flag_ID)temp_result, (BASIC__BT)temp_input_0);

        break;
    // operation ID was invalid
    default:
        // return failed instruction
        return DUST__nit__return_context;
    }

    return DUST__nit__next_instruction;
}

// process instruction
DUST__nit DUST__run__instruction(DUST__allocations* allocations, DUST__context* context) {
    // execution current read address
    DUST__cell* execution_read_address;

    // address catching toggle
    BASIC__BT catch_addresses;

    // instruction ID
    DUST__it instruction_ID;

    // write cell temps
    DUST__cell write_cell__cell;
    DUST__cell_ID write_cell__cell_ID;

    // operate temps
    DUST__flag_ID operate__flag_ID;
    DUST__operation_ID operate__operation_ID;
    DUST__cell_ID operate__input_cell_ID_0;
    DUST__cell_ID operate__input_cell_ID_1;
    DUST__cell_ID operate__input_cell_ID_2;
    DUST__cell_ID operate__output_cell_ID_0;

    // request memory temps
    DUST__cell_ID request_memory__allocation_size;
    DUST__cell_ID request_memory__allocation_start;
    DUST__cell_ID request_memory__allocation_end;
    BASIC__Buffer request_memory__allocation;
    BASIC__BT request_memory__buffer_appending_error = BASIC__BT__False;

    // return memory temps
    DUST__cell_ID return_memory__allocation_start;
    DUST__cell_ID return_memory__allocation_end;
    BASIC__Buffer return_memory__allocation;
    BASIC__BT return_memory__allocation_does_not_exist = BASIC__BT__False;

    // address to cell temps
    DUST__flag_ID address_to_cell__flag_ID;
    BASIC__Length address_to_cell__source_cell_ID;
    BASIC__Length address_to_cell__byte_count_cell_ID;
    BASIC__Length address_to_cell__destination_cell_ID;

    // cell to address temps
    DUST__flag_ID cell_to_address__flag_ID;
    BASIC__Length cell_to_address__source_cell_ID;
    BASIC__Length cell_to_address__byte_count_cell_ID;
    BASIC__Length cell_to_address__destination_cell_ID;

    // file to buffer temps
    DUST__cell_ID file_to_buffer__file_name_start;
    DUST__cell_ID file_to_buffer__file_name_end;
    DUST__cell_ID file_to_buffer__file_data_start;
    DUST__cell_ID file_to_buffer__file_data_end;
    BASIC__Buffer file_to_buffer__file_name;
    BASIC__Buffer file_to_buffer__file_data;
    BASIC__BT file_to_buffer__buffer_appending_error = BASIC__BT__False;

    // buffer to file temps
    DUST__cell_ID buffer_to_file__file_data_start;
    DUST__cell_ID buffer_to_file__file_data_end;
    DUST__cell_ID buffer_to_file__file_name_start;
    DUST__cell_ID buffer_to_file__file_name_end;
    BASIC__Buffer buffer_to_file__file_data;
    BASIC__Buffer buffer_to_file__file_name;
    BASIC__BT buffer_to_file__error = BASIC__BT__False;

    // delete file temps
    DUST__cell_ID delete_file__file_path_start;
    DUST__cell_ID delete_file__file_path_end;
    BASIC__Buffer delete_file__file_path;
    BASIC__BT delete_file__error = BASIC__BT__False;

    // buffer to buffer temps
    DUST__cell_ID buffer_to_buffer__source_start;
    DUST__cell_ID buffer_to_buffer__source_end;
    DUST__cell_ID buffer_to_buffer__destination_start;
    DUST__cell_ID buffer_to_buffer__destination_end;
    BASIC__Buffer buffer_to_buffer__source;
    BASIC__Buffer buffer_to_buffer__destination;
    BASIC__BT buffer_to_buffer__error = BASIC__BT__False;

    // compile temps
    DUST__cell_ID compile__user_code_buffers_buffer_start;
    DUST__cell_ID compile__user_code_buffers_buffer_end;
    DUST__cell_ID compile__include_standard;
    DUST__cell_ID compile__debug_enabled;
    DUST__cell_ID compile__generate_kickstarter;
    DUST__cell_ID compile__output_start;
    DUST__cell_ID compile__output_end;
    DUST__cell_ID compile__debug_start;
    DUST__cell_ID compile__debug_end;
    DUST__cell_ID compile__error__occured;
    DUST__cell_ID compile__error__message_start;
    DUST__cell_ID compile__error__message_end;
    DUST__cell_ID compile__error__character_location__file_index;
    DUST__cell_ID compile__error__character_location__line_number;
    DUST__cell_ID compile__error__character_location__character_index;
    BASIC__Buffer compile__output_program;
    BASIC__Buffer compile__debug_information;
    BASIC__Buffer compile__output_error_message;
    COMPILER__error compile__error;
    BASIC__BT compile__buffer_appending_error = BASIC__BT__False;

    // run temps
    DUST__cell_ID run__context_buffer_start;
    DUST__cell_ID run__context_buffer_end;
    DUST__cell_ID run__instruction_count;

    // get time temps
    DUST__cell_ID get_time__seconds;
    DUST__cell_ID get_time__nanoseconds;
    struct timespec get_time__data_destination;

    // debug putchar temps
    DUST__cell_ID debug__putchar__printing_cell_ID;

    // debug fgets temps
    DUST__cell_ID debug__fgets__buffer_address_start;
    DUST__cell_ID debug__fgets__buffer_address_end;
    BASIC__U8 debug__fgets__temporary_string[DUST__define__input_string_max_length];
    BASIC__Buffer debug__fgets__buffer;
    BASIC__Length debug__fgets__buffer_length;
    BASIC__BT debug__fgets__buffer_appending_error = BASIC__BT__False;

    // debug mark data section temps
    DUST__cell debug__mark_data_section__section_length;

    // debug mark code section temps
    DUST__cell debug__mark_code_section__section_length;

    // debug get current context
    DUST__cell_ID get_current_context__buffer_start;
    DUST__cell_ID get_current_context__buffer_end;

    // debug search for allocation
    DUST__cell_ID search_for_allocation__source_buffer_start;
    DUST__cell_ID search_for_allocation__source_buffer_end;
    BASIC__Buffer search_for_allocation__source_buffer;
    DUST__cell_ID search_for_allocation__was_found;
    BASIC__BT search_for_allocation__was_found_boolean;
    DUST__cell_ID search_for_allocation__found_buffer_start;
    DUST__cell_ID search_for_allocation__found_buffer_end;
    BASIC__Buffer search_for_allocation__found_buffer;

    // setup address catcher toggle
    catch_addresses = (BASIC__BT)(BASIC__U64)DUST__get__cell_from_context(context, DUST__rt__address_catch_toggle);

    // setup execution read address
    execution_read_address = DUST__get__cell_address_from_context(context, DUST__rt__program_current_address);

    // check for no more instructions
    if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, BASIC__Create__Buffer((*context).cells[DUST__rt__program_current_address], (*context).cells[DUST__rt__program_current_address] + sizeof(DUST__it) - 1)) == BASIC__BT__False) {
        // set error code
        DUST__set__error_code_cell(context, DUST__et__program_ran_out_of_instructions);

        // allocation does not exist, quit
        return DUST__nit__return_context;
    }

    // get instruction ID from program
    instruction_ID = (DUST__it)DUST__read_next__instruction_ID(execution_read_address);

    // check for no more instruction parameters
    if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, BASIC__Create__Buffer((*context).cells[DUST__rt__program_current_address], (*context).cells[DUST__rt__program_current_address] + DUST__convert__it_to_ilt(instruction_ID) - sizeof(DUST__it) - 1)) == BASIC__BT__False) {
        // set error code
        DUST__set__error_code_cell(context, DUST__et__program_ran_out_of_instruction_parameters);

        // allocation does not exist, quit
        return DUST__nit__return_context;
    }

    // DEBUG
    // printf("[%lu]: instruction_ID: %lu\n", (BASIC__U64)(*execution_read_address) - 1, (BASIC__U64)instruction_ID);

    // check for valid instruction ID
    if (instruction_ID >= DUST__it__COUNT) {
        // set error
        DUST__set__error_code_cell(context, DUST__et__invalid_instruction_ID);

        // return exit context
        return DUST__nit__return_context;
    }

    // process instruction accordingly
    switch (instruction_ID) {
    // if context should stop
    case DUST__it__stop:
        // return exit context
        return DUST__nit__return_context;
    // overwrite cell value
    case DUST__it__write_cell:
        // get parameters
        write_cell__cell = DUST__read_next__cell(execution_read_address);
        write_cell__cell_ID = DUST__read_next__cell_ID(execution_read_address);

        // do action
        (*context).cells[write_cell__cell_ID] = write_cell__cell;

        break;
    // operate between cells
    case DUST__it__operate:
        // get parameters
        operate__flag_ID = DUST__read_next__flag_ID(execution_read_address);
        operate__operation_ID = DUST__read_next__operation_ID(execution_read_address);
        operate__input_cell_ID_0 = DUST__read_next__cell_ID(execution_read_address);
        operate__input_cell_ID_1 = DUST__read_next__cell_ID(execution_read_address);
        operate__input_cell_ID_2 = DUST__read_next__cell_ID(execution_read_address);
        operate__output_cell_ID_0 = DUST__read_next__cell_ID(execution_read_address);

        // if flag enabled
        if (DUST__get__flag_from_context(context, operate__flag_ID) == BASIC__BT__True) {
            // perform operation
            return DUST__run__operation(context, (DUST__ot)operate__operation_ID, operate__input_cell_ID_0, operate__input_cell_ID_1, operate__input_cell_ID_2, operate__output_cell_ID_0);
        }

        break;
    // ask os for new buffer
    case DUST__it__request_memory:
        // get parameters
        request_memory__allocation_size = DUST__read_next__cell_ID(execution_read_address);
        request_memory__allocation_start = DUST__read_next__cell_ID(execution_read_address);
        request_memory__allocation_end = DUST__read_next__cell_ID(execution_read_address);

        // do action
        if ((BASIC__Length)(*context).cells[request_memory__allocation_size] <= DUST__define__max_allocation_size) {
            // allocate
            request_memory__allocation = BASIC__Open__Buffer((BASIC__Length)(*context).cells[request_memory__allocation_size]);
        } else {
            // set buffer
            request_memory__allocation = BASIC__CreateNull__Buffer();
            
            // set internal error
            DUST__set__error_code_cell(context, DUST__et__invalid_allocation__requested_memory_too_large);
        }

        // add allocation if successful
        if (BASIC__Check__EmptyBuffer(request_memory__allocation) == BASIC__BT__False) {
            // remember allocation
            DUST__remember__allocation(allocations, request_memory__allocation, &request_memory__buffer_appending_error);

            // if buffer could not be added
            if (request_memory__buffer_appending_error == BASIC__BT__True) {
                // set internal error
                DUST__set__error_code_cell(context, DUST__et__internal_allocation_tracking_error__could_not_record_buffer);

                // free buffer since it could not be safely added and is thus useless
                BASIC__Close__Buffer(request_memory__allocation);

                // setup empty buffer
                request_memory__allocation = BASIC__CreateNull__Buffer();
            }
        }

        // set cell data
        (*context).cells[request_memory__allocation_start] = request_memory__allocation.start;
        (*context).cells[request_memory__allocation_end] = request_memory__allocation.end;

        break;
    // return buffer to OS
    case DUST__it__return_memory:
        // get parameters
        return_memory__allocation_start = DUST__read_next__cell_ID(execution_read_address);
        return_memory__allocation_end = DUST__read_next__cell_ID(execution_read_address);

        // get parameters
        return_memory__allocation.start = (*context).cells[return_memory__allocation_start];
        return_memory__allocation.end = (*context).cells[return_memory__allocation_end];

        // remove buffer from valid allocation list
        DUST__forget__allocation(allocations, return_memory__allocation, &return_memory__allocation_does_not_exist);

        // if allocation existed
        if (return_memory__allocation_does_not_exist == BASIC__BT__False) {
            // deallocate
            BASIC__Close__Buffer(return_memory__allocation);
        // allocation did not exist
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_allocation__allocation_does_not_exist);
        }

        break;
    // take data from an address and put it into a cell
    case DUST__it__address_to_cell:
        // get parameters
        address_to_cell__flag_ID = DUST__read_next__flag_ID(execution_read_address);
        address_to_cell__source_cell_ID = DUST__read_next__cell_ID(execution_read_address);
        address_to_cell__byte_count_cell_ID = DUST__read_next__cell_ID(execution_read_address);
        address_to_cell__destination_cell_ID = DUST__read_next__cell_ID(execution_read_address);

        // if valid address range
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, BASIC__Create__Buffer((BASIC__Address)(*context).cells[address_to_cell__source_cell_ID], (BASIC__Address)(*context).cells[address_to_cell__source_cell_ID] + (((BASIC__Length)(*context).cells[address_to_cell__byte_count_cell_ID])) - 1))) {
            // if flag enabled
            if (DUST__get__flag_from_context(context, address_to_cell__flag_ID) == BASIC__BT__True) {
                // read data into cell
                (*context).cells[address_to_cell__destination_cell_ID] = (DUST__cell)BASIC__Read__Buffer((BASIC__Address)(*context).cells[address_to_cell__source_cell_ID], ((BASIC__Length)(*context).cells[address_to_cell__byte_count_cell_ID]));
            }
        // invalid address range
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_address_range);

            // setup blank value
            (*context).cells[address_to_cell__destination_cell_ID] = BASIC__Define__NullAddress;
        }

        break;
    // take data from a cell and put it at an address
    case DUST__it__cell_to_address:
        // get parameters
        cell_to_address__flag_ID = DUST__read_next__flag_ID(execution_read_address);
        cell_to_address__source_cell_ID = DUST__read_next__cell_ID(execution_read_address);
        cell_to_address__byte_count_cell_ID = DUST__read_next__cell_ID(execution_read_address);
        cell_to_address__destination_cell_ID = DUST__read_next__cell_ID(execution_read_address);

        // if valid address range
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, BASIC__Create__Buffer((*context).cells[cell_to_address__destination_cell_ID], (*context).cells[cell_to_address__destination_cell_ID] + (((BASIC__Length)(*context).cells[cell_to_address__byte_count_cell_ID])) - 1))) {
            // if flag enabled
            if (DUST__get__flag_from_context(context, cell_to_address__flag_ID) == BASIC__BT__True) {
                // write data to an address
                BASIC__Write__Buffer((BASIC__U64)(*context).cells[cell_to_address__source_cell_ID], ((BASIC__Length)(*context).cells[cell_to_address__byte_count_cell_ID]), (*context).cells[cell_to_address__destination_cell_ID]);
            }
        // invalid address range
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_address_range);
        }

        break;
    // take data from a file and create a buffer with it
    case DUST__it__file_to_buffer:
        // get parameters
        file_to_buffer__file_name_start = DUST__read_next__cell_ID(execution_read_address);
        file_to_buffer__file_name_end = DUST__read_next__cell_ID(execution_read_address);
        file_to_buffer__file_data_start = DUST__read_next__cell_ID(execution_read_address);
        file_to_buffer__file_data_end = DUST__read_next__cell_ID(execution_read_address);

        // setup temps
        file_to_buffer__file_name.start = (*context).cells[file_to_buffer__file_name_start];
        file_to_buffer__file_name.end = (*context).cells[file_to_buffer__file_name_end];

        // get data from file
        file_to_buffer__file_data = BASIC__Move__FileToBuffer(file_to_buffer__file_name);

        // check for errors
        if (file_to_buffer__file_data.start == BASIC__Define__NullAddress) {
            // set error
            DUST__set__error_code_cell(context, DUST__et__file_not_found);
        // append buffer as valid allocation
        } else {
            // remember allocation
            DUST__remember__allocation(allocations, file_to_buffer__file_data, &file_to_buffer__buffer_appending_error);

            // if buffer could not be added
            if (file_to_buffer__buffer_appending_error == BASIC__BT__True) {
                // set internal error
                DUST__set__error_code_cell(context, DUST__et__internal_allocation_tracking_error__could_not_record_buffer);

                // free buffer since it could not be safely added and is thus useless
                BASIC__Close__Buffer(file_to_buffer__file_data);

                // setup empty buffer
                file_to_buffer__file_data = BASIC__CreateNull__Buffer();
            }
        }

        // write data to cells
        (*context).cells[file_to_buffer__file_data_start] = file_to_buffer__file_data.start;
        (*context).cells[file_to_buffer__file_data_end] = file_to_buffer__file_data.end;

        break;
    // take a buffer and overwrite a file with it
    case DUST__it__buffer_to_file:
        // get parameters
        buffer_to_file__file_data_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_file__file_data_end = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_file__file_name_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_file__file_name_end = DUST__read_next__cell_ID(execution_read_address);

        // setup temps
        buffer_to_file__file_data.start = (*context).cells[buffer_to_file__file_data_start];
        buffer_to_file__file_data.end = (*context).cells[buffer_to_file__file_data_end];
        buffer_to_file__file_name.start = (*context).cells[buffer_to_file__file_name_start];
        buffer_to_file__file_name.end = (*context).cells[buffer_to_file__file_name_end];

        // if source allocations exists
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_file__file_data) && DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_file__file_name)) {
            // create file
            BASIC__Move__BufferToFile(&buffer_to_file__error, buffer_to_file__file_name, buffer_to_file__file_data);

            // check for errors
            if (buffer_to_file__error == BASIC__BT__True) {
                // set error
                DUST__set__error_code_cell(context, DUST__et__file_not_created);
            }
        // if any allocations do not exist
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_allocation__allocation_does_not_exist);
        }

        break;
    // take a file path and delete it
    case DUST__it__delete_file:
        // get parameters
        delete_file__file_path_start = DUST__read_next__cell_ID(execution_read_address);
        delete_file__file_path_end = DUST__read_next__cell_ID(execution_read_address);

        // setup temps
        delete_file__file_path.start = (*context).cells[delete_file__file_path_start];
        delete_file__file_path.end = (*context).cells[delete_file__file_path_end];

        // remove file
        BASIC__Delete__File(&delete_file__error, delete_file__file_path);

        // check for error
        if (delete_file__error == BASIC__BT__True) {
            // set error
            DUST__set__error_code_cell(context, DUST__et__file_not_found);
        }

        break;
    // copy one buffer of data from one area to another of equal size copying bytes low to high
    case DUST__it__buffer_to_buffer__low_to_high:
        // get parameters
        buffer_to_buffer__source_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__source_end = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__destination_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__destination_end = DUST__read_next__cell_ID(execution_read_address);

        // setup temps
        buffer_to_buffer__source.start = (*context).cells[buffer_to_buffer__source_start];
        buffer_to_buffer__source.end = (*context).cells[buffer_to_buffer__source_end];
        buffer_to_buffer__destination.start = (*context).cells[buffer_to_buffer__destination_start];
        buffer_to_buffer__destination.end = (*context).cells[buffer_to_buffer__destination_end];

        // if both allocations exist
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_buffer__source) && DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_buffer__destination)) {
            // perform copy
            BASIC__Copy__Buffer(buffer_to_buffer__source, buffer_to_buffer__destination, &buffer_to_buffer__error);

            // check for error
            if (buffer_to_buffer__error == BASIC__BT__True) {
                DUST__set__error_code_cell(context, DUST__et__buffer_to_buffer__buffers_are_different_sizes);
            }
        // if one allocation does not exist
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_allocation__allocation_does_not_exist);
        }

        break;
    // copy one buffer of data from one area to another of equal size copying bytes low to high
    case DUST__it__buffer_to_buffer__high_to_low:
        // get parameters
        buffer_to_buffer__source_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__source_end = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__destination_start = DUST__read_next__cell_ID(execution_read_address);
        buffer_to_buffer__destination_end = DUST__read_next__cell_ID(execution_read_address);

        // setup temps
        buffer_to_buffer__source.start = (*context).cells[buffer_to_buffer__source_start];
        buffer_to_buffer__source.end = (*context).cells[buffer_to_buffer__source_end];
        buffer_to_buffer__destination.start = (*context).cells[buffer_to_buffer__destination_start];
        buffer_to_buffer__destination.end = (*context).cells[buffer_to_buffer__destination_end];

        // if both allocations exist
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_buffer__source) && DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, buffer_to_buffer__destination)) {
            // perform copy
            BASIC__Copy__Buffer__Backwards(buffer_to_buffer__source, buffer_to_buffer__destination, &buffer_to_buffer__error);

            // check for error
            if (buffer_to_buffer__error == BASIC__BT__True) {
                DUST__set__error_code_cell(context, DUST__et__buffer_to_buffer__buffers_are_different_sizes);
            }
        // if one allocation does not exist
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_allocation__allocation_does_not_exist);
        }

        break;
    // compile program
    case DUST__it__compile:
        // get parameters
        compile__user_code_buffers_buffer_start = DUST__read_next__cell_ID(execution_read_address);
        compile__user_code_buffers_buffer_end = DUST__read_next__cell_ID(execution_read_address);
        compile__include_standard = DUST__read_next__cell_ID(execution_read_address);
        compile__debug_enabled = DUST__read_next__cell_ID(execution_read_address);
        compile__generate_kickstarter = DUST__read_next__cell_ID(execution_read_address);
        compile__output_start = DUST__read_next__cell_ID(execution_read_address);
        compile__output_end = DUST__read_next__cell_ID(execution_read_address);
        compile__debug_start = DUST__read_next__cell_ID(execution_read_address);
        compile__debug_end = DUST__read_next__cell_ID(execution_read_address);
        compile__error__occured = DUST__read_next__cell_ID(execution_read_address);
        compile__error__message_start = DUST__read_next__cell_ID(execution_read_address);
        compile__error__message_end = DUST__read_next__cell_ID(execution_read_address);
        compile__error__character_location__file_index = DUST__read_next__cell_ID(execution_read_address);
        compile__error__character_location__line_number = DUST__read_next__cell_ID(execution_read_address);
        compile__error__character_location__character_index = DUST__read_next__cell_ID(execution_read_address);

        // null init error
        compile__error = COMPILER__create_null__error();

        // validate input buffers
        // validate
        BASIC__BT compile__valid_inputs = COMPILER__check__valid_compilation_instruction_inputs(
            allocations,
            catch_addresses,
            BASIC__Create__Buffer(
                (*context).cells[compile__user_code_buffers_buffer_start],
                (*context).cells[compile__user_code_buffers_buffer_end]
            )
        );

        // if valid
        if (compile__valid_inputs == BASIC__BT__True) {
            // run compiler
            COMPILER__compile__files(
                BASIC__Create__Buffer(
                    (*context).cells[compile__user_code_buffers_buffer_start],
                    (*context).cells[compile__user_code_buffers_buffer_end]
                ),
                (BASIC__BT)(DUST__cell_integer_value)(*context).cells[compile__include_standard],
                (BASIC__BT)(DUST__cell_integer_value)(*context).cells[compile__generate_kickstarter],
                (BASIC__BT)(DUST__cell_integer_value)(*context).cells[compile__debug_enabled],
                (BASIC__BT)(DUST__cell_integer_value)(*context).cells[compile__debug_enabled],
                &compile__output_program,
                &compile__debug_information,
                &compile__error
            );
        // invalid
        } else {
            // set internal error
            DUST__set__error_code_cell(context, DUST__et__compile__invalid_input_configuration);

            // zero out everything
            (*context).cells[compile__output_start] = BASIC__Define__NullAddress;
            (*context).cells[compile__output_end] = BASIC__Define__NullAddress;
            (*context).cells[compile__error__occured] = (DUST__cell)(DUST__cell_integer_value)BASIC__BT__True;
            (*context).cells[compile__error__message_start] = BASIC__Define__NullAddress;
            (*context).cells[compile__error__message_end] = BASIC__Define__NullAddress;
            (*context).cells[compile__error__character_location__file_index] = (DUST__cell)BASIC__Define__NullFileIndexID;
            (*context).cells[compile__error__character_location__line_number] = (DUST__cell)BASIC__Define__NullAddress;
            (*context).cells[compile__error__character_location__character_index] = (DUST__cell)BASIC__Define__NullAddress;

            break;
        }

        // get temps
        compile__output_error_message = compile__error.message;

        // check if program was created
        if (COMPILER__check__error_occured(&compile__error) == BASIC__BT__False) {
            // add new buffer to allocations
            DUST__remember__allocation(allocations, compile__output_program, &compile__buffer_appending_error);

            // if buffer could not be added
            if (compile__buffer_appending_error == BASIC__BT__True) {
                // set internal error
                DUST__set__error_code_cell(context, DUST__et__internal_allocation_tracking_error__could_not_record_buffer);

                // free buffer since it could not be safely added and is thus useless
                BASIC__Close__Buffer(compile__output_program);

                // setup empty buffer
                compile__output_program = BASIC__CreateNull__Buffer();
            }
        // program was not created
        } else {
            // setup empty buffer
            compile__output_program = BASIC__CreateNull__Buffer();

            // set error code
            DUST__set__error_code_cell(context, DUST__et__compile__compilation_error);

            // add error message to allocations
            DUST__remember__allocation(allocations, compile__output_error_message, &compile__buffer_appending_error);

            // if buffer could not be added
            if (compile__buffer_appending_error == BASIC__BT__True) {
                // set internal error
                DUST__set__error_code_cell(context, DUST__et__internal_allocation_tracking_error__could_not_record_buffer);

                // free buffer since it could not be safely added and is thus useless
                BASIC__Close__Buffer(compile__output_error_message);

                // setup empty buffer
                compile__output_error_message = BASIC__CreateNull__Buffer();
            }
        }

        // setup outputs
        (*context).cells[compile__output_start] = compile__output_program.start;
        (*context).cells[compile__output_end] = compile__output_program.end;
        (*context).cells[compile__error__occured] = (DUST__cell)(DUST__cell_integer_value)compile__error.occured;
        (*context).cells[compile__error__message_start] = compile__output_error_message.start;
        (*context).cells[compile__error__message_end] = compile__output_error_message.end;
        (*context).cells[compile__error__character_location__file_index] = (DUST__cell)compile__error.location.file_index;
        (*context).cells[compile__error__character_location__line_number] = (DUST__cell)compile__error.location.line_number;
        (*context).cells[compile__error__character_location__character_index] = (DUST__cell)compile__error.location.character_index;

        break;
    // run a context like a program
    case DUST__it__run:
        // get parameters
        run__context_buffer_start = DUST__read_next__cell_ID(execution_read_address);
        run__context_buffer_end = DUST__read_next__cell_ID(execution_read_address);
        run__instruction_count = DUST__read_next__cell_ID(execution_read_address);

        // useless operation to quiet compiler
        run__context_buffer_end = run__context_buffer_end;

        // if context buffer is valid
        if (DUST__check__valid_address_range_in_allocations(catch_addresses, allocations, BASIC__Create__Buffer((DUST__context*)(*context).cells[run__context_buffer_start], (DUST__context*)(*context).cells[run__context_buffer_end]))) {
            // run context
            DUST__run__context(allocations, (DUST__context*)(*context).cells[run__context_buffer_start], (BASIC__U64)(*context).cells[run__instruction_count]);
        // error
        } else {
            // set error
            DUST__set__error_code_cell(context, DUST__et__invalid_address_range);
        }

        break;
    // get current time
    case DUST__it__get_time:
        // get parameters
        get_time__seconds = DUST__read_next__cell_ID(execution_read_address);
        get_time__nanoseconds = DUST__read_next__cell_ID(execution_read_address);

        // get time of day
        clock_gettime(CLOCK_REALTIME, &get_time__data_destination);

        // set variables
        (*context).cells[get_time__seconds] = (DUST__cell)get_time__data_destination.tv_sec;
        (*context).cells[get_time__nanoseconds] = (DUST__cell)get_time__data_destination.tv_nsec;

        break;
    // print one char to stdout
    case DUST__it__debug__putchar:
        // get parameters
        debug__putchar__printing_cell_ID = DUST__read_next__cell_ID(execution_read_address);

        // print
        putchar((BASIC__U8)(BASIC__U64)((*context).cells[debug__putchar__printing_cell_ID]));

        // flush stream for full update
        fflush(stdout);

        break;
    // read one string from stdin
    case DUST__it__debug__fgets:
        // get parameters
        debug__fgets__buffer_address_start = DUST__read_next__cell_ID(execution_read_address);
        debug__fgets__buffer_address_end = DUST__read_next__cell_ID(execution_read_address);

        // zero out temporaries
        for (BASIC__Length i = 0; i < DUST__define__input_string_max_length; i++) {
            // zero out character
            debug__fgets__temporary_string[i] = 0;
        }
        debug__fgets__buffer_length = 0;

        // read string
        fgets((char*)debug__fgets__temporary_string, DUST__define__input_string_max_length, stdin);

        // read buffer for string size
        while (debug__fgets__buffer_length < DUST__define__input_string_max_length && debug__fgets__temporary_string[debug__fgets__buffer_length] != 0) {
            // increment length
            debug__fgets__buffer_length++;
        }

        // create buffer based on string length
        debug__fgets__buffer = BASIC__Open__Buffer(debug__fgets__buffer_length);

        // if buffer is not empty
        if (BASIC__Check__EmptyBuffer(debug__fgets__buffer) == BASIC__BT__False) {
            // copy data into buffer
            for (BASIC__U64 i = 0; i < debug__fgets__buffer_length; i++) {
                // write character
                BASIC__Write__Buffer((BASIC__U8)debug__fgets__temporary_string[i], sizeof(BASIC__U8), (BASIC__U8*)debug__fgets__buffer.start + (i * sizeof(BASIC__U8)));
            }

            // remember allocation
            DUST__remember__allocation(allocations, debug__fgets__buffer, &debug__fgets__buffer_appending_error);

            // if buffer could not be added
            if (debug__fgets__buffer_appending_error == BASIC__BT__True) {
                // set internal error
                DUST__set__error_code_cell(context, DUST__et__internal_allocation_tracking_error__could_not_record_buffer);

                // free buffer since it could not be safely added and is thus useless
                BASIC__Close__Buffer(debug__fgets__buffer);

                // setup empty buffer
                debug__fgets__buffer = BASIC__CreateNull__Buffer();
            }
        }

        // setup cells
        (*context).cells[debug__fgets__buffer_address_start] = debug__fgets__buffer.start;
        (*context).cells[debug__fgets__buffer_address_end] = debug__fgets__buffer.end;

        break;
    // mark section of data
    case DUST__it__debug__mark_data_section:
        // get parameters
        debug__mark_data_section__section_length = DUST__read_next__cell(execution_read_address);

        // skip over data section
        (*context).cells[DUST__rt__program_current_address] = (BASIC__Address)((BASIC__U64)(*context).cells[DUST__rt__program_current_address] + (BASIC__U64)debug__mark_data_section__section_length);

        break;
    // mark section of code
    case DUST__it__debug__mark_code_section:
        // instruction does nothing but mark code space, so get length and do nothing
        debug__mark_code_section__section_length = DUST__read_next__cell(execution_read_address);

        // useless operation to quiet compiler
        debug__mark_code_section__section_length = debug__mark_code_section__section_length;

        break;
    // get current context as a buffer
    case DUST__it__debug__get_current_context:
        // get parameters
        get_current_context__buffer_start = DUST__read_next__cell_ID(execution_read_address);
        get_current_context__buffer_end = DUST__read_next__cell_ID(execution_read_address);
        
        // setup output
        (*context).cells[get_current_context__buffer_start] = (void*)DUST__get__cell_address_from_context(context, 0);
        (*context).cells[get_current_context__buffer_end] = ((void*)DUST__get__cell_address_from_context(context, 0)) + sizeof(DUST__context) - 1;

        break;
    // search for an allocation given a buffer
    case DUST__it__debug__search_for_allocation:
        // get parameters
        search_for_allocation__source_buffer_start = DUST__read_next__cell_ID(execution_read_address);
        search_for_allocation__source_buffer_end = DUST__read_next__cell_ID(execution_read_address);
        search_for_allocation__was_found = DUST__read_next__cell_ID(execution_read_address);
        search_for_allocation__found_buffer_start = DUST__read_next__cell_ID(execution_read_address);
        search_for_allocation__found_buffer_end = DUST__read_next__cell_ID(execution_read_address);

        // setup inputs
        search_for_allocation__source_buffer.start = (*context).cells[search_for_allocation__source_buffer_start];
        search_for_allocation__source_buffer.end = (*context).cells[search_for_allocation__source_buffer_end];

        // search for allocation
        search_for_allocation__found_buffer = DUST__search__valid_allocation_from_sub_buffer(allocations, search_for_allocation__source_buffer, &search_for_allocation__was_found_boolean);

        // pass outputs
        (*context).cells[search_for_allocation__was_found] = (DUST__cell)(BASIC__U64)search_for_allocation__was_found_boolean;
        (*context).cells[search_for_allocation__found_buffer_start] = search_for_allocation__found_buffer.start;
        (*context).cells[search_for_allocation__found_buffer_end] = search_for_allocation__found_buffer.end;

        break;
    // in case instruction ID was invalid
    default:
        // set error
        DUST__set__error_code_cell(context, DUST__et__invalid_instruction_ID);

        // return exit context
        return DUST__nit__return_context;
    }

    // return next instruction by default
    return DUST__nit__next_instruction;
}

// run context
void DUST__run__context(DUST__allocations* allocations, DUST__context* context, DUST__instruction_count instruction_count) {
    DUST__nit next_instruction_action;

    // if an infinite amount of instructions can execute
    if (instruction_count == DUST__define__run_forever) {
        // run instructions
        while (1) {
            // run instruction
            next_instruction_action = DUST__run__instruction(allocations, context);

            // if quit
            if (next_instruction_action == DUST__nit__return_context) {
                return;
            }

            // assuming DUST__nit__next_instruction
            continue;
        }
    // if a finite amount of instructions can execute
    } else {
        for (DUST__instruction_count i = 0; i < instruction_count; i++) {
            // run instruction
            next_instruction_action = DUST__run__instruction(allocations, context);

            // check for early quitting
            if (next_instruction_action == DUST__nit__return_context) {
                return;
            }
        }
    }

    // execution ended without error
    return;
}

#endif
