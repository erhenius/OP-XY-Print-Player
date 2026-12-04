.section .text
.align 2
.global pp_stock_turn
.type pp_stock_turn, STT_FUNC
pp_stock_turn:
    LINK 0;
    [--SP] = (R7:5);
    SP += -12;
    P0.H = 0x8c0b; P0.L = 0x5c14;
    JUMP (P0);
.size pp_stock_turn, .-pp_stock_turn
