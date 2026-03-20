; Name: Pratyush Chandra
; Roll ID: 2401CS31
; Description: Finds the maximum value in an array

        ; Initialize maxval = array[0]
        ldc array
        ldnl 0
        ldc maxval
        stnl 0
        
        ; Initialize i = 1
        ldc 1
        ldc i
        stnl 0

maxloop:
        ; Check if i >= length
        ldc length
        ldnl 0
        ldc i
        ldnl 0
        sub             
        brlz endmax
        brz endmax
        
        ; Calculate address of array[i]
        ldc i
        ldnl 0
        ldc array
        add
        ldc ptr
        stnl 0
        
        ; Load array[i]
        ldc ptr
        ldnl 0
        ldnl 0          
        
        ; Compare array[i] - maxval
        ldc maxval
        ldnl 0          
        sub             
        
        ; Skip update if array[i] <= maxval
        brlz skipupdate 
        brz skipupdate  
        
        ; Update maxval = array[i]
        ldc ptr
        ldnl 0
        ldnl 0
        ldc maxval
        stnl 0

skipupdate:
        ; Increment i
        ldc i
        ldnl 0
        adc 1
        ldc i
        stnl 0
        
        br maxloop

endmax:
        HALT

; Data Section
length:  data 6
i:       data 0
ptr:     data 0

array:   data 12
         data 45
         data 7
         data 89
         data 23
         data 56
         
maxval:  data 0