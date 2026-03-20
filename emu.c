/*
 * Name: Pratyush Chandra
 * Roll ID: 2401CS31
 * Declaration of Authorship: I hereby declare that this file is my own original work, created for the CS2206 MiniProject, and conforms to the project requirements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* define virtual RAM (64K words) */
#define MEMORY_SIZE 65536 

/* maximum instructions before time limit exceeded (10 Million) */
#define MAX_INSTRUCTIONS 10000000

/* virtual CPU */
int memory[MEMORY_SIZE];
int A = 0, B = 0, PC = 0, SP = 0;

/* prints isa to the terminal */
void printISA(void) {
    printf("Opcode Mnemonic Operand\n");
    printf("0      ldc      value\n");
    printf("1      adc      value\n");
    printf("2      ldl      value\n");
    printf("3      stl      value\n");
    printf("4      ldnl     value\n");
    printf("5      stnl     value\n");
    printf("6      add      \n");
    printf("7      sub      \n");
    printf("8      shl      \n");
    printf("9      shr      \n");
    printf("10     adj      value\n");
    printf("11     a2sp     \n");
    printf("12     sp2a     \n");
    printf("13     call     offset\n");
    printf("14     return   \n");
    printf("15     brz      offset\n");
    printf("16     brlz     offset\n");
    printf("17     br       offset\n");
    printf("18     HALT     \n");
    printf("       SET      value\n");
}

