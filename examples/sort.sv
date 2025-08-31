unit compare1(
    input wire a,
    input wire b,
    output wire lt,
    output wire gt,
    output wire eq,
    output wire le,
    output wire ge
) {
    lt = !a & b;
    eq = !(a ^ b);
    gt = !lt;
    ge = gt | eq;
    le = lt | eq;
}

unit compare8(
    input wire [7:0] a,
    input wire [7:0] b,
    output wire lt,
    output wire eq,
    output wire le
) {
    compare1 c0(.a=a[0], .b=b[0]) {};
    compare1 c1(.a=a[1], .b=b[1]) {};
    compare1 c2(.a=a[2], .b=b[2]) {};
    compare1 c3(.a=a[3], .b=b[3]) {};
    compare1 c4(.a=a[4], .b=b[4]) {};
    compare1 c5(.a=a[5], .b=b[5]) {};
    compare1 c6(.a=a[6], .b=b[6]) {};
    compare1 c7(.a=a[7], .b=b[7]) {};

    lt = (c7.lt)
       | (c7.eq & c6.lt)
       | (c7.eq & c6.eq & c5.lt)
       | (c7.eq & c6.eq & c5.eq & c4.lt)
       | (c7.eq & c6.eq & c5.eq & c4.eq & c3.lt)
       | (c7.eq & c6.eq & c5.eq & c4.eq & c3.eq & c2.lt)
       | (c7.eq & c6.eq & c5.eq & c4.eq & c3.eq & c2.eq & c1.lt)
       | (c7.eq & c6.eq & c5.eq & c4.eq & c3.eq & c2.eq & c1.eq & c0.lt);

    eq = c0.eq & c1.eq & c2.eq & c3.eq & c4.eq & c5.eq & c6.eq & c7.eq;
}

unit swap_if(
    input wire [7:0] a,
    input wire [7:0] b,
    input wire cmp_less,
    output wire [7:0] swp_a,
    output wire [7:0] swp_b
) {
    compare8 cmp(.a=a, .b=b) {};

    swp_a = (cmp_less ^ cmp.lt) ? b : a;
    swp_b = (cmp_less ^ cmp.lt) ? a : b;
}

unit shift_left(input wire [3:0] in, output wire [3:0] out) {
    out[0] = in[3];
    out[3:1] = in[2:0];
}

unit shift_right(input wire [3:0] in, output wire [3:0] out) {
    out[3] = in[0];
    out[2:0] = in[3:1];
}

unit main(
    input wire rst,
    input wire clk,
    input wire sort,
    input wire load,
    input wire cmp_less,
    input wire [7:0] in1,
    input wire [7:0] in2,
    input wire [7:0] in3,
    input wire [7:0] in4,
    input wire [7:0] in5,
    output wire ready,
    output register [7:0] out1,
    output register [7:0] out2,
    output register [7:0] out3,
    output register [7:0] out4,
    output register [7:0] out5
) {
    register [3:0] i;
    register [3:0] j;

    const IDX_0 = 4b'0001;
    const IDX_1 = 4b'0010;
    const IDX_2 = 4b'0100;
    const IDX_3 = 4b'1000;
    const ZERO = 8b'0;

    wire [7:0] reg_i = switch (i) {
        case IDX_0: out1;
        case IDX_1: out2;
        case IDX_2: out3;
        case IDX_3: out4;
    };

    wire [7:0] reg_j = switch (i) {
        case IDX_0: out2;
        case IDX_1: out3;
        case IDX_2: out4;
        case IDX_3: out5;
    };

    ready = (i & j) && (i & IDX_0);

    swap_if swap(.a=reg_i, .b=reg_j, .cmp_less=cmp_less) {};

    shift_left  i_shl(.in=i) {};
    shift_right j_shr(.in=j) {};

    trigger (posedge clk, posedge rst) {
        if (rst) {
            out1 = ZERO;
            out2 = ZERO;
            out3 = ZERO;
            out4 = ZERO;
            out5 = ZERO;
            i = IDX_0;
            j = IDX_3;
        } else {
            if (sort && !ready) {
                if (!(i & j)) i = i_shl.out;
                else {
                    j = j_shr.out;
                    i = IDX_0;
                }
                if      (i & IDX_0) { out1 = swap.swp_a; out2 = swap.swp_b; }
                else if (i & IDX_1) { out2 = swap.swp_a; out3 = swap.swp_b; }
                else if (i & IDX_2) { out3 = swap.swp_a; out4 = swap.swp_b; }
                else if (i & IDX_3) { out4 = swap.swp_a; out5 = swap.swp_b; }
            } else if (load) {
                out1 = in1;
                out2 = in2;
                out3 = in3;
                out4 = in4;
                out5 = in5;
            }
        }
    }
}
