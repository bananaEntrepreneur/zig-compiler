// https://github.com/ghostty-org/ghostty/blob/main/src/terminal/fraction.zig

pub fn parse(value: [32]u8, length: usize) f32 {
    if (length > 32) {
        return -1;
    }

    var i: usize = 0;
    var negative = false;
    if (i < length) {
        if (value[i] == '+') {
            i += 1;
        } else if (value[i] == '-') {
            negative = true;
            i += 1;
        }
    }

    var digits: usize = 0;
    var int_part: f32 = 0;
    while (i < length and value[i] != '.') : (i += 1) {
        const d = value[i];
        if (d < '0' or d > '9') {
            return -1;
        }
        const digit: f32 = @floatFromInt(d - '0');
        int_part = int_part * 10 + digit;
        digits += 1;
    }

    var frac: u64 = 0;
    var scale: u64 = 1;
    if (i < length) {
        i += 1;
        while (i < length) : (i += 1) {
            const d = value[i];
            if (d < '0' or d > '9') {
                return -1;
            }
            if (scale < 1000000000000000) {
                frac = frac * 10 + (d - '0');
                scale *= 10;
            }
            digits += 1;
        }
    }
    if (digits == 0) {
        return -1;
    }

    const fractional: f32 = @floatFromInt(frac);
    const divisor: f32 = @floatFromInt(scale);
    const magnitude = int_part + fractional / divisor;
    const result = if (negative) -magnitude else magnitude;
    if (!(result >= 0 and result <= 1)) {
        return -1;
    }
    return result;
}

pub fn main() void {
    var input: [32]u8 = @splat(0);
    input[0] = '0';
    input[1] = '.';
    input[2] = '2';
    input[3] = '5';
    const result = parse(input, 4);
    _ = result;
}