/* prints memory dumps to the output text file */
void print_memory_dump(FILE *outFile) {
    int i;
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i] != 0) {
            fprintf(outFile, "%08X %08X\n", i, memory[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *objFile;
    FILE *outFile;
    size_t words_read; 
    int is_running = 1;
    int instruction, opcode, operand;
    int instruction_count = 0;
    int address; 
    
    /* options */
    int opt_trace = 0;
    int opt_read = 0;
    int opt_write = 0;
    int opt_before = 0;
    int opt_after = 0;
    char *filename = NULL;
    char out_filename[256];
    char *dot;
    int i;

    /* if there is no input file passed as argument then print the syntax and the options */
    if (argc < 2) {
        printf("usage: %s [options] file.obj\n", argv[0]);
        printf("-trace  show instruction trace\n");
        printf("-read   show memory reads\n");
        printf("-write  show memory writes\n");
        printf("-before show memory dump before execution\n");
        printf("-after  show memory dump after execution\n");
        printf("-isa    display ISA\n");
        return 1;
    }

    /* parse given command line arguments */
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-trace") == 0) opt_trace = 1;
        else if (strcmp(argv[i], "-read") == 0) opt_read = 1;
        else if (strcmp(argv[i], "-write") == 0) opt_write = 1;
        else if (strcmp(argv[i], "-before") == 0) opt_before = 1;
        else if (strcmp(argv[i], "-after") == 0) opt_after = 1;
        else if (strcmp(argv[i], "-isa") == 0) printISA();
        else {
            filename = argv[i];
        }
    }

    if (filename == NULL) {
        printf("Error: No input file specified.\n");
        return 1;
    }

    /* create the output filename (like bubblesort.obj -> bubblesort.txt) */
    strcpy(out_filename, filename);
    dot = strrchr(out_filename, '.');
    if (dot != NULL) {
        *dot = '\0';
    }
    strcat(out_filename, ".txt");

    objFile = fopen(filename, "rb");
    if (!objFile) {
        printf("Can't read input file.\n");
        return 1;
    }

    outFile = fopen(out_filename, "w");
    if (!outFile) {
        printf("Can't creat output file.\n");
        fclose(objFile);
        return 1;
    }

    /* load the obj file into memory */
    words_read = fread(memory, sizeof(int), MEMORY_SIZE, objFile);
    if (words_read == 0 && ferror(objFile)) {
        fprintf(outFile, "Error reading input file.\n");
    }
    fclose(objFile);

    if (opt_before) {
        fprintf(outFile, "Memory dump before execution\n");
        print_memory_dump(outFile);
    }

    /* the CPU loop */
    while (is_running && instruction_count < MAX_INSTRUCTIONS) {
        
        /* Hardware Fault Detection (PC out of bounds) */
        if (PC < 0 || PC >= MEMORY_SIZE) {
            fprintf(outFile, "Fatal error occurred! PC out of bounds (%08X)\n", PC);
            printf("Hardware fault! Execution aborted. Check %s for details.\n", out_filename);
            break;
        }

        /* log instruction trace to FILE */
        if (opt_trace) {
            fprintf(outFile, "PC=%08X, SP=%08X, A=%08X, B=%08X\n", PC, SP, A, B);
        }

        /* fetch instruction from memory */
        instruction = memory[PC];
        PC++; 

        /* decode instruction */
        opcode = instruction & 0xFF;                 
        operand = (instruction >> 8) & 0xFFFFFF;     
        
        /* sign extend */
        if (operand & 0x800000) {
            operand |= 0xFF000000;
        }

        /* execute */
        switch (opcode) {
            case 0: B = A; A = operand; break;
            case 1: A = A + operand; break;
            case 2: 
                B = A; address = SP + operand;
                if (address >= 0 && address < MEMORY_SIZE) {
                    if (opt_read) fprintf(outFile, "Reading memory[%08X] finds %08X\n", address, memory[address]);
                    A = memory[address];
                } else {
                    fprintf(outFile, "Segmentation Fault at PC %08X!\n", PC - 1);
                    is_running = 0;
                }
                break;
            case 3: 
                address = SP + operand;
                if (address >= 0 && address < MEMORY_SIZE) {
                    if (opt_write) fprintf(outFile, "Writing memory[%08X] was %08X now %08X\n", address, memory[address], A);
                    memory[address] = A; A = B;
                } else {
                    fprintf(outFile, "Segmentation Fault at PC %08X!\n", PC - 1);
                    is_running = 0;
                }
                break;
            case 4: 
                address = A + operand;
                if (address >= 0 && address < MEMORY_SIZE) {
                    if (opt_read) fprintf(outFile, "Reading memory[%08X] finds %08X\n", address, memory[address]);
                    A = memory[address];
                } else {
                    fprintf(outFile, "Segmentation Fault at PC %08X!\n", PC - 1);
                    is_running = 0;
                }
                break;
            case 5: 
                address = A + operand;
                if (address >= 0 && address < MEMORY_SIZE) {
                    if (opt_write) fprintf(outFile, "Writing memory[%08X] was %08X now %08X\n", address, memory[address], B);
                    memory[address] = B;
                } else {
                    fprintf(outFile, "Segmentation Fault at PC %08X!\n", PC - 1);
                    is_running = 0;
                }
                break;
            case 6: A = B + A; break;
            case 7: A = B - A; break;
            case 8: A = B << A; break;
            case 9: A = B >> A; break;
            case 10: SP = SP + operand; break;
            case 11: SP = A; A = B; break;
            case 12: B = A; A = SP; break;
            case 13: B = A; A = PC; PC = PC + operand; break;
            case 14: PC = A; A = B; break;
            case 15: if (A == 0) PC = PC + operand; break;
            case 16: if (A < 0) PC = PC + operand; break;
            case 17: PC = PC + operand; break;
            case 18: is_running = 0; break;
            default:
                fprintf(outFile, "Fatal error: No instruction can be found! Opcode %d at PC %08X\n", opcode, PC - 1);
                is_running = 0;
                break;
        }
        instruction_count++;
    }
    
    /* Check for the infinite loop limit */
    if (instruction_count >= MAX_INSTRUCTIONS) {
        fprintf(outFile, "\n--- TIME LIMIT EXCEEDED ---\n");
        fprintf(outFile, "Fatal error: Maximum instruction limit (%d) reached. Infinite loop detected!\n", MAX_INSTRUCTIONS);
        printf("Time limit exceeded! Infinite loop detected. Check %s for details.\n", out_filename);
    } else {
        printf("Execution complete! Output successfully saved to %s\n", out_filename);
    }

    fprintf(outFile, "%d instructions executed\n", instruction_count);

    if (opt_after) {
        fprintf(outFile, "Memory dump after execution\n");
        print_memory_dump(outFile);
    }

    fclose(outFile);
    return 0;
}
