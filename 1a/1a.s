            org     $1000

; Should be num_lines - 1
counter     equ     9

; Could we get some optimizations by interleaving the left and right array?
; Iterate through array up one time, down next, and so on?

; a0 - left array
; a1 - right array
; a2 - input
; a3 - digit to integer table

; d0 - number parsed from file
; d1 - how many file lines left to parse
; d2-d4 - scratch registers for converting string to number

main:
            lea     left_arr,a0
            lea     right_arr,a1
            lea     input,a2
            lea     digits-64,a3

            move.w  #counter,d1
parse_loop:

; Get left number
            move.b  (a2)+,d2
            add.b   d2,d2
            add.b   d2,d2
            move.l  -128(a3,d2.w),d0

            move.b  (a2)+,d2
            add.b   d2,d2
            move.w  8(a3,d2.w),d3

            move.b  (a2)+,d2
            add.b   d2,d2
            add.w   28(a3,d2.w),d3

            move.b  (a2)+,d2
            move.b  96(a3,d2.w),d4

            move.b  (a2)+,d2
            add.b   106(a3,d2.w),d4

            add.w   d4,d3
            add.l   d3,d0

            move.l  d0,(a0)
            addq.l  #4,a0
            addq.l  #3,a2

; Get right number
            move.b  (a2)+,d2
            add.b   d2,d2
            add.b   d2,d2
            move.l  -128(a3,d2.w),d0

            move.b  (a2)+,d2
            add.b   d2,d2
            move.w  8(a3,d2.w),d3

            move.b  (a2)+,d2
            add.b   d2,d2
            add.w   28(a3,d2.w),d3

            move.b  (a2)+,d2
            move.b  96(a3,d2.w),d4

            move.b  (a2)+,d2
            add.b   106(a3,d2.w),d4

            add.w   d4,d3
            add.l   d3,d0

            move.l  d0,(a1)
            addq.l  #4,a1
            addq.l  #1,a2

; Loop if more lines to parse
            dbra    d1,parse_loop

; TODO: Refactor into method that takes the array to sort as a0
; TODO: What if we used 256 buckets instead of 16?
; Do radix sort count routine on left array
            move.w  #counter,d0
            lea     count_arr,a1
            lea     count_arr+128,a2

            sub.l   #40,a0
            moveq   #0,d1
            moveq   #0,d2
count_loop:

; Count fifth nibble
            addq.l  #1,a0
            move.b  (a0)+,d1
            add.b   d1,d1
            addq.w  #1,0(a1,d1.w)

; Count fourth nibble
            move.b  (a0)+,d1
            move.b  d1,d2
            lsr.b   #4,d2
            add.b   d2,d2
            addq.w  #1,32(a1,d2.w)

; Count third nibble
            andi.b  #$f,d1
            add.b   d1,d1
            addq.w  #1,64(a1,d1.w)

; Count second nibble
            move.b  (a0)+,d1
            move.b  d1,d2
            lsr.b   #4,d2
            add.b   d2,d2
            addq.w  #1,96(a1,d2.w)

; Count first nibble
            andi.b  #$f,d1
            add.b   d1,d1
            addq.w  #1,0(a2,d1.w)

            dbra    d0,count_loop
            rts
digits:
            dc.l    0,10000,20000,30000,40000,50000,60000,70000,80000,90000
            dc.w    0,1000,2000,3000,4000,5000,6000,7000,8000,9000
            dc.w    0,100,200,300,400,500,600,700,800,900
            dc.b    0,10,20,30,40,50,60,70,80,90
            dc.b    0,1,2,3,4,5,6,7,8,9
left_arr:
            dcb.l   10,0
right_arr:
            dcb.l   10,0
count_arr:
            dcb.w   80,0
input:
            dc.b    '46669   36559',0
            dc.b    '54117   62675',0
            dc.b    '25659   15179',0
            dc.b    '18867   82784',0
            dc.b    '94354   78485',0
            dc.b    '28985   76228',0
            dc.b    '42358   34206',0
            dc.b    '59950   58682',0
            dc.b    '97799   24655',0
            dc.b    '52935   64167',0
