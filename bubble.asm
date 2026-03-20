; Name: Pratyush Chandra
; Roll ID: 2401CS31
; Description: Bubble Sort implementation in SIMPLEX assembly.
; Sorts an array of 5 integers in ascending order.

outerloop:
        ; Initialize swapped flag to 0
        ldc 0
        ldc swapped
        stnl 0          
        
        ; Initialize loop counter i to 0
        ldc 0
        ldc i
        stnl 0          

innerloop:
        ; Check loop condition: i < (count - 1)
        ldc count
        ldnl 0
        adc -1          
        ldc i
        ldnl 0          
        sub             
        
        ; Exit inner loop if (count - 1) - i <= 0
        brlz endinner  
        brz endinner   

        ; Calculate address pointer for array[i]
        ldc i
        ldnl 0          
        ldc array       
        add             
        ldc ptr
        stnl 0          

        ; Load array[i] to A, push to B. Load array[i+1] to A.
        ldc ptr
        ldnl 0          
        ldnl 0          
        
        ldc ptr
        ldnl 0          
        ldnl 1          
        
        ; Compare array[i] and array[i+1]
        sub             
        brlz skipswap  ; Branch if array[i] < array[i+1]
        brz skipswap   ; Branch if array[i] == array[i+1]

        ; Swap logic: temp = array[i]
        ldc ptr
        ldnl 0          
        ldnl 0          
        ldc temp        
        stnl 0          
        
        ; Swap logic: array[i] = array[i+1]
        ldc ptr
        ldnl 0
        ldnl 1          
        ldc ptr
        ldnl 0          
        stnl 0          
        
        ; Swap logic: array[i+1] = temp
        ldc temp
        ldnl 0          
        ldc ptr
        ldnl 0          
        stnl 1          

        ; Set swapped flag to 1
        ldc 1
        ldc swapped
        stnl 0
        
skipswap:
        ; Increment loop counter i
        ldc i
        ldnl 0
        adc 1
        ldc i
        stnl 0
        
        br innerloop

endinner:
        ; Check if any swaps occurred; repeat outer loop if true
        ldc swapped
        ldnl 0
        adc -1          
        brz outerloop  
        
        HALT

; Data Section
swapped: data 0
i:       data 0
temp:    data 0
ptr:     data 0
count:   data 5

array:   data 8
         data 3
         data 9
         data 1
         data 4