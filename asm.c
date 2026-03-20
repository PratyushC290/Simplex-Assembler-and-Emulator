/*
 * Name: Pratyush Chandra
 * Roll ID: 2401CS31
 * Declaration of Authorship: I hereby declare that this file is my own original work, created for the CS2206 MiniProject, and conforms to the project requirements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* types of operands */
typedef enum {
    OP_NONE,
    OP_VALUE,
    OP_OFFSET
} OperandType;

/* instruction definiton */
typedef struct {
    const char *name;
    int opcode;
    OperandType op_type;
} Instruction;

/* label definition */
typedef struct {
    char name[64];
    int address;
    int used;
    int line_defined;
} Label;

/* Instruction and Label Tables */

Instruction instrTable[] = {
    {"ldc",   0, OP_VALUE},
    {"adc",   1, OP_VALUE},
    {"ldl",   2, OP_OFFSET},
    {"stl",   3, OP_OFFSET},
    {"ldnl",  4, OP_OFFSET},
    {"stnl",  5, OP_OFFSET},
    {"add",   6, OP_NONE},
    {"sub",   7, OP_NONE},
    {"shl",   8, OP_NONE},
    {"shr",   9, OP_NONE},
    {"adj",  10, OP_VALUE},
    {"a2sp", 11, OP_NONE},
    {"sp2a", 12, OP_NONE},
    {"call", 13, OP_OFFSET},
    {"return",14, OP_NONE},
    {"brz",  15, OP_OFFSET},
    {"brlz", 16, OP_OFFSET},
    {"br",   17, OP_OFFSET},
    {"HALT", 18, OP_NONE},
    {"SET",  -1, OP_VALUE},  
    {"data", -2, OP_VALUE}   
};

int num_instructions = sizeof(instrTable) / sizeof(Instruction);
Label labelTable[100];
int labelCount = 0;

/* Check for Bogus Labels */
int is_valid_label(const char *name) {
    int i;
    if (name == NULL || name[0] == '\0') return 0;
    
    /* Must begin with a letter */
    if (!isalpha(name[0])) return 0;
    
    /* Must be alphanumeric string */
    for (i = 1; name[i] != '\0'; i++) {
        if (!isalnum(name[i])) return 0;
    }
    return 1;
}

