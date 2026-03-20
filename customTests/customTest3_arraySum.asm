; Name: Pratyush Chandra
; Roll ID: 2401CS31
; Description: Calculates the total sum of all elements in an array

        ; Initialize sum = 0
        ldc 0
        ldc sum
        stnl 0
        
        ; Initialize i = 0
        ldc 0
        ldc i
        stnl 0

sumloop:
        ; Check if i >= length
        ldc length
        ldnl 0
        ldc i
        ldnl 0
        sub             
        brlz endsum
        brz endsum
        
        ; Calculate pointer to array[i]
        ldc i
        ldnl 0
        ldc array
        add
        ldc ptr
        stnl 0
        
        ; Add array[i] to sum
        ldc sum
        ldnl 0          ; Load current sum
        ldc ptr
        ldnl 0
        ldnl 0          ; Load array[i]
        add             ; sum + array[i]
        ldc sum
        stnl 0          ; Store new sum
        
        ; Increment i
        ldc i
        ldnl 0
        adc 1
        ldc i
        stnl 0
        
        br sumloop

endsum:
        HALT

; Data Section
length:  data 5
i:       data 0
ptr:     data 0

array:   data 10
         data 20
         data 30
         data 40
         data 50

sum:     data 0