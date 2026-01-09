	.arch armv8-a
	.file	"decomment.c"
	.text
	.section	.rodata
	.align	3
.LC0:
	.string	"Error: line %d: unterminated comment\n"
	.text
	.align	2
	.global	main
	.type	main, %function
main:
.LFB0:
	.cfi_startproc
	stp	x29, x30, [sp, -32]!
	.cfi_def_cfa_offset 32
	.cfi_offset 29, -32
	.cfi_offset 30, -24
	mov	x29, sp
	mov	w0, 1
	str	w0, [sp, 28]
	str	wzr, [sp, 24]
	str	wzr, [sp, 20]
	b	.L2
.L13:
	ldr	w0, [sp, 20]
	cmp	w0, 7
	beq	.L3
	ldr	w0, [sp, 20]
	cmp	w0, 7
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 6
	beq	.L5
	ldr	w0, [sp, 20]
	cmp	w0, 6
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 5
	beq	.L6
	ldr	w0, [sp, 20]
	cmp	w0, 5
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 4
	beq	.L7
	ldr	w0, [sp, 20]
	cmp	w0, 4
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 3
	beq	.L8
	ldr	w0, [sp, 20]
	cmp	w0, 3
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 2
	beq	.L9
	ldr	w0, [sp, 20]
	cmp	w0, 2
	bhi	.L4
	ldr	w0, [sp, 20]
	cmp	w0, 0
	beq	.L10
	ldr	w0, [sp, 20]
	cmp	w0, 1
	beq	.L11
	b	.L4
.L10:
	ldr	w0, [sp, 16]
	bl	handleStartState
	str	w0, [sp, 20]
	b	.L4
.L11:
	ldr	w0, [sp, 16]
	bl	handleSlashState
	str	w0, [sp, 20]
	ldr	w0, [sp, 20]
	cmp	w0, 3
	bne	.L18
	ldr	w0, [sp, 28]
	str	w0, [sp, 24]
	b	.L18
.L8:
	ldr	w0, [sp, 16]
	bl	handleCommentState
	str	w0, [sp, 20]
	b	.L4
.L9:
	ldr	w0, [sp, 16]
	bl	handleStarState
	str	w0, [sp, 20]
	b	.L4
.L7:
	ldr	w0, [sp, 16]
	bl	handleStringState
	str	w0, [sp, 20]
	b	.L4
.L6:
	ldr	w0, [sp, 16]
	bl	handleCharState
	str	w0, [sp, 20]
	b	.L4
.L5:
	ldr	w0, [sp, 16]
	bl	handleEscapeStringState
	str	w0, [sp, 20]
	b	.L4
.L3:
	ldr	w0, [sp, 16]
	bl	handleEscapeCharState
	str	w0, [sp, 20]
	b	.L4
.L18:
	nop
.L4:
	ldr	w0, [sp, 16]
	cmp	w0, 10
	bne	.L2
	ldr	w0, [sp, 28]
	add	w0, w0, 1
	str	w0, [sp, 28]
.L2:
	bl	getchar
	str	w0, [sp, 16]
	ldr	w0, [sp, 16]
	cmn	w0, #1
	bne	.L13
	ldr	w0, [sp, 20]
	cmp	w0, 1
	bne	.L14
	mov	w0, 47
	bl	putchar
	b	.L15
.L14:
	ldr	w0, [sp, 20]
	cmp	w0, 3
	beq	.L16
	ldr	w0, [sp, 20]
	cmp	w0, 2
	bne	.L15
.L16:
	adrp	x0, stderr
	add	x0, x0, :lo12:stderr
	ldr	x3, [x0]
	ldr	w2, [sp, 24]
	adrp	x0, .LC0
	add	x1, x0, :lo12:.LC0
	mov	x0, x3
	bl	fprintf
	mov	w0, 1
	bl	exit
.L15:
	mov	w0, 0
	ldp	x29, x30, [sp], 32
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE0:
	.size	main, .-main
	.align	2
	.global	handleStartState
	.type	handleStartState, %function
handleStartState:
.LFB1:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 47
	bne	.L20
	mov	w0, 1
	str	w0, [sp, 44]
	b	.L21
.L20:
	ldr	w0, [sp, 28]
	cmp	w0, 34
	bne	.L22
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 4
	str	w0, [sp, 44]
	b	.L21
.L22:
	ldr	w0, [sp, 28]
	cmp	w0, 39
	bne	.L23
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 5
	str	w0, [sp, 44]
	b	.L21
.L23:
	ldr	w0, [sp, 28]
	bl	putchar
	str	wzr, [sp, 44]
.L21:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE1:
	.size	handleStartState, .-handleStartState
	.align	2
	.global	handleSlashState
	.type	handleSlashState, %function
