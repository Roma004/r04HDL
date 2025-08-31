
unit _sum(input wire a,
          input wire b,
          output wire res,
          output wire c_out) {
    res = a ^ b;
    c_out = a & b;
}

unit sum(input wire a,
         input wire b,
         input wire c_in,
         output wire res,
         output wire c_out) {
    _sum s1(.a=a, .b=b){};
    _sum s2(.a=c_in, .b=s1.res){};

    res = s2.res;
    c_out = s1.c_out | s2.c_out;
}

unit add32(input wire [31:0] a,
           input wire [31:0] b,
           output wire [31:0] out) {
    sum s00(.a=a[0],  .b=b[0],  .c_in=1b'0)      { .res -> out[0]  };
    sum s01(.a=a[1],  .b=b[1],  .c_in=s00.c_out) { .res -> out[1]  };
    sum s02(.a=a[2],  .b=b[2],  .c_in=s01.c_out) { .res -> out[2]  };
    sum s03(.a=a[3],  .b=b[3],  .c_in=s02.c_out) { .res -> out[3]  };
    sum s04(.a=a[4],  .b=b[4],  .c_in=s03.c_out) { .res -> out[4]  };
    sum s05(.a=a[5],  .b=b[5],  .c_in=s04.c_out) { .res -> out[5]  };
    sum s06(.a=a[6],  .b=b[6],  .c_in=s05.c_out) { .res -> out[6]  };
    sum s07(.a=a[7],  .b=b[7],  .c_in=s06.c_out) { .res -> out[7]  };
    sum s08(.a=a[8],  .b=b[8],  .c_in=s07.c_out) { .res -> out[8]  };
    sum s09(.a=a[9],  .b=b[9],  .c_in=s08.c_out) { .res -> out[9]  };
    sum s10(.a=a[10], .b=b[10], .c_in=s09.c_out) { .res -> out[10] };
    sum s11(.a=a[11], .b=b[11], .c_in=s10.c_out) { .res -> out[11] };
    sum s12(.a=a[12], .b=b[12], .c_in=s11.c_out) { .res -> out[12] };
    sum s13(.a=a[13], .b=b[13], .c_in=s12.c_out) { .res -> out[13] };
    sum s14(.a=a[14], .b=b[14], .c_in=s13.c_out) { .res -> out[14] };
    sum s15(.a=a[15], .b=b[15], .c_in=s14.c_out) { .res -> out[15] };
    sum s16(.a=a[16], .b=b[16], .c_in=s15.c_out) { .res -> out[16] };
    sum s17(.a=a[17], .b=b[17], .c_in=s16.c_out) { .res -> out[17] };
    sum s18(.a=a[18], .b=b[18], .c_in=s17.c_out) { .res -> out[18] };
    sum s19(.a=a[19], .b=b[19], .c_in=s18.c_out) { .res -> out[19] };
    sum s20(.a=a[20], .b=b[20], .c_in=s19.c_out) { .res -> out[20] };
    sum s21(.a=a[21], .b=b[21], .c_in=s20.c_out) { .res -> out[21] };
    sum s22(.a=a[22], .b=b[22], .c_in=s21.c_out) { .res -> out[22] };
    sum s23(.a=a[23], .b=b[23], .c_in=s22.c_out) { .res -> out[23] };
    sum s24(.a=a[24], .b=b[24], .c_in=s23.c_out) { .res -> out[24] };
    sum s25(.a=a[25], .b=b[25], .c_in=s24.c_out) { .res -> out[25] };
    sum s26(.a=a[26], .b=b[26], .c_in=s25.c_out) { .res -> out[26] };
    sum s27(.a=a[27], .b=b[27], .c_in=s26.c_out) { .res -> out[27] };
    sum s28(.a=a[28], .b=b[28], .c_in=s27.c_out) { .res -> out[28] };
    sum s29(.a=a[29], .b=b[29], .c_in=s28.c_out) { .res -> out[29] };
    sum s30(.a=a[30], .b=b[30], .c_in=s29.c_out) { .res -> out[30] };
    sum s31(.a=a[31], .b=b[31], .c_in=s30.c_out) { .res -> out[31] };
}

unit Main(input wire anrst,
          input wire clk,
          input wire [31:0] data,
          input wire load,
          input wire count,
          output register [31:0] q)
{
    const inc = 32b'1;

    add32 _adder(.a=q, .b=inc){};

    trigger (posedge clk, negedge anrst) {
        if (anrst) {
            if (load) q = data;
            else if (count) {
                q = _adder.out;
            }
        } else {
            q = 32b'0;
        }
    }
}
