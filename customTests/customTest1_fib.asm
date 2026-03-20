; Name: Pratyush Chandra
; Roll ID: 2401CS31
; Description: Iteratively calculates the Nth Fibonacci number

        ; Check if n <= 0
        ldc n
        ldnl 0
        brlz endzero
        brz endzero

        ; Set count = n - 1
        ldc n
        ldnl 0
        adc -1
        ldc count
        stnl 0

fibloop:
        ; Exit if count == 0
        ldc count
        ldnl 0
        brz endfib     
        
        ; next = a + b
        ldc a
        ldnl 0
        ldc b
        ldnl 0
        add
        ldc next
        stnl 0
        
        ; a = b
        ldc b
        ldnl 0
        ldc a
        stnl 0
        
        ; b = next
        ldc next
        ldnl 0
        ldc b
        stnl 0
        
        ; Decrement count
        ldc count
        ldnl 0
        adc -1
        ldc count
        stnl 0
        
        br fibloop

endzero:
        ; Return 0 if n <= 0
        ldc 0
        ldc b
        stnl 0

endfib:
        HALT

; Data Section
n:     data 7
count: data 0
a:     data 0
b:     data 1
next:  data 0