const RGB = struct {
    r: u8,
    g: u8,
    b: u8,
};

pub fn main() void {
    var result: [256]RGB = undefined;
    var i: u8 = 16;

    // Color cube
    // https://github.com/ghostty-org/ghostty/blob/main/src/terminal/color.zig#L23-L38
    var r: u8 = 0;
    while (r < 6) : (r += 1) {
        var g: u8 = 0;
        while (g < 6) : (g += 1) {
            var b: u8 = 0;
            while (b < 6) : (b += 1) {
                result[i] = .{
                    .r = if (r == 0) 0 else (r * 40 + 55),
                    .g = if (g == 0) 0 else (g * 40 + 55),
                    .b = if (b == 0) 0 else (b * 40 + 55),
                };

                i += 1;
            }
        }
    }

    const first = result[16];
    const last = result[231];
    _ = first;
    _ = last;
}
