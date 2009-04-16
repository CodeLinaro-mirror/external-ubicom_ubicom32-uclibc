/* Setjmp for Ubicom32 */
	.global _setjmp
_setjmp:
	lea.1	a3, (a0, d0)	; A3 now holds the jmp buf that was passed in.
	move.4	(a3)4++, d14
	move.4  (a3)4++, a0			
	move.4  (a3)4++, a1			
	move.4  (a3)4++, a2			
	move.4  (a3)4++, a5			
	move.4  (a3)4++, a6			
	move.4  (a3)4++, a7			
	move.4	d0, #0

	calli	a5, 0(a5)

/*
 * __sigsetjmp for Ubicom32
 *     d0 holds sigjmp_buf and d1 holds the savemask. We will save the frame and then just call __sigjmp_save to do the mask save.
 */
	.global __sigsetjmp
__sigsetjmp:
	lea.1	a3, (a0, d0)	; A3 now holds the jmp buf that was passed in.
	move.4	(a3)4++, d14
	move.4  (a3)4++, a0			
	move.4  (a3)4++, a1			
	move.4  (a3)4++, a2			
	move.4  (a3)4++, a5			
	move.4  (a3)4++, a6			
	move.4  (a3)4++, a7			

	;; The frame has been saved. Call _sigjmp_save to get sigmask saved. a5 still has the return address and it will go back to that.
	moveai	a3, #%hi(__sigjmp_save)
	calli	a3, %lo(__sigjmp_save)(a3)

	.global	__longjmp
__longjmp:
	lea.1	a3, (a0, d0)	; A3 now holds the jmp buf that was passed in.
	move.4  d14, (a3)4++			
	move.4  a0 , (a3)4++			
	move.4  a1 , (a3)4++			
	move.4  a2 , (a3)4++			
	move.4  a5 , (a3)4++			
	move.4  a6 , (a3)4++			
	move.4  a7 , (a3)4++			

	sub.4	#0, #0, d1	; Test if d1 is zero. If it is we have to return 1 other wise return content of d1
	jmpeq.t	2f
	move.4	d0, d1		; d1 is non zero load it into d0
	jmpt.t	3f

2:	move.4	d0, #1
3:	calli	a5, 0(a5)
	.global __GI___longjmp 
	.hidden __GI___longjmp 
	.set __GI___longjmp,__longjmp