/* Main Assembler Logic */
int main(int argc, char *argv[]) {
    char baseName[256];
    char asmName[256], lstName[256], logName[256], objName[256];
    char *dot;
    FILE *inFile, *lstFile, *logFile, *objFile;
    char line[256];
    char original_line[256];
    int PC;
    int pass;
    int i;
    int errorCount = 0;
    int line_number;
    int has_halt = 0; /* checking for halt in the assembly program to issue no HALT warnings */

    if (argc < 2) {
        printf("Usage: %s <filename.asm>\n", argv[0]);
        return 1;
    }

    strcpy(baseName, argv[1]);
    
    dot = strrchr(baseName, '.');
    if (dot != NULL && strcmp(dot, ".asm") == 0) {
        *dot = '\0'; 
    }

    sprintf(asmName, "%s.asm", baseName);
    sprintf(lstName, "%s.lst", baseName);
    sprintf(logName, "%s.log", baseName);
    sprintf(objName, "%s.obj", baseName);

    /* try to open the input file */
    inFile = fopen(asmName, "r");
    if (!inFile) {
        printf("Error: Could not open input file '%s'. Does it exist?\n", asmName);
        return 1; /* Exit if invalid input file */
    }

    /* 2. ONLY OPEN OUTPUT FILES IF INPUT IS VALID */
    lstFile = fopen(lstName, "w");
    logFile = fopen(logName, "w");
    objFile = fopen(objName, "wb");

    /* Check if we have write permissions in this folder */
    if (!lstFile || !logFile || !objFile) {
        printf("Error: Could not create output files.\n");
        fclose(inFile); /* remove the files we just opened */
        if (lstFile) fclose(lstFile);
        if (logFile) fclose(logFile);
        if (objFile) fclose(objFile);
        return 1;
    }

    /* first and second pass */
    for (pass = 1; pass <= 2; pass++) {
        PC = 0; 
        line_number = 0; /* reset line number on each pass */

        if (pass == 2) {
            rewind(inFile); /* bring the file pointer to the top of the file for the 2nd pass */
        }

        while (fgets(line, sizeof(line), inFile) != NULL) {
            char *comment_ptr;
            char *token;
            char *colon_ptr;
            int label_defined = 0;
            char label_name[64];
            int opcode = -99;
            OperandType type = OP_NONE;
            long operand_value = 0;
            char *extra;

            line_number++;
            label_name[0] = '\0';

            /* preserve original line for listing file */
            strcpy(original_line, line);
            original_line[strcspn(original_line, "\n")] = 0;

            /* remove or cut out comments in the line */
            comment_ptr = strchr(line, ';');
            if (comment_ptr != NULL) {
                *comment_ptr = '\0'; 
            }

            token = strtok(line, " \t\n");
            if (token == NULL) continue;
            
            /* detech and process labels */
            colon_ptr = strchr(token, ':');
            if (colon_ptr != NULL) {
                label_defined = 1;
                *colon_ptr = '\0';          
                strcpy(label_name, token);  
                
                if (*(colon_ptr + 1) != '\0') {
                    token = colon_ptr + 1;  
                } else {
                    token = strtok(NULL, " \t\n");
                }
                
                /* Pass 1: Validate and store label definitions */
                if (pass == 1) {
                    if (!is_valid_label(label_name)) {
                        fprintf(logFile, "Error at line %d: Bogus label name '%s'\n", line_number, label_name);
                        errorCount++;
                    } else {
                        int is_dup = 0;
                        for (i = 0; i < labelCount; i++) {
                            /* check for duplicate label error */
                            if (strcmp(labelTable[i].name, label_name) == 0) {
                                is_dup = 1;
                                fprintf(logFile, "Error at line %d: Duplicate label '%s' defined.\n", line_number, label_name);
                                errorCount++;
                                break;
                            }
                        }
                        /* if the label is not duplicate, save it in the label table */
                        if (!is_dup) {
                            strcpy(labelTable[labelCount].name, label_name);
                            labelTable[labelCount].address = PC;
                            labelTable[labelCount].used = 0;
                            labelTable[labelCount].line_defined = line_number;
                            labelCount++;
                        }
                    }
                }
                /* handle labels defined on an empty line */
                if (token == NULL) {
                    if (pass == 2) {
                        fprintf(lstFile, "%08X          %s\n", PC, original_line);
                    }
                    continue; 
                }
            }

            /* match instruction mnemonic to opcode */
            for (i = 0; i < num_instructions; i++) {
                if (strcmp(token, instrTable[i].name) == 0) {
                    opcode = instrTable[i].opcode;
                    type = instrTable[i].op_type;
                    
                    /* check if the program has a HALT instruction */
                    if (opcode == 18) {
                        has_halt = 1;
                    }
                    break;
                }
            }

            /* process operands and generate machine code */
            if (opcode != -99) {
                if (type != OP_NONE) {
                    char *operand_token = strtok(NULL, " \t\n"); 
                    if (operand_token != NULL) {
                        char *endptr; 
                        operand_value = strtol(operand_token, &endptr, 0);
                        
                        /* resolve label operands */
                        if (endptr == operand_token) {
                            if (pass == 2) {
                                int target_address = 0; 
                                int label_found = 0;
                                int j;
                                
                                for (j = 0; j < labelCount; j++) {
                                    if (strcmp(labelTable[j].name, operand_token) == 0) {
                                        target_address = labelTable[j].address;
                                        labelTable[j].used = 1;
                                        label_found = 1;
                                        break;
                                    }
                                }
                                
                                if (!label_found) {
                                    fprintf(logFile, "Error at line %d: Undefined label '%s'\n", line_number, operand_token);
                                    errorCount++;
                                }

                                /* calculate PC-relative offsets */
                                if (type == OP_OFFSET) {
                                    operand_value = target_address - (PC + 1); 
                                } else {
                                    operand_value = target_address; 
                                }
                            }
                        } else if (*endptr != '\0') {
                            if (pass == 2) {
                                fprintf(logFile, "Error at line %d: Invalid numeric operand format '%s'\n", line_number, operand_token);
                                errorCount++;
                            }
                        }
                    } else {
                        if (pass == 2) {
                            fprintf(logFile, "Error at line %d: Missing operand\n", line_number);
                            errorCount++;
                        }
                    }
                }

                /* check for trailing garbage */
                extra = strtok(NULL, " \t\n");
                if (extra != NULL) {
                    if (pass == 2) {
                        fprintf(logFile, "Error at line %d: Extra on end of line\n", line_number);
                        errorCount++;
                    }
                }

                if (pass == 1 && label_defined && is_valid_label(label_name)) {
                    /* if opcode is SET, correct the label's address to the operand value */
                    if (opcode == -1) { 
                        labelTable[labelCount - 1].address = operand_value;
                    }
                }

                /* increment PC and output files in pass 2 */
                if (pass == 1) {
                    if (opcode != -1) PC++; 
                } else {
                    if (opcode == -1) {
                        fprintf(lstFile, "%08X          %s\n", PC, original_line);
                    } else {
                        int machine_code = 0; 
                        
                        if (opcode == -2) {
                            machine_code = (int)operand_value;
                        } else {
                            if (operand_value < -8388608 || operand_value > 8388607) {
                                fprintf(logFile, "Error at line %d: Operand %ld overflows 24 bits!\n", line_number, operand_value);
                                errorCount++;
                            }
                            machine_code = ((operand_value & 0xFFFFFF) << 8) | (opcode & 0xFF);
                        }
                        
                        fwrite(&machine_code, sizeof(int), 1, objFile);
                        fprintf(lstFile, "%08X %08X %s\n", PC, machine_code, original_line);
                        
                        PC++;
                    }
                }
            } else {
                /* if opcode == -99 => unknown mnemonic error */
                if (pass == 2) {
                    fprintf(logFile, "Error at line %d: Unknown mnemonic '%s'\n", line_number, token);
                    errorCount++;
                }
            }
        }
    }

    /* final checks (unused labels & missing HALT) */
    for (i = 0; i < labelCount; i++) {
        if (labelTable[i].used == 0) {
            fprintf(logFile, "Warning at line %d: Label '%s' was defined but never used.\n", labelTable[i].line_defined, labelTable[i].name);
        }
    }

    if (!has_halt) {
        fprintf(logFile, "Warning: No HALT instruction found in the program.\n");
    }

    if (errorCount > 0) {
        printf("Assembly failed with %d error(s). Check %s for details.\n", errorCount, logName);
        fprintf(logFile, "\nAssembly failed with %d error(s).\n", errorCount);
        fclose(objFile);
        remove(objName); /* delete the obj file so it can't be executed */
    } else {
        printf("Assembly successful. Check %s, %s, and %s for output.\n", lstName, logName, objName);
        fprintf(logFile, "\nAssembly successful.\n");
    }

    fclose(inFile);
    fclose(lstFile);
    fclose(logFile);
    /* objFile is already closed if errorCount > 0, otherwise close it here */
    if (errorCount == 0) fclose(objFile); 

    return 0;
}