handleSlashState:
.LFB2:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 42
	bne	.L26
	mov	w0, 32
	bl	putchar
	mov	w0, 3
	str	w0, [sp, 44]
	b	.L27
.L26:
	mov	w0, 47
	bl	putchar
	ldr	w0, [sp, 28]
	cmp	w0, 47
	bne	.L28
	mov	w0, 1
	str	w0, [sp, 44]
	b	.L27
.L28:
	ldr	w0, [sp, 28]
	cmp	w0, 34
	bne	.L29
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 4
	str	w0, [sp, 44]
	b	.L27
.L29:
	ldr	w0, [sp, 28]
	cmp	w0, 39
	bne	.L30
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 5
	str	w0, [sp, 44]
	b	.L27
.L30:
	ldr	w0, [sp, 28]
	bl	putchar
	str	wzr, [sp, 44]
.L27:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE2:
	.size	handleSlashState, .-handleSlashState
	.align	2
	.global	handleCommentState
	.type	handleCommentState, %function
handleCommentState:
.LFB3:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 10
	bne	.L33
	mov	w0, 10
	bl	putchar
	mov	w0, 3
	str	w0, [sp, 44]
	b	.L34
.L33:
	ldr	w0, [sp, 28]
	cmp	w0, 42
	bne	.L35
	mov	w0, 2
	str	w0, [sp, 44]
	b	.L34
.L35:
	mov	w0, 3
	str	w0, [sp, 44]
.L34:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE3:
	.size	handleCommentState, .-handleCommentState
	.align	2
	.global	handleStarState
	.type	handleStarState, %function
handleStarState:
.LFB4:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 47
	bne	.L38
	str	wzr, [sp, 44]
	b	.L39
.L38:
	ldr	w0, [sp, 28]
	cmp	w0, 10
	bne	.L40
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 3
	str	w0, [sp, 44]
	b	.L39
.L40:
	ldr	w0, [sp, 28]
	cmp	w0, 42
	bne	.L41
	mov	w0, 2
	str	w0, [sp, 44]
	b	.L39
.L41:
	mov	w0, 3
	str	w0, [sp, 44]
.L39:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE4:
	.size	handleStarState, .-handleStarState
	.align	2
	.global	handleStringState
	.type	handleStringState, %function
handleStringState:
.LFB5:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 34
	bne	.L44
	ldr	w0, [sp, 28]
	bl	putchar
	str	wzr, [sp, 44]
	b	.L45
.L44:
	ldr	w0, [sp, 28]
	cmp	w0, 92
	bne	.L46
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 6
	str	w0, [sp, 44]
	b	.L45
.L46:
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 4
	str	w0, [sp, 44]
.L45:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE5:
	.size	handleStringState, .-handleStringState
	.align	2
	.global	handleCharState
	.type	handleCharState, %function
handleCharState:
.LFB6:
	.cfi_startproc
	stp	x29, x30, [sp, -48]!
	.cfi_def_cfa_offset 48
	.cfi_offset 29, -48
	.cfi_offset 30, -40
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	cmp	w0, 39
	bne	.L49
	ldr	w0, [sp, 28]
	bl	putchar
	str	wzr, [sp, 44]
	b	.L50
.L49:
	ldr	w0, [sp, 28]
	cmp	w0, 92
	bne	.L51
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 7
	str	w0, [sp, 44]
	b	.L50
.L51:
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 5
	str	w0, [sp, 44]
.L50:
	ldr	w0, [sp, 44]
	ldp	x29, x30, [sp], 48
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE6:
	.size	handleCharState, .-handleCharState
	.align	2
	.global	handleEscapeStringState
	.type	handleEscapeStringState, %function
handleEscapeStringState:
.LFB7:
	.cfi_startproc
	stp	x29, x30, [sp, -32]!
	.cfi_def_cfa_offset 32
	.cfi_offset 29, -32
	.cfi_offset 30, -24
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 4
	ldp	x29, x30, [sp], 32
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE7:
	.size	handleEscapeStringState, .-handleEscapeStringState
	.align	2
	.global	handleEscapeCharState
	.type	handleEscapeCharState, %function
handleEscapeCharState:
.LFB8:
	.cfi_startproc
	stp	x29, x30, [sp, -32]!
	.cfi_def_cfa_offset 32
	.cfi_offset 29, -32
	.cfi_offset 30, -24
	mov	x29, sp
	str	w0, [sp, 28]
	ldr	w0, [sp, 28]
	bl	putchar
	mov	w0, 5
	ldp	x29, x30, [sp], 32
	.cfi_restore 30
	.cfi_restore 29
	.cfi_def_cfa_offset 0
	ret
	.cfi_endproc
.LFE8:
	.size	handleEscapeCharState, .-handleEscapeCharState
	.ident	"GCC: (GNU) 11.4.1 20231218 (Red Hat 11.4.1-3)"
	.section	.note.GNU-stack,"",@progbits
