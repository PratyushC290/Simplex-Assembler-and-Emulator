; Name: Pratyush Chandra
; Roll ID: 2401CS31
; Description: A dedicated failure test to demonstrate error handling.

1badlabel:              ; ERROR: Bogus label name (starts with a number)
        ldc             ; ERROR: Missing operand
        fakeinstr 5     ; ERROR: Unknown mnemonic
        
validlabel:
        add 5           ; ERROR: Extra garbage at the end of the line (add takes no operands)
        
validlabel:             ; ERROR: Duplicate label defined
        br nowhere      ; ERROR: Undefined label
        
        ldc 999999999   ; ERROR: Operand overflows 24 bits
        
        ; WARNING: No HALT instruction included